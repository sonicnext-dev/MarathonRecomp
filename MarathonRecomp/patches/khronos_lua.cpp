#include <api/Marathon.h>
#include <api/lua50/lua.h>
#include <app.h>
#include <kernel/io/file_system.h>
#include <os/logger.h>
#include <patches/khronos_lua.h>
#include <patches/lua_flag_patches.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Khronos ships its Lua API as a guest executable (mods/*/Core.xex) that the game
// loads with XexLoadImage. This file reimplements the parts of that API the
// Legacy of Solaris scripts use:
//
//   * host primitives (registered as Lua C functions the guest Lua VM can call
//     through the recompiler's indirect-call table),
//   * the object model on top of them (Memory/Vector/Player/CsdObject/Buffer),
//     written as a Lua chunk that is executed in every Lua state the game makes.
//
// See patches/AGENTS.md for the supported surface and docs/khronos_lua.md.

PPC_FUNC_IMPL(__imp__sub_825DAAA0); // lua_open
PPC_FUNC_IMPL(__imp__sub_825D7D50); // luaB_print

namespace
{
    using lua_State = lua50::lua_State;

    // Host functions are published to the guest as ordinary function pointers
    // near the end of the recompiled code range, inside the body of the last
    // function (sub_82B08A00) where no mapping entry exists; nothing calls these
    // addresses except the Lua VM, indirectly. Every slot must stay below
    // PPC_CODE_BASE + PPC_CODE_SIZE (0x82B0ABB8): the lookup table has no range
    // check and callfunc refuses addresses past it.
    constexpr uint32_t kHostFunctionBase = 0x82B0A000;
    constexpr uint32_t kHostFunctionStride = 4;
    constexpr uint32_t kMaxHostFunctions = 128;

    struct HostFunction
    {
        void (*raw)(PPCContext&, uint8_t*) = nullptr; // Called with the raw PPC context.
        int (*lua)(lua_State*) = nullptr;             // Lua C function (r3 = lua_State*).
    };

    std::array<HostFunction, kMaxHostFunctions> g_hostFunctions{};
    uint32_t g_hostFunctionCount = 0;

    template <size_t I>
    PPC_FUNC(HostFunctionTrampoline)
    {
        const auto& rFunction = g_hostFunctions[I];

        if (rFunction.raw != nullptr)
        {
            rFunction.raw(ctx, base);
            return;
        }

        const auto pState = reinterpret_cast<lua_State*>(base + ctx.r3.u32);
        ctx.r3.u64 = static_cast<uint32_t>(rFunction.lua(pState));
    }

    template <size_t... I>
    std::array<PPCFunc*, sizeof...(I)> MakeTrampolines(std::index_sequence<I...>)
    {
        return { &HostFunctionTrampoline<I>... };
    }

    const std::array<PPCFunc*, kMaxHostFunctions> g_trampolines =
        MakeTrampolines(std::make_index_sequence<kMaxHostFunctions>{});

    uint32_t RegisterHostFunction(const HostFunction& in_function)
    {
        // The slots are handed out once at startup, so running out means the
        // table was sized wrong; bail out instead of writing past the array
        // (which would corrupt whatever static follows it).
        if (g_hostFunctionCount >= kMaxHostFunctions)
        {
            LOGF_ERROR("KhronosLua: no free host function slots (max {})", kMaxHostFunctions);
            return 0;
        }

        const auto index = g_hostFunctionCount++;
        g_hostFunctions[index] = in_function;

        const auto address = kHostFunctionBase + index * kHostFunctionStride;
        g_memory.InsertFunction(address, g_trampolines[index]);
        return address;
    }

    uint32_t RegisterLuaFunction(int (*in_pFunction)(lua_State*))
    {
        HostFunction function{};
        function.lua = in_pFunction;
        return RegisterHostFunction(function);
    }

    // ---------------------------------------------------------------------
    // Guest memory helpers
    // ---------------------------------------------------------------------

    constexpr uint32_t kMinValidAddress = 0x20000;

    bool IsValidGuestAddress(uint32_t in_address)
    {
        return in_address >= kMinValidAddress;
    }

    uint8_t ReadU8(uint32_t in_address)
    {
        return IsValidGuestAddress(in_address) ? *reinterpret_cast<volatile uint8_t*>(g_memory.base + in_address) : 0;
    }

    uint16_t ReadU16(uint32_t in_address)
    {
        if (!IsValidGuestAddress(in_address))
            return 0;

        return ByteSwap(*reinterpret_cast<volatile uint16_t*>(g_memory.base + in_address));
    }

    uint32_t ReadU32(uint32_t in_address)
    {
        if (!IsValidGuestAddress(in_address))
            return 0;

        return ByteSwap(*reinterpret_cast<volatile uint32_t*>(g_memory.base + in_address));
    }

    float ReadF32(uint32_t in_address)
    {
        const auto bits = ReadU32(in_address);
        float value{};
        memcpy(&value, &bits, sizeof(value));
        return value;
    }

    void WriteU8(uint32_t in_address, uint8_t in_value)
    {
        if (IsValidGuestAddress(in_address))
            *reinterpret_cast<volatile uint8_t*>(g_memory.base + in_address) = in_value;
    }

    void WriteU16(uint32_t in_address, uint16_t in_value)
    {
        if (IsValidGuestAddress(in_address))
            *reinterpret_cast<volatile uint16_t*>(g_memory.base + in_address) = ByteSwap(in_value);
    }

    void WriteU32(uint32_t in_address, uint32_t in_value)
    {
        if (IsValidGuestAddress(in_address))
            *reinterpret_cast<volatile uint32_t*>(g_memory.base + in_address) = ByteSwap(in_value);
    }

    void WriteF32(uint32_t in_address, float in_value)
    {
        uint32_t bits{};
        memcpy(&bits, &in_value, sizeof(bits));
        WriteU32(in_address, bits);
    }

    std::string ReadGuestString(uint32_t in_address, size_t in_maxLength = 256)
    {
        std::string result;

        if (!IsValidGuestAddress(in_address))
            return result;

        const auto* pText = reinterpret_cast<const char*>(g_memory.base + in_address);

        while (result.size() < in_maxLength && pText[result.size()] != '\0')
            result.push_back(pText[result.size()]);

        return result;
    }

    // Buffer for C strings handed to the guest Lua API (which expects pointers
    // into guest memory). Lua copies the string when pushed, so one buffer can
    // be reused, but two results passed to the same call alias each other.
    constexpr uint32_t kStringScratchSize = 0x400;
    uint32_t g_stringScratchAddress = 0;

    char* GuestString(std::string_view in_text)
    {
        if (g_stringScratchAddress == 0)
            g_stringScratchAddress = g_memory.MapVirtual(Guest_New(kStringScratchSize));

        auto* pBuffer = reinterpret_cast<char*>(g_memory.base + g_stringScratchAddress);
        const auto length = std::min(in_text.size(), static_cast<size_t>(kStringScratchSize - 1));
        memcpy(pBuffer, in_text.data(), length);
        pBuffer[length] = '\0';
        return pBuffer;
    }

    // ---------------------------------------------------------------------
    // Lua helpers
    // ---------------------------------------------------------------------

    void PushString(lua_State* in_pState, std::string_view in_text)
    {
        lua50::lua_pushstring(in_pState, GuestString(in_text));
    }

    // Pushes a string built on the host. The guest Lua API takes a pointer
    // into guest memory (a host pointer is not a valid Lua address, so the
    // string silently came back wrong), and Lua copies the bytes when it
    // interns them, so the scratch buffer / temporary allocation is free to
    // go as soon as lua_pushlstring returns.
    void PushHostString(lua_State* in_pState, std::string_view in_text)
    {
        if (in_text.size() < kStringScratchSize)
        {
            lua50::lua_pushlstring(in_pState, GuestString(in_text), in_text.size());
            return;
        }

        const auto address = g_memory.MapVirtual(Guest_New(in_text.size() + 1));
        memcpy(g_memory.base + address, in_text.data(), in_text.size());
        g_memory.base[address + in_text.size()] = '\0';

        lua50::lua_pushlstring(in_pState, reinterpret_cast<const char*>(g_memory.base + address), in_text.size());

        Guest_Delete(g_memory.base + address);
    }

    void SetGlobal(lua_State* in_pState, std::string_view in_name, int in_valueIndex)
    {
        // Resolve a relative index to an absolute one first: pushing the name
        // shifts the stack, so a negative index would refer to the name string.
        const auto top = lua50::lua_gettop(in_pState);
        const auto valueIndex = in_valueIndex < 0 ? top + in_valueIndex + 1 : in_valueIndex;

        PushString(in_pState, in_name);
        lua50::lua_pushvalue(in_pState, valueIndex);
        lua50::lua_settable(in_pState, lua50::LUA_GLOBALSINDEX);
    }

    // Accepts numbers, "0x1C8"-style hex strings and decimal strings (the
    // Khronos scripts pass offsets both ways, including negative hex).
    double ParseNumber(const char* in_pText)
    {
        if (in_pText == nullptr)
            return 0.0;

        auto* pText = in_pText;

        while (std::isspace(static_cast<unsigned char>(*pText)))
            pText++;

        bool negative = false;

        if (*pText == '-')
        {
            negative = true;
            pText++;
        }
        else if (*pText == '+')
        {
            pText++;
        }

        double value = 0.0;

        if (pText[0] == '0' && (pText[1] == 'x' || pText[1] == 'X'))
        {
            uint64_t parsed = 0;
            pText += 2;

            while (std::isxdigit(static_cast<unsigned char>(*pText)))
            {
                const auto digit = std::isdigit(static_cast<unsigned char>(*pText))
                    ? (*pText - '0')
                    : (std::tolower(static_cast<unsigned char>(*pText)) - 'a' + 10);

                parsed = parsed * 16 + static_cast<uint64_t>(digit);
                pText++;
            }

            value = static_cast<double>(parsed);
        }
        else
        {
            value = strtod(pText, nullptr);
        }

        return negative ? -value : value;
    }

    double ToNumber(lua_State* in_pState, int in_index)
    {
        switch (lua50::lua_type(in_pState, in_index))
        {
            case lua50::LUA_TNUMBER:
                return lua50::lua_tonumber(in_pState, in_index);

            case lua50::LUA_TSTRING:
                return ParseNumber(lua50::lua_tostring(in_pState, in_index));

            default:
                return 0.0;
        }
    }

    uint32_t ToAddress(lua_State* in_pState, int in_index)
    {
        return static_cast<uint32_t>(static_cast<int64_t>(ToNumber(in_pState, in_index)));
    }

    std::string ToStdString(lua_State* in_pState, int in_index)
    {
        if (lua50::lua_type(in_pState, in_index) != lua50::LUA_TSTRING)
            return {};

        return lua50::lua_tostring(in_pState, in_index);
    }

    bool ToBoolean(lua_State* in_pState, int in_index)
    {
        return lua50::lua_toboolean(in_pState, in_index) != 0;
    }

    // ---------------------------------------------------------------------
    // Native primitives exposed to the bootstrap chunk as __khronos_native
    // ---------------------------------------------------------------------

    int NativeRead8(lua_State* in_pState)
    {
        lua50::lua_pushnumber(in_pState, ReadU8(ToAddress(in_pState, 1)));
        return 1;
    }

    int NativeRead16(lua_State* in_pState)
    {
        lua50::lua_pushnumber(in_pState, ReadU16(ToAddress(in_pState, 1)));
        return 1;
    }

    int NativeRead32(lua_State* in_pState)
    {
        lua50::lua_pushnumber(in_pState, ReadU32(ToAddress(in_pState, 1)));
        return 1;
    }

    int NativeReadFloat(lua_State* in_pState)
    {
        lua50::lua_pushnumber(in_pState, ReadF32(ToAddress(in_pState, 1)));
        return 1;
    }

    int NativeWrite8(lua_State* in_pState)
    {
        WriteU8(ToAddress(in_pState, 1), static_cast<uint8_t>(ToNumber(in_pState, 2)));
        return 0;
    }

    int NativeWrite16(lua_State* in_pState)
    {
        WriteU16(ToAddress(in_pState, 1), static_cast<uint16_t>(ToNumber(in_pState, 2)));
        return 0;
    }

    int NativeWrite32(lua_State* in_pState)
    {
        WriteU32(ToAddress(in_pState, 1), static_cast<uint32_t>(static_cast<int64_t>(ToNumber(in_pState, 2))));
        return 0;
    }

    int NativeWriteFloat(lua_State* in_pState)
    {
        WriteF32(ToAddress(in_pState, 1), static_cast<float>(ToNumber(in_pState, 2)));
        return 0;
    }

    // setmeta(object, metatable) -> object
    int NativeSetMeta(lua_State* in_pState)
    {
        lua50::lua_pushvalue(in_pState, 2);
        lua50::lua_setmetatable(in_pState, 1);
        lua50::lua_pushvalue(in_pState, 1);
        return 1;
    }

    int NativeParse(lua_State* in_pState)
    {
        lua50::lua_pushnumber(in_pState, ToNumber(in_pState, 1));
        return 1;
    }

    int NativeReadString(lua_State* in_pState)
    {
        const auto text = ReadGuestString(ToAddress(in_pState, 1));
        PushString(in_pState, text);
        return 1;
    }

    // alloc(size) -> pointer
    int NativeAlloc(lua_State* in_pState)
    {
        const auto size = static_cast<uint32_t>(ToNumber(in_pState, 1));
        const auto pMemory = Guest_New(std::max<uint32_t>(size, 1));
        lua50::lua_pushnumber(in_pState, static_cast<double>(g_memory.MapVirtual(pMemory)));
        return 1;
    }

    int NativeFree(lua_State* in_pState)
    {
        const auto address = ToAddress(in_pState, 1);

        if (IsValidGuestAddress(address))
            Guest_Delete(g_memory.base + address);

        return 0;
    }

    int NativeLog(lua_State* in_pState)
    {
        const auto message = ToStdString(in_pState, 1);
        LOGF("KhronosLua: {}", message);
        return 0;
    }

    // where() -> "short_src:line" of the innermost script frame outside the
    // bootstrap chunk. The guest lua_Debug is read by offset (source +0x10,
    // currentline +0x14, short_src +0x20, 0x60 bytes): the host struct's
    // be<const char*> fields are not 4 bytes wide.
    int NativeWhere(lua_State* in_pState)
    {
        constexpr uint32_t kDebugSize = 0x60;

        auto* pBuffer = static_cast<uint8_t*>(Guest_New(kDebugSize + 4));
        auto* pDebug = reinterpret_cast<lua50::lua_Debug*>(pBuffer);
        auto* pWhat = reinterpret_cast<const char*>(pBuffer + kDebugSize);
        const auto debugAddress = g_memory.MapVirtual(pBuffer);

        memcpy(pBuffer + kDebugSize, "Sl", 3);

        std::string result = "?";

        for (int level = 1; level < 32; level++)
        {
            if (lua50::lua_getstack(in_pState, level, pDebug) == 0)
                break;

            lua50::lua_getinfo(in_pState, pWhat, pDebug);

            const auto source = ReadGuestString(ReadU32(debugAddress + 0x10));

            if (source == "=khronos" || source == "=[C]")
                continue;

            result = fmt::format("{}:{}", ReadGuestString(debugAddress + 0x20),
                static_cast<int32_t>(ReadU32(debugAddress + 0x14)));
            break;
        }

        Guest_Delete(pBuffer);
        PushString(in_pState, result);
        return 1;
    }

    // Mirrors a print() call into the host log. Arguments are read by type
    // (numbers with Lua 5.0's "%.14g"), never with lua_tostring on a number,
    // which would convert the stack slot in place before luaB_print sees it.
    void LogPrintArguments(lua_State* in_pState)
    {
        const auto count = lua50::lua_gettop(in_pState);
        std::string message;

        for (int i = 1; i <= count; i++)
        {
            if (i > 1)
                message.push_back('\t');

            switch (lua50::lua_type(in_pState, i))
            {
                case lua50::LUA_TSTRING:
                    message.append(lua50::lua_tostring(in_pState, i), lua50::lua_strlen(in_pState, i));
                    break;

                case lua50::LUA_TNUMBER:
                {
                    char buffer[64];
                    std::snprintf(buffer, sizeof(buffer), "%.14g", lua50::lua_tonumber(in_pState, i));
                    message += buffer;
                    break;
                }

                case lua50::LUA_TBOOLEAN:
                    message += lua50::lua_toboolean(in_pState, i) ? "true" : "false";
                    break;

                case lua50::LUA_TNIL:
                    message += "nil";
                    break;

                default:
                    message += "<";
                    message += lua50::lua_typename(in_pState, lua50::lua_type(in_pState, i));
                    message += ">";
                    break;
            }
        }

        LOGF("KhronosLua: {}", message);
    }

    // playerptr(id, is_amigo) -> guest address of the Sonicteam::Player::Object.
    // As Core.xex sub_88091C98: players from m_PlayerData[i].ActorID, amigos from
    // m_PlayerActorIDs[i], four slots each.
    int NativePlayerPointer(lua_State* in_pState)
    {
        const auto index = static_cast<uint32_t>(ToNumber(in_pState, 1));
        const auto isAmigo = ToBoolean(in_pState, 2);

        uint32_t result = 0;
        const auto pApp = AppMarathonRecomp::GetInstance();

        // No app yet while the boot-time self-test runs.
        if (const auto pGame = pApp != nullptr ? pApp->GetGame() : nullptr)
        {
            if (pGame->m_spActorManager.get() != nullptr && index < 4)
            {
                const uint32_t actorId = isAmigo ? pGame->m_PlayerActorIDs[index] : pGame->m_PlayerData[index].ActorID;

                if (actorId != 0xFFFFFFFF)
                {
                    if (const auto pPlayer = pGame->m_spActorManager->Find<Sonicteam::Player::Object>(actorId))
                        result = g_memory.MapVirtual(pPlayer);
                }
            }
        }

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    // plugin(pointer, name) -> guest address of the named IPlugIn, or 0
    int NativePlayerPlugIn(lua_State* in_pState)
    {
        const auto playerAddress = ToAddress(in_pState, 1);
        const auto name = ToStdString(in_pState, 2);

        uint32_t result = 0;

        if (IsValidGuestAddress(playerAddress))
        {
            auto* pPlayer = reinterpret_cast<Sonicteam::Player::Object*>(g_memory.base + playerAddress);

            if (const auto pPlugIn = pPlayer->FindPlugIn(name.c_str()))
                result = g_memory.MapVirtual(pPlugIn);
        }

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    int NativePlayerName(lua_State* in_pState)
    {
        const auto playerAddress = ToAddress(in_pState, 1);

        if (IsValidGuestAddress(playerAddress))
        {
            auto* pPlayer = reinterpret_cast<Sonicteam::Player::Object*>(g_memory.base + playerAddress);
            PushString(in_pState, std::string_view(pPlayer->m_Name.c_str()));
            return 1;
        }

        lua50::lua_pushnil(in_pState);
        return 1;
    }

    int NativePlayerState(lua_State* in_pState)
    {
        const auto playerAddress = ToAddress(in_pState, 1);
        uint32_t result = 0;

        if (IsValidGuestAddress(playerAddress))
        {
            auto* pPlayer = reinterpret_cast<Sonicteam::Player::Object*>(g_memory.base + playerAddress);

            if (const auto pStateMachine = pPlayer->GetStateMachine<Sonicteam::Player::State::Machine2>())
                result = pStateMachine->m_StateID;
        }

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    // setplayerstate(player, state, mode): Khronos' SetStateID (0x88092748) calls a virtual
    // of the player's IMachine (`[player + 0xE4]`) picked by mode: 0 -> +0x0C, 1 -> +0x10,
    // 3 -> +0x1C, others nothing. For Machine2, +0x0C (0x8221DF20) queues the state as the
    // pending id (+0x54) if a state object is registered for it, and the machine switches
    // on its next step. Writing m_StateID (+0x50) directly relabels the running state
    // without a transition.
    int NativeSetPlayerState(lua_State* in_pState)
    {
        const auto playerAddress = ToAddress(in_pState, 1);
        const auto stateId = static_cast<int32_t>(ToNumber(in_pState, 2));
        const auto mode = static_cast<int32_t>(ToNumber(in_pState, 3));

        if (!IsValidGuestAddress(playerAddress))
            return 0;

        uint32_t slot;

        switch (mode)
        {
            case 0: slot = 0x0C; break;
            case 1: slot = 0x10; break;
            case 3: slot = 0x1C; break;
            default: return 0;
        }

        const uint32_t machine = *reinterpret_cast<be<uint32_t>*>(g_memory.base + playerAddress + 0xE4);

        if (!IsValidGuestAddress(machine))
            return 0;

        const uint32_t vtable = *reinterpret_cast<be<uint32_t>*>(g_memory.base + machine);
        const uint32_t function = IsValidGuestAddress(vtable)
            ? static_cast<uint32_t>(*reinterpret_cast<be<uint32_t>*>(g_memory.base + vtable + slot))
            : 0;

        if (function >= PPC_CODE_BASE && function < PPC_CODE_BASE + PPC_CODE_SIZE && g_memory.FindFunction(function) != nullptr)
            GuestToHostFunction<uint32_t>(function, machine, stateId);

        return 0;
    }

    Sonicteam::Player::Object* FindPlayerObject(uint32_t in_index)
    {
        const auto pApp = AppMarathonRecomp::GetInstance();

        if (pApp == nullptr)
            return nullptr;

        const auto pGame = pApp->GetGame();

        if (pGame == nullptr || pGame->m_spActorManager.get() == nullptr)
            return nullptr;

        return pGame->GetPlayer(in_index);
    }

    // swapplayer(player, name): Khronos' SWAP (0x88092088) passes Memory.ptr and
    // lua_tostring(2) to 0x82195D20, the game's own character package swap. A nil name
    // is passed on as 0 like the DLL does (the game function takes another path then).
    constexpr uint32_t kPlayerSwap = 0x82195D20;

    int NativeSwapPlayer(lua_State* in_pState)
    {
        const auto playerAddress = ToAddress(in_pState, 1);
        const auto* pName = lua50::lua_tostring(in_pState, 2);

        if (IsValidGuestAddress(playerAddress))
            GuestToHostFunction<void>(kPlayerSwap, playerAddress, pName != nullptr ? g_memory.MapVirtual(pName) : 0u);

        return 0;
    }

    // playerinput(id) -> the input listener's state flags
    // (Sonicteam::Player::Input::ListenerNormal::m_State). Its ListenerState enum is the bit
    // layout input_detection.lub tests: 1 << 0 SouthPressed, 1 << 1 SouthDown, 1 << 2
    // SouthReleased, 1 << 5 SouthDoublePressed, 1 << 8 WestPressed2 (x down), 1 << 9 WestDown
    // (x hold), 1 << 10 WestReleased1, 1 << 16 RightTriggerPressed, 1 << 17 RightTriggerDown,
    // 1 << 18 RightTriggerReleased, 1 << 19 RightTriggerDoublePressed, 1 << 20 DPadRightPressed
    // and 1 << 21 DPadLeftPressed. Like Khronos' GetPlayerInput (0x88079420): the first of the
    // player's plug-ins (+0x114) that dynamic_casts from IPlugIn to Input::IListener, then that
    // listener's virtual +0x14 (ListenerNormal: m_State; ListenerVehicle etc. on vehicles).
    // The DLL casts with its own CRT copy and RTTI; the game's __RTDynamicCast and type
    // descriptors are the same thing. 0 when there is no player or no listener.
    constexpr uint32_t kRTDynamicCast = 0x826DF418;
    constexpr uint32_t kTypeDescriptorIPlugIn = 0x82B175E0;   // .?AVIPlugIn@Player@Sonicteam@@
    constexpr uint32_t kTypeDescriptorIListener = 0x82B17524; // .?AVIListener@Input@Player@Sonicteam@@

    int NativePlayerInput(lua_State* in_pState)
    {
        const auto index = static_cast<uint32_t>(ToNumber(in_pState, 1));

        uint32_t result = 0;

        if (const auto pPlayer = FindPlayerObject(index))
        {
            for (auto& spPlugIn : pPlayer->m_PlugIns)
            {
                if (spPlugIn.get() == nullptr)
                    continue;

                const auto listener = GuestToHostFunction<uint32_t>(kRTDynamicCast,
                    g_memory.MapVirtual(spPlugIn.get()), 0, kTypeDescriptorIPlugIn, kTypeDescriptorIListener, 0);

                if (listener == 0)
                    continue;

                const auto function = ReadU32(ReadU32(listener) + 0x14);

                if (function >= PPC_CODE_BASE && function < PPC_CODE_BASE + PPC_CODE_SIZE && g_memory.FindFunction(function) != nullptr)
                    result = GuestToHostFunction<uint32_t>(function, listener);

                break;
            }
        }

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    // playerrawinput(id, field) -> the player's pad state
    // (Sonicteam::SoX::Input::Manager::PadState): 0 is Buttons, 1..4 are the LeftStickX,
    // LeftStickY, RightStickX and RightStickY floats (the -1..1 values the scripts compare
    // against 0.1/0.3). Khronos' GetPlayerRawInput reads the same fields from the input
    // manager the doc's virtuals resolve for the player (`mgr + 0x10` Buttons, `mgr + 0x20` /
    // `+ 0x24` / `+ 0x2C` / `+ 0x30` the sticks).
    int NativePlayerRawInput(lua_State* in_pState)
    {
        const auto index = static_cast<uint32_t>(ToNumber(in_pState, 1));
        const auto field = static_cast<uint32_t>(ToNumber(in_pState, 2));

        double result = 0.0;

        if (const auto pPlayer = FindPlayerObject(index))
        {
            if (const auto pManager = pPlayer->GetInputManager())
            {
                const auto& rPadState = pManager->PadState;

                switch (field)
                {
                    case 0: result = static_cast<double>(rPadState.Buttons.get()); break;
                    case 1: result = static_cast<double>(rPadState.LeftStickX.get()); break;
                    case 2: result = static_cast<double>(rPadState.LeftStickY.get()); break;
                    case 3: result = static_cast<double>(rPadState.RightStickX.get()); break;
                    case 4: result = static_cast<double>(rPadState.RightStickY.get()); break;
                    default: break;
                }
            }
        }

        lua50::lua_pushnumber(in_pState, result);
        return 1;
    }

    // ---------------------------------------------------------------------
    // Chao::CSD (CsdObject/CProject/CScene/CNode) helpers
    // ---------------------------------------------------------------------
    //
    // The Khronos DLL's CsdObject/CProject/CScene/CNode metatables are Memory
    // wrappers around the game's Chao::CSD objects. Their layouts were read out of
    // Core.xex's bindings and cross-checked against the game's own CNode/CScene
    // methods:
    //
    //   Sonicteam::CsdObject + 0x24  m_pCsdProject
    //   Chao::CSD::CProject  + 0x10  m_Scenes (stdx::map<scene name, RCObject<CScene>>,
    //                                ordered with strcmp - not the pointer compare the
    //                                api's std::less<xpointer<const char>> would do)
    //   Chao::CSD::CScene    +0x70 m_pMotionPalette, +0x74 m_PrevMotionFrame,
    //                        +0x78 m_MotionFrame, +0x7C m_MotionSpeed,
    //                        +0x80 m_MotionStartFrame, +0x84 m_MotionEndFrame,
    //                        +0x90 m_Field90, +0xA8/+0xAC m_MotionRepeat ends,
    //                        +0xB0 m_MotionIndex
    //   CNode                +0x2C m_pMotionPattern, +0x40 text holder
    //
    // The stdx::map node is {_Left 0x00, _Parent 0x04, _Right 0x08, key 0x0C,
    // value 0x10, _Color 0x14, _Isnil 0x15} and the map itself is {proxy 0x00,
    // head 0x04, size 0x08} with `find` starting at head->_Parent.
    //
    // Where the DLL calls the game's own code, so do we (GuestToHostFunction):
    // the same functions Core.xex's bindings call. They are ordinary default.xex
    // functions, not part of the DLL.

    constexpr uint32_t kCsdProjectGetScene = 0x825CEB58; // (holder*, CProject*, name, motion, int) - creates if missing
    constexpr uint32_t kCsdSceneGetNode = 0x825CB970;   // (holder*, CScene*, const char* name)
    constexpr uint32_t kCsdRefCountRelease = 0x825C7328; // (RefCountObject*) - drops a reference
    constexpr uint32_t kCsdNodeSetText = 0x825CF700;    // (CNode*, const char*)
    constexpr uint32_t kCsdNodeSetPatternIndex = 0x825CED98; // (CNode*, int)
    constexpr uint32_t kCsdSceneSetMotion = 0x825CA448; // (CScene*, const char* name)
    constexpr uint32_t kCsdSceneSetMotionIndex = 0x825CA368; // (CScene*, int)

    // The scene lookup walks the project's m_Scenes tree with the strcmp ordering
    // the game uses. Returns the CScene* (RCObject<CScene>::m_pObject), or 0.
    uint32_t FindCsdScene(uint32_t in_project, std::string_view in_name)
    {
        const auto head = ReadU32(in_project + 0x10 + 0x04);

        if (head == 0)
            return 0;

        auto node = ReadU32(head + 0x04);

        while (node != 0 && node != head)
        {
            const auto key = ReadGuestString(ReadU32(node + 0x0C));
            const auto keyView = std::string_view(key);

            if (in_name < keyView)
                node = ReadU32(node + 0x00);
            else if (keyView < in_name)
                node = ReadU32(node + 0x08);
            else
                return ReadU32(ReadU32(node + 0x10) + 0x04);
        }

        return 0;
    }

    // csdproject(csdObject) -> Chao::CSD::CProject* (`[this + 0x24]`).
    int NativeCsdProject(lua_State* in_pState)
    {
        const auto csdObject = ToAddress(in_pState, 1);
        lua50::lua_pushnumber(in_pState, ReadU32(csdObject + 0x24));
        return 1;
    }

    // csdscene(project, name) -> Chao::CSD::CScene*.
    // Like the DLL's CProjectMeta:GetCScene, a scene missing from m_Scenes is
    // created with 0x825CEB58(holder, project, name, "", 0) rather than
    // reported as nil: HUD projects such as trickpoint start with no scenes.
    int NativeCsdScene(lua_State* in_pState)
    {
        const auto project = ToAddress(in_pState, 1);
        const auto* pName = lua50::lua_tostring(in_pState, 2);

        if (!IsValidGuestAddress(project) || pName == nullptr)
        {
            lua50::lua_pushnumber(in_pState, 0);
            return 1;
        }

        auto scene = FindCsdScene(project, pName);

        if (scene == 0)
        {
            // [0] RCObject<CScene>* holder, [4] "" motion name.
            auto* pHolder = Guest_New(8);
            const auto holderAddress = g_memory.MapVirtual(pHolder);
            WriteU32(holderAddress, 0);
            WriteU32(holderAddress + 4, 0);

            GuestToHostFunction<void>(kCsdProjectGetScene, holderAddress, project, pName,
                holderAddress + 4, 0);

            const auto refCounted = ReadU32(holderAddress);

            if (refCounted != 0)
            {
                scene = ReadU32(refCounted + 0x04);
                GuestToHostFunction<void>(kCsdRefCountRelease, refCounted);
            }

            Guest_Delete(pHolder);
        }

        lua50::lua_pushnumber(in_pState, scene);
        return 1;
    }

    // csdnode(scene, name) -> CNode* or 0.
    // The DLL's CSceneMeta:GetCNode calls 0x825CB970(holder, scene, name), which
    // stores a reference-counted RCObject<CNode> in the holder; the node is
    // [holder + 4]. The +1 reference it takes is dropped again with the game's
    // reference-count release (the DLL calls its own copy, 0x8807f9d0) so nodes
    // do not leak a reference per call.
    int NativeCsdNode(lua_State* in_pState)
    {
        const auto scene = ToAddress(in_pState, 1);
        const auto* pName = lua50::lua_tostring(in_pState, 2);

        uint32_t node = 0;

        if (IsValidGuestAddress(scene) && pName != nullptr)
        {
            auto* pHolder = Guest_New(4);
            const auto holderAddress = g_memory.MapVirtual(pHolder);
            WriteU32(holderAddress, 0);

            GuestToHostFunction<void>(kCsdSceneGetNode, holderAddress, scene, pName);

            const auto refCounted = ReadU32(holderAddress);

            if (refCounted != 0)
            {
                node = ReadU32(refCounted + 0x04);
                GuestToHostFunction<void>(kCsdRefCountRelease, refCounted);
            }

            Guest_Delete(pHolder);
        }

        lua50::lua_pushnumber(in_pState, node);
        return 1;
    }

    // csdsettext(node, text) -> CNode::SetText.
    int NativeCsdSetText(lua_State* in_pState)
    {
        const auto node = ToAddress(in_pState, 1);
        const auto* pText = lua50::lua_tostring(in_pState, 2);

        if (IsValidGuestAddress(node) && pText != nullptr)
            GuestToHostFunction<void>(kCsdNodeSetText, node, pText);

        return 0;
    }

    // csdsetpatternindex(node, index) -> CNode::SetPatternIndex.
    int NativeCsdSetPatternIndex(lua_State* in_pState)
    {
        const auto node = ToAddress(in_pState, 1);
        const auto index = static_cast<int32_t>(static_cast<int64_t>(ToNumber(in_pState, 2)));

        if (IsValidGuestAddress(node))
            GuestToHostFunction<void>(kCsdNodeSetPatternIndex, node, index);

        return 0;
    }

    // csdsetmotion(scene, name) -> CScene::SetMotionByName. The DLL sets the
    // "motion requested" flag (0x90) before the call and resets the frame state
    // and the repeat modes once the new motion is in.
    int NativeCsdSetMotion(lua_State* in_pState)
    {
        const auto scene = ToAddress(in_pState, 1);
        const auto* pName = lua50::lua_tostring(in_pState, 2);

        if (!IsValidGuestAddress(scene) || pName == nullptr)
            return 0;

        WriteU32(scene + 0x90, 1);
        GuestToHostFunction<void>(kCsdSceneSetMotion, scene, pName);
        WriteF32(scene + 0x74, 0.0f);
        WriteU32(scene + 0x90, 0);
        WriteF32(scene + 0x78, 0.0f);
        WriteU32(scene + 0xA8, 0);
        WriteU32(scene + 0xAC, 0);
        WriteF32(scene + 0x7C, 1.0f);
        return 0;
    }

    // csdsetmotionindex(scene, index) -> CScene::SetMotionIndex.
    int NativeCsdSetMotionIndex(lua_State* in_pState)
    {
        const auto scene = ToAddress(in_pState, 1);
        const auto index = static_cast<int32_t>(static_cast<int64_t>(ToNumber(in_pState, 2)));

        if (IsValidGuestAddress(scene))
            GuestToHostFunction<void>(kCsdSceneSetMotionIndex, scene, index);

        return 0;
    }

    // callfunc(address, ...) -> r3 of the callee
    int NativeCallFunction(lua_State* in_pState)
    {
        const auto address = ToAddress(in_pState, 1);
        const auto argCount = lua50::lua_gettop(in_pState) - 1;

        uint32_t result = 0;

        PPCFunc* pFunction = address >= PPC_CODE_BASE && address < PPC_CODE_BASE + PPC_CODE_SIZE
            ? g_memory.FindFunction(address)
            : nullptr;

        if (pFunction != nullptr)
        {
            auto& rCurrentCtx = *GetPPCContext();

            PPCContext newCtx;
            newCtx.r1 = rCurrentCtx.r1;
            newCtx.r13 = rCurrentCtx.r13;
            newCtx.fpscr = rCurrentCtx.fpscr;

            for (int i = 0; i < argCount && i < 8; i++)
            {
                const auto value = static_cast<uint64_t>(static_cast<int64_t>(ToNumber(in_pState, i + 2)));

                switch (i)
                {
                    case 0: newCtx.r3.u64 = value; break;
                    case 1: newCtx.r4.u64 = value; break;
                    case 2: newCtx.r5.u64 = value; break;
                    case 3: newCtx.r6.u64 = value; break;
                    case 4: newCtx.r7.u64 = value; break;
                    case 5: newCtx.r8.u64 = value; break;
                    case 6: newCtx.r9.u64 = value; break;
                    case 7: newCtx.r10.u64 = value; break;
                }
            }

            SetPPCContext(newCtx);
            pFunction(newCtx, g_memory.base);
            rCurrentCtx.fpscr = newCtx.fpscr;
            SetPPCContext(rCurrentCtx);

            result = newCtx.r3.u32;
        }
        else
        {
            LOGF("KhronosLua: CallFunc to unmapped address 0x{:08X}", address);
        }

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    // fctiwz: truncate toward zero, saturating; NaN gives 0x80000000.
    uint32_t TruncateToInt32(double in_value)
    {
        if (std::isnan(in_value) || in_value <= -2147483648.0)
            return 0x80000000;

        if (in_value >= 2147483647.0)
            return 0x7FFFFFFF;

        return static_cast<uint32_t>(static_cast<int32_t>(in_value));
    }

    // buffer(VectorMeta, {n = count, ...}) -> guest address of the packed words.
    // Core.xex Buffer (0x8807E960): one 4-byte word per argument that the guest
    // lua_isnumber accepts (truncated to int32), four floats for a table whose
    // metatable is VectorMeta (only components that are numbers), the address
    // of a userdata; anything else is skipped. The block is exactly as large as
    // what was written, allocated with the game's operator new.
    int NativeBuffer(lua_State* in_pState)
    {
        std::vector<uint32_t> words;

        PushString(in_pState, "n");
        lua50::lua_rawget(in_pState, 2);
        const auto count = static_cast<int>(lua50::lua_tonumber(in_pState, -1));
        lua50::lua_settop(in_pState, 2);

        for (int i = 1; i <= count; i++)
        {
            lua50::lua_rawgeti(in_pState, 2, i);
            const int value = lua50::lua_gettop(in_pState);

            if (lua50::lua_isnumber(in_pState, value))
            {
                words.push_back(TruncateToInt32(lua50::lua_tonumber(in_pState, value)));
            }
            else if (lua50::lua_type(in_pState, value) == lua50::LUA_TTABLE)
            {
                if (lua50::lua_getmetatable(in_pState, value) && lua50::lua_rawequal(in_pState, -1, 1))
                {
                    for (int component = 1; component <= 4; component++)
                    {
                        lua50::lua_rawgeti(in_pState, value, component);

                        if (lua50::lua_isnumber(in_pState, -1))
                        {
                            const auto single = static_cast<float>(lua50::lua_tonumber(in_pState, -1));
                            uint32_t bits{};
                            memcpy(&bits, &single, sizeof(bits));
                            words.push_back(bits);
                        }

                        lua50::lua_settop(in_pState, value + 1);
                    }
                }
            }
            else if (lua50::lua_isuserdata(in_pState, value))
            {
                // Raw guest address; lua_touserdata's host wrapper translates it.
                words.push_back(GuestToHostFunction<uint32_t>(sub_825D5768, in_pState, value));
            }

            lua50::lua_settop(in_pState, 2);
        }

        // Xbox traps on an empty Buffer(); allocate a word instead.
        auto* pMemory = static_cast<be<uint32_t>*>(Guest_New(std::max<size_t>(words.size(), 1) * 4));

        for (size_t i = 0; i < words.size(); i++)
            pMemory[i] = words[i];

        lua50::lua_pushnumber(in_pState, static_cast<double>(g_memory.MapVirtual(pMemory)));
        return 1;
    }

    // ---------------------------------------------------------------------
    // U8 archive directory listing (Khronos GetDirectoryARC)
    // ---------------------------------------------------------------------

    constexpr uint32_t kU8Magic = 0x55AA382D;
    constexpr uint32_t kU8HeaderSize = 0x20;
    constexpr uint32_t kU8NodeSize = 16;

    struct U8Node
    {
        uint32_t kind;
        std::string name;
        uint32_t offset;
        uint32_t length;
        uint32_t usize;
    };

    bool ParseU8(const std::vector<uint8_t>& in_rData, std::vector<U8Node>& out_nodes, uint32_t& out_nodeCount, uint32_t& out_stringOffset)
    {
        if (in_rData.size() < kU8HeaderSize)
            return false;

        auto readBigEndian = [&](size_t in_offset) -> uint32_t
        {
            return (uint32_t(in_rData[in_offset]) << 24) | (uint32_t(in_rData[in_offset + 1]) << 16)
                | (uint32_t(in_rData[in_offset + 2]) << 8) | uint32_t(in_rData[in_offset + 3]);
        };

        if (readBigEndian(0) != kU8Magic)
            return false;

        const auto entriesOffset = readBigEndian(4);

        if (entriesOffset + kU8NodeSize > in_rData.size())
            return false;

        out_nodeCount = readBigEndian(entriesOffset + 8);

        if (out_nodeCount == 0 || entriesOffset + out_nodeCount * kU8NodeSize > in_rData.size())
            return false;

        out_stringOffset = entriesOffset + out_nodeCount * kU8NodeSize;
        out_nodes.resize(out_nodeCount);

        for (uint32_t i = 0; i < out_nodeCount; i++)
        {
            const auto offset = entriesOffset + i * kU8NodeSize;
            const auto flags = readBigEndian(offset);
            auto& rNode = out_nodes[i];

            rNode.kind = flags >> 24;
            rNode.offset = readBigEndian(offset + 4);
            rNode.length = readBigEndian(offset + 8);
            rNode.usize = readBigEndian(offset + 12);

            const auto nameOffset = out_stringOffset + (flags & 0x00FFFFFF);
            rNode.name.clear();

            for (size_t c = nameOffset; c < in_rData.size() && in_rData[c] != 0; c++)
                rNode.name.push_back(static_cast<char>(in_rData[c]));
        }

        return true;
    }

    void CollectU8Directory(const std::vector<U8Node>& in_rNodes, uint32_t in_index, std::string& io_path,
        std::string_view in_prefix, std::string_view in_extension, std::vector<std::string>& out_names)
    {
        const auto& rNode = in_rNodes[in_index];

        if (in_index != 0)
        {
            if (!io_path.empty())
                io_path.push_back('/');

            io_path += rNode.name;
        }

        if (rNode.kind == 1)
        {
            const auto end = std::min<uint32_t>(rNode.length, static_cast<uint32_t>(in_rNodes.size()));

            for (auto child = in_index + 1; child < end; )
            {
                const auto childEnd = in_rNodes[child].kind == 1
                    ? std::min<uint32_t>(in_rNodes[child].length, static_cast<uint32_t>(in_rNodes.size()))
                    : child + 1;

                CollectU8Directory(in_rNodes, child, io_path, in_prefix, in_extension, out_names);
                child = childEnd;
            }
        }
        else if (io_path.size() > in_prefix.size() && io_path.compare(0, in_prefix.size(), in_prefix) == 0
            && io_path.size() > in_extension.size()
            && io_path.compare(io_path.size() - in_extension.size(), in_extension.size(), in_extension) == 0)
        {
            // Scripts expect bare file names ("physics_loader.lub").
            const auto slash = io_path.find_last_of('/');
            out_names.push_back(slash == std::string::npos ? io_path : io_path.substr(slash + 1));
        }

        if (in_index != 0)
        {
            io_path.resize(io_path.size() - rNode.name.size());

            if (!io_path.empty())
                io_path.pop_back();
        }
    }

    // GetDirectoryARC("game:\\xenon\\scripts\\...\\", "lub") -> { "name.lub", ... }
    int NativeDirectoryARC(lua_State* in_pState)
    {
        const auto path = ToStdString(in_pState, 1);
        auto extension = ToStdString(in_pState, 2);

        std::vector<std::string> names;

        std::string root = "game";

        if (const auto separator = path.find(":\\"); separator != std::string::npos)
            root = path.substr(0, separator);

        // The path inside the archive (no "game:" root, forward slashes).
        std::string prefix = path;

        if (const auto separator = prefix.find(":\\"); separator != std::string::npos)
            prefix.erase(0, separator + 2);

        std::replace(prefix.begin(), prefix.end(), '\\', '/');

        while (!prefix.empty() && prefix.back() == '/')
            prefix.pop_back();

        // Scripts of the game, mods and Khronos all live in scripts.arc.
        const auto archivePath = FileSystem::ResolvePath(root + ":\\xenon\\archives\\scripts.arc", true);

        std::ifstream stream(archivePath, std::ios::binary);

        if (stream.is_open())
        {
            std::vector<uint8_t> data((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());

            std::vector<U8Node> nodes;
            uint32_t nodeCount = 0;
            uint32_t stringOffset = 0;

            if (ParseU8(data, nodes, nodeCount, stringOffset))
            {
                std::string currentPath;
                CollectU8Directory(nodes, 0, currentPath, prefix, extension, names);
            }
            else
            {
                LOGF("KhronosLua: {} is not a U8 archive", archivePath.string());
            }
        }
        else
        {
            LOGF("KhronosLua: could not open {}", archivePath.string());
        }

        LOGF("KhronosLua: GetDirectoryARC(\"{}\", \"{}\") -> {} file(s)", path, extension, names.size());

        lua50::lua_newtable(in_pState);

        for (size_t i = 0; i < names.size(); i++)
        {
            lua50::lua_pushnumber(in_pState, static_cast<double>(i + 1));
            PushString(in_pState, names[i]);
            lua50::lua_settable(in_pState, -3);
        }

        return 1;
    }

    // ---------------------------------------------------------------------
    // Lua 5.0 string library
    // ---------------------------------------------------------------------
    // The game's Lua runtime has no string library at all: the image holds the
    // base, coroutine, table and math tables and no format/pattern code (not
    // even the "invalid option ... to 'format'" or "malformed pattern" error
    // strings). Khronos' Core.xex shipped a complete Lua 5.0, so its scripts
    // call string.format/find/gfind/sub/lower/upper. The primitives below
    // follow Lua 5.0's lstrlib.c so the scripts see the same results.

    constexpr size_t kMaxStringResult = 0x10000; // guard against absurd widths

    struct LuaString
    {
        const char* pData = nullptr;
        size_t length = 0;
    };

    // luaL_checklstring equivalent: accepts strings and numbers (numbers are
    // converted in place, as Lua does); anything else is the empty string so a
    // bad script argument can never take the game's Lua error path.
    LuaString ToLuaString(lua_State* in_pState, int in_index)
    {
        const auto type = lua50::lua_type(in_pState, in_index);

        if (type != lua50::LUA_TSTRING && type != lua50::LUA_TNUMBER)
            return { "", 0 };

        const auto pText = lua50::lua_tostring(in_pState, in_index);

        if (pText == nullptr)
            return { "", 0 };

        return { pText, lua50::lua_strlen(in_pState, in_index) };
    }

    // luaL_optnumber equivalent: absent (or nil) arguments take the default.
    double ToOptionalNumber(lua_State* in_pState, int in_index, double in_default)
    {
        const auto type = lua50::lua_type(in_pState, in_index);

        if (type == lua50::LUA_TNONE || type == lua50::LUA_TNIL)
            return in_default;

        return ToNumber(in_pState, in_index);
    }

    // posrelat from lstrlib.c: negative positions count from the end.
    long RelativePosition(double in_position, size_t in_length)
    {
        const auto position = static_cast<long>(in_position);

        if (position >= 0)
            return position;

        if (static_cast<size_t>(-position) > in_length)
            return 0;

        return static_cast<long>(in_length) + position + 1;
    }

    template <typename T>
    void AppendFormatted(std::string& io_output, const std::string& in_specifier, T in_value)
    {
        const int length = std::snprintf(nullptr, 0, in_specifier.c_str(), in_value);

        if (length <= 0 || static_cast<size_t>(length) > kMaxStringResult)
            return;

        const size_t offset = io_output.size();
        io_output.resize(offset + static_cast<size_t>(length) + 1);
        std::snprintf(io_output.data() + offset, static_cast<size_t>(length) + 1, in_specifier.c_str(), in_value);
        io_output.resize(offset + static_cast<size_t>(length));
    }

    // string.format(fmt, ...) as in Lua 5.0's str_format.
    int NativeStringFormat(lua_State* in_pState)
    {
        const auto format = ToLuaString(in_pState, 1);

        std::string output;
        int argument = 1; // stack index of the format string; bumped per conversion
        size_t position = 0;

        while (position < format.length)
        {
            const char c = format.pData[position++];

            if (c != '%')
            {
                output.push_back(c);
                continue;
            }

            if (position >= format.length)
            {
                output.push_back('%');
                break;
            }

            if (format.pData[position] == '%')
            {
                output.push_back('%');
                position++;
                continue;
            }

            // Flags, width and precision go straight to snprintf.
            std::string specifier = "%";

            while (position < format.length && std::strchr("-+ #0", format.pData[position]) != nullptr)
                specifier.push_back(format.pData[position++]);

            while (position < format.length && std::isdigit(static_cast<unsigned char>(format.pData[position])))
                specifier.push_back(format.pData[position++]);

            bool hasPrecision = false;
            long precision = 0;

            if (position < format.length && format.pData[position] == '.')
            {
                specifier.push_back(format.pData[position++]);
                hasPrecision = true;

                while (position < format.length && std::isdigit(static_cast<unsigned char>(format.pData[position])))
                {
                    precision = precision * 10 + (format.pData[position] - '0');
                    specifier.push_back(format.pData[position++]);
                }
            }

            if (position >= format.length)
            {
                output += specifier;
                break;
            }

            const char option = format.pData[position++];
            argument++;

            switch (option)
            {
                case 'c':
                {
                    AppendFormatted(output, specifier + "c", static_cast<int>(ToNumber(in_pState, argument)));
                    break;
                }
                case 'd':
                case 'i':
                {
                    AppendFormatted(output, specifier + "ld", static_cast<long>(ToNumber(in_pState, argument)));
                    break;
                }
                case 'o':
                case 'u':
                case 'x':
                case 'X':
                {
                    const auto value = static_cast<unsigned long>(static_cast<long long>(ToNumber(in_pState, argument)));
                    AppendFormatted(output, specifier + "l" + option, value);
                    break;
                }
                case 'e':
                case 'E':
                case 'f':
                case 'g':
                case 'G':
                {
                    AppendFormatted(output, specifier + option, ToNumber(in_pState, argument));
                    break;
                }
                case 's':
                {
                    const auto text = ToLuaString(in_pState, argument);
                    size_t length = text.length;

                    if (hasPrecision && precision >= 0 && static_cast<size_t>(precision) < length)
                        length = static_cast<size_t>(precision);

                    // snprintf stops at the first NUL, as Lua 5.0's sprintf did.
                    const std::string value(text.pData, length);

                    if (hasPrecision)
                        specifier.erase(specifier.find('.'));

                    AppendFormatted(output, specifier + "s", value.c_str());
                    break;
                }
                default:
                {
                    // Lua 5.0 raises an error for an unknown option; keep the
                    // text instead so a bad format cannot reach the panic path.
                    output += specifier;
                    output.push_back(option);
                    break;
                }
            }
        }

        PushHostString(in_pState, output);
        return 1;
    }

    // Lua 5.0 pattern matching, ported from lstrlib.c. The mod scripts use
    // anchored patterns with captures and character classes, e.g.
    // string.find(k, "^Get%u") and string.find(v, "^(.*)%.") .
    namespace Pattern
    {
        constexpr char kEscape = '%';
        constexpr int kMaxCaptures = 32;
        constexpr int kUnfinished = -1;
        constexpr int kPosition = -2;
        constexpr int kMaxDepth = 200;

        struct MatchState
        {
            const char* pSrcInit = nullptr;
            const char* pSrcEnd = nullptr;
            const char* pPatternEnd = nullptr;
            int level = 0;
            int depth = 0;

            struct Capture
            {
                const char* pInit = nullptr;
                int length = 0;
            } captures[kMaxCaptures];
        };

        struct DepthGuard
        {
            MatchState* pState;

            explicit DepthGuard(MatchState* in_pState) : pState(in_pState)
            {
                pState->depth++;
            }

            ~DepthGuard()
            {
                pState->depth--;
            }
        };

        const char* Match(MatchState* io_state, const char* in_s, const char* in_p);

        // Index of the first character after the class starting at `in_p'.
        // Returns nullptr for a malformed pattern (Lua raises an error there).
        const char* ClassEnd(MatchState* io_state, const char* in_p)
        {
            switch (*in_p++)
            {
                case kEscape:
                {
                    if (in_p == io_state->pPatternEnd)
                        return nullptr;

                    return in_p + 1;
                }
                case '[':
                {
                    if (*in_p == '^')
                        in_p++;

                    do
                    {
                        if (in_p == io_state->pPatternEnd)
                            return nullptr;

                        if (*in_p++ == kEscape && in_p < io_state->pPatternEnd)
                            in_p++;
                    } while (*in_p != ']');

                    return in_p + 1;
                }
                default:
                    return in_p;
            }
        }

        bool MatchClass(int in_c, int in_class)
        {
            bool result = false;

            switch (std::tolower(static_cast<unsigned char>(in_class)))
            {
                case 'a': result = std::isalpha(static_cast<unsigned char>(in_c)) != 0; break;
                case 'c': result = std::iscntrl(static_cast<unsigned char>(in_c)) != 0; break;
                case 'd': result = std::isdigit(static_cast<unsigned char>(in_c)) != 0; break;
                case 'l': result = std::islower(static_cast<unsigned char>(in_c)) != 0; break;
                case 'p': result = std::ispunct(static_cast<unsigned char>(in_c)) != 0; break;
                case 's': result = std::isspace(static_cast<unsigned char>(in_c)) != 0; break;
                case 'u': result = std::isupper(static_cast<unsigned char>(in_c)) != 0; break;
                case 'w': result = std::isalnum(static_cast<unsigned char>(in_c)) != 0; break;
                case 'x': result = std::isxdigit(static_cast<unsigned char>(in_c)) != 0; break;
                case 'z': result = in_c == 0; break;
                default: return in_class == in_c;
            }

            return std::islower(static_cast<unsigned char>(in_class)) ? result : !result;
        }

        bool MatchBracketClass(int in_c, const char* in_p, const char* in_classEnd)
        {
            bool positive = true;

            if (*(in_p + 1) == '^')
            {
                positive = false;
                in_p++;
            }

            while (++in_p < in_classEnd)
            {
                if (*in_p == kEscape)
                {
                    in_p++;

                    if (MatchClass(in_c, static_cast<unsigned char>(*in_p)))
                        return positive;
                }
                else if (*(in_p + 1) == '-' && in_p + 2 < in_classEnd)
                {
                    in_p += 2;

                    if (static_cast<unsigned char>(*(in_p - 2)) <= in_c && in_c <= static_cast<unsigned char>(*in_p))
                        return positive;
                }
                else if (static_cast<unsigned char>(*in_p) == in_c)
                {
                    return positive;
                }
            }

            return !positive;
        }

        // True when the class starting at in_p (ending before in_classEnd)
        // matches the character at in_s.
        bool SingleMatch(MatchState* io_state, const char* in_s, const char* in_p, const char* in_classEnd)
        {
            if (in_s >= io_state->pSrcEnd)
                return false;

            const int c = static_cast<unsigned char>(*in_s);

            switch (*in_p)
            {
                case '.': return true;
                case kEscape: return MatchClass(c, static_cast<unsigned char>(*(in_p + 1)));
                case '[': return MatchBracketClass(c, in_p, in_classEnd - 1);
                default: return static_cast<unsigned char>(*in_p) == c;
            }
        }

        const char* MatchBalance(MatchState* io_state, const char* in_s, const char* in_p)
        {
            if (in_p >= io_state->pPatternEnd - 1)
                return nullptr;

            if (in_s >= io_state->pSrcEnd || *in_s != *in_p)
                return nullptr;

            const int begin = static_cast<unsigned char>(*in_p);
            const int end = static_cast<unsigned char>(*(in_p + 1));
            int count = 1;

            for (const char* s = in_s + 1; s < io_state->pSrcEnd; s++)
            {
                if (static_cast<unsigned char>(*s) == end)
                {
                    if (--count == 0)
                        return s + 1;
                }
                else if (static_cast<unsigned char>(*s) == begin)
                {
                    count++;
                }
            }

            return nullptr;
        }

        const char* MaxExpand(MatchState* io_state, const char* in_s, const char* in_p, const char* in_suffix)
        {
            int i = 0;

            while (SingleMatch(io_state, in_s + i, in_p, in_suffix))
                i++;

            while (i >= 0)
            {
                const char* res = Match(io_state, in_s + i, in_suffix + 1);

                if (res != nullptr)
                    return res;

                i--;
            }

            return nullptr;
        }

        const char* MinExpand(MatchState* io_state, const char* in_s, const char* in_p, const char* in_suffix)
        {
            for (;;)
            {
                const char* res = Match(io_state, in_s, in_suffix + 1);

                if (res != nullptr)
                    return res;

                if (!SingleMatch(io_state, in_s, in_p, in_suffix))
                    return nullptr;

                in_s++;
            }
        }

        const char* StartCapture(MatchState* io_state, const char* in_s, const char* in_p, int in_what)
        {
            const int level = io_state->level;

            if (level >= kMaxCaptures)
                return nullptr;

            io_state->captures[level].length = in_what;
            io_state->captures[level].pInit = in_s;
            io_state->level = level + 1;

            const char* res = Match(io_state, in_s, in_p);

            if (res == nullptr)
                io_state->level--;

            return res;
        }

        const char* EndCapture(MatchState* io_state, const char* in_s, const char* in_p)
        {
            int level = io_state->level;

            for (level--; level >= 0; level--)
            {
                if (io_state->captures[level].length == kUnfinished)
                    break;
            }

            if (level < 0)
                return nullptr;

            io_state->captures[level].length = static_cast<int>(in_s - io_state->captures[level].pInit);

            const char* res = Match(io_state, in_s, in_p);

            if (res == nullptr)
                io_state->captures[level].length = kUnfinished;

            return res;
        }

        const char* MatchCapture(MatchState* io_state, const char* in_s, int in_level)
        {
            in_level -= '1';

            if (in_level < 0 || in_level >= io_state->level || io_state->captures[in_level].length == kUnfinished)
                return nullptr;

            const int length = io_state->captures[in_level].length;

            if (io_state->pSrcEnd - in_s < length)
                return nullptr;

            if (std::memcmp(io_state->captures[in_level].pInit, in_s, static_cast<size_t>(length)) != 0)
                return nullptr;

            return in_s + length;
        }

        const char* Match(MatchState* io_state, const char* in_s, const char* in_p)
        {
            if (io_state->depth >= kMaxDepth)
                return nullptr;

            const DepthGuard guard(io_state);

            while (in_p != io_state->pPatternEnd)
            {
                if (*in_p == '(')
                {
                    if (*(in_p + 1) == ')')
                        return StartCapture(io_state, in_s, in_p + 2, kPosition);

                    return StartCapture(io_state, in_s, in_p + 1, kUnfinished);
                }

                if (*in_p == ')')
                    return EndCapture(io_state, in_s, in_p + 1);

                if (*in_p == '$' && in_p + 1 == io_state->pPatternEnd)
                    return in_s == io_state->pSrcEnd ? in_s : nullptr;

                if (*in_p == kEscape)
                {
                    const char next = *(in_p + 1);

                    if (next == 'b')
                    {
                        in_s = MatchBalance(io_state, in_s, in_p + 2);

                        if (in_s == nullptr)
                            return nullptr;

                        in_p += 4;
                        continue;
                    }

                    if (next == 'f')
                    {
                        in_p += 2;

                        if (in_p == io_state->pPatternEnd || *in_p != '[')
                            return nullptr;

                        const char* ep = ClassEnd(io_state, in_p);

                        if (ep == nullptr)
                            return nullptr;

                        const int previous = in_s == io_state->pSrcInit ? '\0' : static_cast<unsigned char>(*(in_s - 1));
                        const int current = in_s == io_state->pSrcEnd ? '\0' : static_cast<unsigned char>(*in_s);

                        if (MatchBracketClass(previous, in_p, ep - 1) || !MatchBracketClass(current, in_p, ep - 1))
                            return nullptr;

                        in_p = ep;
                        continue;
                    }

                    if (std::isdigit(static_cast<unsigned char>(next)))
                    {
                        in_s = MatchCapture(io_state, in_s, next);

                        if (in_s == nullptr)
                            return nullptr;

                        in_p += 2;
                        continue;
                    }
                }

                // Default: a pattern class with an optional suffix.
                const char* ep = ClassEnd(io_state, in_p);

                if (ep == nullptr)
                    return nullptr;

                if (!SingleMatch(io_state, in_s, in_p, ep))
                {
                    if (*ep == '*' || *ep == '?' || *ep == '-')
                    {
                        in_p = ep + 1;
                        continue;
                    }

                    return nullptr;
                }

                switch (*ep)
                {
                    case '?':
                    {
                        const char* res = Match(io_state, in_s + 1, ep + 1);

                        if (res != nullptr)
                            return res;

                        in_p = ep + 1;
                        continue;
                    }
                    case '+':
                        return MaxExpand(io_state, in_s + 1, in_p, ep);
                    case '*':
                        return MaxExpand(io_state, in_s, in_p, ep);
                    case '-':
                        return MinExpand(io_state, in_s, in_p, ep);
                    default:
                        in_s++;
                        in_p = ep;
                        continue;
                }
            }

            return in_s;
        }
    }

    int PushOneCapture(lua_State* in_pState, Pattern::MatchState* io_state, int in_index,
        const char* in_matchStart, const char* in_matchEnd)
    {
        if (in_index >= io_state->level)
        {
            if (in_index == 0 && in_matchStart != nullptr)
                lua50::lua_pushlstring(in_pState, in_matchStart, static_cast<size_t>(in_matchEnd - in_matchStart));
            else
                PushHostString(in_pState, "");

            return 1;
        }

        const int length = io_state->captures[in_index].length;

        if (length == Pattern::kPosition)
        {
            lua50::lua_pushnumber(in_pState, static_cast<double>(io_state->captures[in_index].pInit - io_state->pSrcInit + 1));
            return 1;
        }

        if (length < 0)
            return 0; // unfinished capture: Lua raises an error here

        lua50::lua_pushlstring(in_pState, io_state->captures[in_index].pInit, static_cast<size_t>(length));
        return 1;
    }

    int PushCaptures(lua_State* in_pState, Pattern::MatchState* io_state, const char* in_matchStart, const char* in_matchEnd)
    {
        const int count = (io_state->level == 0 && in_matchStart != nullptr) ? 1 : io_state->level;

        for (int i = 0; i < count; i++)
            PushOneCapture(in_pState, io_state, i, in_matchStart, in_matchEnd);

        return count;
    }

    // string.find(s, pattern [, init [, plain]]) as in Lua 5.0's str_find_aux.
    // Returns start, end, then the captures, or nil when there is no match.
    int NativeStringFind(lua_State* in_pState)
    {
        const auto subject = ToLuaString(in_pState, 1);
        const auto pattern = ToLuaString(in_pState, 2);

        const long initPosition = RelativePosition(ToOptionalNumber(in_pState, 3, 1.0), subject.length) - 1;

        size_t offset = initPosition > 0 ? static_cast<size_t>(initPosition) : 0;

        if (offset > subject.length)
            offset = subject.length;

        const bool plain = ToBoolean(in_pState, 4);
        constexpr const char* kSpecials = "^$*+?.([%-";

        if (plain || std::strpbrk(pattern.pData, kSpecials) == nullptr)
        {
            const auto begin = subject.pData + offset;
            const auto end = subject.pData + subject.length;
            const auto match = std::search(begin, end, pattern.pData, pattern.pData + pattern.length);

            if (match != end || pattern.length == 0)
            {
                const double start = static_cast<double>(match - subject.pData + 1);
                lua50::lua_pushnumber(in_pState, start);
                lua50::lua_pushnumber(in_pState, start + static_cast<double>(pattern.length) - 1.0);
                return 2;
            }

            lua50::lua_pushnil(in_pState);
            return 1;
        }

        Pattern::MatchState state{};
        state.pSrcInit = subject.pData;
        state.pSrcEnd = subject.pData + subject.length;
        state.pPatternEnd = pattern.pData + pattern.length;

        const char* p = pattern.pData;
        bool anchor = false;

        if (*p == '^')
        {
            p++;
            anchor = true;
        }

        const char* s = subject.pData + offset;

        do
        {
            state.level = 0;
            const char* res = Pattern::Match(&state, s, p);

            if (res != nullptr)
            {
                lua50::lua_pushnumber(in_pState, static_cast<double>(s - subject.pData + 1));
                lua50::lua_pushnumber(in_pState, static_cast<double>(res - subject.pData));
                return PushCaptures(in_pState, &state, nullptr, nullptr) + 2;
            }
        } while (s++ < state.pSrcEnd && !anchor);

        lua50::lua_pushnil(in_pState);
        return 1;
    }

    // string.sub(s, i [, j]) as in Lua 5.0's str_sub.
    int NativeStringSub(lua_State* in_pState)
    {
        const auto subject = ToLuaString(in_pState, 1);

        long start = RelativePosition(ToNumber(in_pState, 2), subject.length);
        long end = RelativePosition(ToOptionalNumber(in_pState, 3, -1.0), subject.length);

        if (start < 1)
            start = 1;

        if (end > static_cast<long>(subject.length))
            end = static_cast<long>(subject.length);

        if (start <= end)
            PushHostString(in_pState, std::string_view(subject.pData + start - 1, static_cast<size_t>(end - start + 1)));
        else
            PushHostString(in_pState, "");

        return 1;
    }

    int NativeStringLen(lua_State* in_pState)
    {
        const auto subject = ToLuaString(in_pState, 1);
        lua50::lua_pushnumber(in_pState, static_cast<double>(subject.length));
        return 1;
    }

    int NativeStringRep(lua_State* in_pState)
    {
        const auto subject = ToLuaString(in_pState, 1);
        const auto count = static_cast<long>(ToNumber(in_pState, 2));

        std::string output;

        if (count > 0 && subject.length > 0
            && subject.length <= kMaxStringResult / static_cast<size_t>(count))
        {
            output.reserve(subject.length * static_cast<size_t>(count));

            for (long i = 0; i < count; i++)
                output.append(subject.pData, subject.length);
        }

        PushHostString(in_pState, output);
        return 1;
    }

    int NativeStringByte(lua_State* in_pState)
    {
        const auto subject = ToLuaString(in_pState, 1);

        long position = RelativePosition(ToOptionalNumber(in_pState, 2, 1.0), subject.length);

        if (position < 1)
            position = 1;

        long end = RelativePosition(ToOptionalNumber(in_pState, 3, static_cast<double>(position)), subject.length);

        if (end > static_cast<long>(subject.length))
            end = static_cast<long>(subject.length);

        if (position > end)
            return 0;

        const int count = static_cast<int>(end - position + 1);

        for (int i = 0; i < count; i++)
            lua50::lua_pushnumber(in_pState, static_cast<unsigned char>(subject.pData[position - 1 + i]));

        return count;
    }

    int NativeStringChar(lua_State* in_pState)
    {
        const int count = lua50::lua_gettop(in_pState);

        std::string output;

        for (int i = 1; i <= count; i++)
            output.push_back(static_cast<char>(static_cast<int>(ToNumber(in_pState, i))));

        PushHostString(in_pState, output);
        return 1;
    }

    template <bool tUpper>
    int NativeStringCase(lua_State* in_pState)
    {
        const auto subject = ToLuaString(in_pState, 1);

        std::string output(subject.pData, subject.length);

        for (auto& rCharacter : output)
        {
            const auto c = static_cast<unsigned char>(rCharacter);
            rCharacter = static_cast<char>(tUpper ? std::toupper(c) : std::tolower(c));
        }

        PushHostString(in_pState, output);
        return 1;
    }

    int NativeStringLower(lua_State* in_pState)
    {
        return NativeStringCase<false>(in_pState);
    }

    int NativeStringUpper(lua_State* in_pState)
    {
        return NativeStringCase<true>(in_pState);
    }

    // ---------------------------------------------------------------------
    // Lua `bit` library (Khronos' Core.xex extension)
    // ---------------------------------------------------------------------
    // Khronos' DLL installed a `bit` table with uppercase names; its scripts
    // use bit.AND / bit.OR on the mission's temporary-flag words, whose flags
    // go up to 2^32 (dll_helpers/flag_manager.lub). Values are Lua numbers
    // holding unsigned 32-bit integers, and the results come back unsigned
    // (`bit.AND(4294967295 - x, 4294967295)` is khr_utilities.lub's BitNOT).

    uint32_t ToBitValue(lua_State* in_pState, int in_index)
    {
        const auto value = ToNumber(in_pState, in_index);

        if (value != value) // NaN
            return 0;

        auto wrapped = std::fmod(std::floor(value), 4294967296.0);

        if (wrapped < 0.0)
            wrapped += 4294967296.0;

        return static_cast<uint32_t>(wrapped);
    }

    int NativeBitAnd(lua_State* in_pState)
    {
        const int count = lua50::lua_gettop(in_pState);
        uint32_t result = count > 0 ? ToBitValue(in_pState, 1) : 0;

        for (int i = 2; i <= count; i++)
            result &= ToBitValue(in_pState, i);

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    int NativeBitOr(lua_State* in_pState)
    {
        const int count = lua50::lua_gettop(in_pState);
        uint32_t result = count > 0 ? ToBitValue(in_pState, 1) : 0;

        for (int i = 2; i <= count; i++)
            result |= ToBitValue(in_pState, i);

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    int NativeBitXor(lua_State* in_pState)
    {
        const int count = lua50::lua_gettop(in_pState);
        uint32_t result = count > 0 ? ToBitValue(in_pState, 1) : 0;

        for (int i = 2; i <= count; i++)
            result ^= ToBitValue(in_pState, i);

        lua50::lua_pushnumber(in_pState, static_cast<double>(result));
        return 1;
    }

    int NativeBitNot(lua_State* in_pState)
    {
        lua50::lua_pushnumber(in_pState, static_cast<double>(~ToBitValue(in_pState, 1)));
        return 1;
    }

    // Mission global flags. The game's own GetGlobalFlag/SetGlobalFlag Lua C functions only exist
    // in the mission VM's state (and expect a userdata); Khronos' scripts call them from every
    // state with the mission pointer. See patches/lua_flag_patches.cpp.
    int NativeGetGlobalFlag(lua_State* in_pState)
    {
        uint32_t value = 0;

        MissionFlagAccess::GetGlobalFlag(ToAddress(in_pState, 1), ToAddress(in_pState, 2), value);

        lua50::lua_pushnumber(in_pState, static_cast<double>(value));
        return 1;
    }

    int NativeSetGlobalFlag(lua_State* in_pState)
    {
        MissionFlagAccess::SetGlobalFlag(ToAddress(in_pState, 1), ToAddress(in_pState, 2), ToAddress(in_pState, 3));
        return 0;
    }

    // ---------------------------------------------------------------------
    // Bootstrap chunk: the Lua side of the Khronos API
    // ---------------------------------------------------------------------

    // Keep in sync with g_nativeEntries (registered in EnsureInitialized()).
    // InstallState opens the standard libraries before running this chunk, so
    // it may use them; before that, a state without a base library failed with
    // "attempt to call global `type' (a nil value)" and took the game's
    // panic/exit path.
    constexpr const char* kBootstrapSource = R"KHRONOS(
local N = __khronos_native

-- N.parse converts numbers and strings ("0x1C8", "-0x10", decimal) itself and
-- yields 0 for anything else, so it replaces the base library's type/tonumber.
local function toNumber(value)
    return N.parse(value)
end

-- Calls fn(arg[1], ..., arg[n]) without the base library's unpack().
local function callArgs(fn, arg)
    local count = arg.n or 0
    if count == 0 then return fn() end
    if count == 1 then return fn(arg[1]) end
    if count == 2 then return fn(arg[1], arg[2]) end
    if count == 3 then return fn(arg[1], arg[2], arg[3]) end
    if count == 4 then return fn(arg[1], arg[2], arg[3], arg[4]) end
    if count == 5 then return fn(arg[1], arg[2], arg[3], arg[4], arg[5]) end
    if count == 6 then return fn(arg[1], arg[2], arg[3], arg[4], arg[5], arg[6]) end
    if count == 7 then return fn(arg[1], arg[2], arg[3], arg[4], arg[5], arg[6], arg[7]) end
    return fn(arg[1], arg[2], arg[3], arg[4], arg[5], arg[6], arg[7], arg[8])
end

-- Calls fn(first, arg[1], ..., arg[n]).
local function callArgsWithFirst(fn, first, arg)
    local count = arg.n or 0
    if count == 0 then return fn(first) end
    if count == 1 then return fn(first, arg[1]) end
    if count == 2 then return fn(first, arg[1], arg[2]) end
    if count == 3 then return fn(first, arg[1], arg[2], arg[3]) end
    if count == 4 then return fn(first, arg[1], arg[2], arg[3], arg[4]) end
    if count == 5 then return fn(first, arg[1], arg[2], arg[3], arg[4], arg[5]) end
    if count == 6 then return fn(first, arg[1], arg[2], arg[3], arg[4], arg[5], arg[6]) end
    if count == 7 then return fn(first, arg[1], arg[2], arg[3], arg[4], arg[5], arg[6], arg[7]) end
    return fn(first, arg[1], arg[2], arg[3], arg[4], arg[5], arg[6], arg[7], arg[8])
end

-- Unimplemented bindings ------------------------------------------------------
-- Every name Core.xex registers with lua_pushstring + lua_pushcclosure. Looking
-- one up where this port lacks it is logged once per state with the script
-- location; the lookup still yields nil, so behaviour does not change.

local DLL_BINDINGS = {
    AND = true, AddState = true, ApplyToScene = true, AsFloat = true, AsInt = true,
    AttachArc = true, Buffer = true, CNode = true, CProject = true, CScene = true, CallFunc = true,
    CallFuncF = true, Clear = true, ClearDebugLog = true, CloseFile = true, Connect = true,
    CsdObject = true, DetachArc = true, Disconnect = true, DynamicLink = true, FMove = true,
    File = true, Free = true, GetActor = true, GetActorALL = true, GetActorID = true,
    GetActorPTR = true, GetAmbientLight = true, GetAmbientLightNI = true, GetBYTE = true,
    GetBias = true, GetCNode = true, GetCProject = true, GetCScene = true,
    GetCurrentAmbientLight = true, GetCurrentDirectionalLight = true, GetDLLVersion = true,
    GetDWORD = true, GetDirectionalLightMain = true, GetDirectionalLightNI = true,
    GetDirectionalLightSub = true, GetDirectoryARC = true, GetErrorCode = true, GetFLOAT = true,
    GetFixture = true, GetIMachine = true, GetIPluginByName = true, GetInstance = true,
    GetInstanceClass = true, GetInstanceSetData = true, GetKeyFrame = true, GetKeyFrameEnd = true,
    GetKeyFrameRate = true, GetKeyFrameStart = true, GetKhronoController = true, GetMachine2 = true,
    GetMatrix = true, GetMotionIndex = true, GetMotionRepeatFlag = true, GetName = true,
    GetPTR = true, GetPathARC = true, GetPatternIndex = true, GetPointer = true, GetPosition = true,
    GetPropData = true, GetRTTI = true, GetSceneActor = true, GetSceneActorEx = true,
    GetSceneParam = true, GetSceneParamManager = true, GetSize = true, GetStateContext = true,
    GetStateID = true, GetString = true, GetStringPTR = true, GetText = true, GetTime = true,
    GetTimePass = true, GetVector = true, HOOK = true, IDynamicLink = true, IEventerListener = true,
    IVariable = true, Initialize = true, IsMotionEnd = true, IsValidPTR = true, LObject2 = true,
    LoadArc = true, LoadResource = true, LuaCommonStateConnectRef = true, Memory = true,
    Move = true, OR = true, OnStateConnect = true, OpenAutomaticDead = true, OpenBody = true,
    OpenBodyList = true, OpenEffect = true, OpenEventer = true, OpenFrame = true,
    OpenGameMaster = true, OpenGauge = true, OpenGravity = true, OpenImpulse = true,
    OpenInput = true, OpenLightDash = true, OpenLockOn = true, OpenModel = true, OpenOther = true,
    OpenOtherParameter = true, OpenPackage = true, OpenPath = true, OpenPerformance = true,
    OpenPostureControl = true, OpenScore = true, OpenSound = true, OpenState = true,
    OpenStateEx = true, OpenStateExConnect = true, OpenWeapons = true, OpenZock = true,
    PathExistARC = true, Player = true, QueryProtect = true, ReadFile = true, Reload = true,
    ReloadScene = true, RemovePlugin = true, RemoveStateByID = true, Render = true, SBL = true,
    SBR = true, SWAP = true, Scaling = true, SendMessage = true, SetActorPTR = true, SetBYTE = true,
    SetBias = true, SetDWORD = true, SetFLOAT = true, SetKeyFrame = true, SetKeyFrameEnd = true,
    SetKeyFrameRate = true, SetKeyFrameStart = true, SetMatrix = true, SetMode = true,
    SetMotion = true, SetMotionIndex = true, SetMotionRepeatMode = true, SetName = true,
    SetPatternIndex = true, SetPointer = true, SetPosition = true, SetScale = true,
    SetStateID = true, SetStateIDF = true, SetString = true, SetText = true, SetTime = true,
    SetTimePass = true, SetVector = true, ShowDebugLog = true, StateIMachine = true,
    StopMotion = true, Transformation = true, Uint64 = true, UnloadArc = true, Update = true,
    UpdateMotionFlag = true, WriteFile = true, XMMATRIX = true, cgetmetatable = true, free = true,
    malloc = true,
}

local reportedBindings = {}

local function reportMissing(kind, key)
    if not DLL_BINDINGS[key] then return end

    local id = kind .. "." .. key

    if reportedBindings[id] then return end

    reportedBindings[id] = true
    N.log("unimplemented Khronos binding " .. id .. " at " .. N.where())
end

-- Gives a method table a fallback that reports missing DLL names.
local function trapMissing(methods, kind)
    N.setmeta(methods, { __index = function(_, key) reportMissing(kind, key) end })
end

-- Vector --------------------------------------------------------------------

local VectorMT = {}
VectorMT.__index = function(_, key) reportMissing("Vector", key) end

local function newVector(x, y, z, w)
    local vector = { x, y, z, w }
    vector.x, vector.y, vector.z, vector.w = x, y, z, w
    return N.setmeta(vector, VectorMT)
end

function Vector(x, y, z, w)
    return newVector(x or 0, y or 0, z or 0, w or 1)
end

local function vectorComponent(vector, index, name)
    if vector == nil then return 0 end
    return vector[name] or vector[index] or 0
end

VectorMT.__add = function(a, b)
    return newVector(vectorComponent(a, 1, "x") + vectorComponent(b, 1, "x"),
        vectorComponent(a, 2, "y") + vectorComponent(b, 2, "y"),
        vectorComponent(a, 3, "z") + vectorComponent(b, 3, "z"), 1)
end

VectorMT.__sub = function(a, b)
    return newVector(vectorComponent(a, 1, "x") - vectorComponent(b, 1, "x"),
        vectorComponent(a, 2, "y") - vectorComponent(b, 2, "y"),
        vectorComponent(a, 3, "z") - vectorComponent(b, 3, "z"), 1)
end

VectorMT.__tostring = function(vector)
    if string ~= nil then
        return string.format("Vector(%f, %f, %f, %f)", vector.x, vector.y, vector.z, vector.w)
    end
    return "Vector"
end

-- Memory --------------------------------------------------------------------

-- As in the DLL, a Memory is `{ptr, move}`: Move() only grows `move`,
-- accessors work on `ptr + move`, FMove() folds `move` into `ptr`, and
-- __eq/GetPTR/IsValidPTR look at `ptr` alone. GetPointer() returns
-- Memory(value) even for a null field, never nil: scripts test chains with
-- `== Memory(0)` (khronos.collision.IsOnGuideSpline) or IsValidPTR(), and a
-- nil there made every such test take the wrong branch.

local MemoryMT = {}
MemoryMT.__index = MemoryMT
trapMissing(MemoryMT, "Memory")

local function newMemory(pointer, move)
    return N.setmeta({ ptr = pointer, move = move }, MemoryMT)
end

function Memory(pointer)
    return newMemory(toNumber(pointer), 0)
end

local function memoryAddress(memory, offset)
    local address = memory.ptr + (memory.move or 0)

    if offset ~= nil then
        address = address + toNumber(offset)
    end

    return address
end

-- Setters take `(value)` or `(offset, value)`.
local function setterArgs(memory, a, b)
    if b ~= nil then
        return memoryAddress(memory, a), b
    end

    return memoryAddress(memory), a
end

MemoryMT.__eq = function(a, b)
    if a == nil or b == nil then return false end
    if a.ptr == nil or b.ptr == nil then return false end
    return a.ptr == b.ptr
end

MemoryMT.__tostring = function(memory)
    if string ~= nil then
        return string.format("Memory(0x%08X)", memoryAddress(memory))
    end
    return "Memory"
end

function MemoryMT:GetPTR() return self.ptr end
-- Large-page (heap) and image addresses start at 0x40000000, in recomp as on the console.
function MemoryMT:IsValidPTR() return self.ptr > 1073741824 end
function MemoryMT:Move(offset) return newMemory(self.ptr, (self.move or 0) + toNumber(offset)) end
function MemoryMT:FMove(offset) return newMemory(memoryAddress(self, offset or 0), 0) end
MemoryMT.ADD = MemoryMT.Move

-- The getters take an optional offset, which the Khronos scripts use as a
-- shorthand for `:Move(offset):Get...()` (khronos.collision.GetGroundNormal
-- reads `posture:GetFLOAT("0x3B0")`).
function MemoryMT:GetPointer(offset) return newMemory(N.read32(memoryAddress(self, offset)), 0) end
function MemoryMT:GetBYTE(offset) return N.read8(memoryAddress(self, offset)) end
function MemoryMT:GetDWORD(offset) return N.read32(memoryAddress(self, offset)) end
function MemoryMT:GetFLOAT(offset) return N.readfloat(memoryAddress(self, offset)) end

function MemoryMT:GetVector(offset)
    local address = memoryAddress(self, offset)
    return newVector(N.readfloat(address), N.readfloat(address + 4),
        N.readfloat(address + 8), N.readfloat(address + 12))
end

local function pointerValue(value)
    if type ~= nil and type(value) == "table" then
        return memoryAddress(value)
    end

    return toNumber(value)
end

function MemoryMT:SetPointer(a, b)
    local address, value = setterArgs(self, a, b)
    N.write32(address, pointerValue(value))
    return self
end
MemoryMT.SetPointerValue = MemoryMT.SetPointer

function MemoryMT:SetBYTE(a, b)
    local address, value = setterArgs(self, a, b)
    N.write8(address, toNumber(value))
end

function MemoryMT:SetDWORD(a, b)
    local address, value = setterArgs(self, a, b)
    N.write32(address, toNumber(value))
end

function MemoryMT:SetFLOAT(a, b)
    local address, value = setterArgs(self, a, b)
    N.writefloat(address, toNumber(value))
end

function MemoryMT:SetVector(a, b)
    local address, vector = setterArgs(self, a, b)
    N.writefloat(address, vectorComponent(vector, 1, "x"))
    N.writefloat(address + 4, vectorComponent(vector, 2, "y"))
    N.writefloat(address + 8, vectorComponent(vector, 3, "z"))
    N.writefloat(address + 12, vectorComponent(vector, 4, "w"))
end

-- Lua 5.0: the extra arguments of a vararg function live in `arg`, and `...`
-- is only accepted after a named parameter.
function MemoryMT.CallFunc(self, ...)
    return callArgsWithFirst(N.callfunc, memoryAddress(self), arg)
end

function MemoryMT:GetActorID() return N.read32(self.ptr + 84) end

function MemoryMT:GetIPluginByName(name)
    return Memory(N.plugin(self.ptr, name))
end

function MemoryMT:GetName() return N.playername(self.ptr) end
function MemoryMT:GetStateID() return N.playerstate(self.ptr) end
-- The DLL reads the mode (stack index 3) only when lua_gettop >= 4.
function MemoryMT:SetStateID(...)
    local mode = 0
    if arg.n >= 3 then mode = toNumber(arg[2]) end
    N.setplayerstate(self.ptr, toNumber(arg[1]), mode)
end

-- Character swap (super_manager, physics_manager). The DLL does nothing with no argument.
function MemoryMT:SWAP(...)
    if arg.n >= 1 then N.swapplayer(self.ptr, arg[1]) end
end

-- The player's position. Khronos' GetPosition reads `[self + 0xDC]`
-- (Sonicteam::Player::Object::m_spPostureControl) and returns
-- `Vector(...)` of `+ 0xB0` (IPostureControl::m_Position); SetPosition writes
-- the same 16-byte vector (x,y,z,w), defaulting w to 1. Scripts read the
-- result as pos[1..3] (`khronos.player.GetPlayerPosition`) and as .x/.y/.z.
function MemoryMT:GetPosition()
    local posture = N.read32(self.ptr + 220)

    if posture == 0 then
        return newVector(0, 0, 0, 1)
    end

    return Memory(posture + 176):GetVector()
end

function MemoryMT:SetPosition(x, y, z, w)
    local posture = N.read32(self.ptr + 220)

    if posture == 0 then
        return
    end

    local position = Memory(posture + 176)

    if type(x) == "table" then
        position:SetVector(x)
    else
        position:SetVector(newVector(toNumber(x or 0), toNumber(y or 0), toNumber(z or 0), w or 1))
    end
end

-- player table ----------------------------------------------------------------
-- Khronos' DLL installed a global `player` table of input helpers that none of the
-- scripts define: input_detection.lub calls player.GetPlayerInput(id) and
-- player.GetPlayerRawInput(id), and flag_manager.lub / player_utilites.lub call
-- player.print(text).

player = player or {}

if player.GetPlayerInput == nil then
    -- The player's input listener state flags (ListenerNormal::m_State). The bit
    -- layout is the listener's ListenerState enum, e.g. 1 = a down, 2 = a hold,
    -- 4 = a released, 32 = a double press, 256 = x down, 512 = x hold,
    -- 1024 = x released, 65536 = rt down, 131072 = rt hold, 262144 = rt released,
    -- 524288 = rt double press, 1048576 = dpad right, 2097152 = dpad left.
    player.GetPlayerInput = function(player_id)
        return N.playerinput(toNumber(player_id or 0))
    end
end

if player.GetPlayerRawInput == nil then
    -- The player's pad state: Buttons is the PadButton mask (2 = b, 16 = y,
    -- 64/128/256/512 = dpad up/down/left/right, 1024 = start, 2048 = select,
    -- 4096/8192 = lb/rb, 16384 = lt, 32768 = rt, 65536/131072 = l3/r3); the sticks
    -- are -1..1 floats.
    player.GetPlayerRawInput = function(player_id)
        local id = toNumber(player_id or 0)

        return {
            Buttons = N.playerrawinput(id, 0),
            LStickX = N.playerrawinput(id, 1),
            LStickY = N.playerrawinput(id, 2),
            RStickX = N.playerrawinput(id, 3),
            RStickY = N.playerrawinput(id, 4),
        }
    end
end

if player.print == nil then
    player.print = function(text)
        N.log(text)
    end
end

-- CsdObject ----------------------------------------------------------------
-- Khronos' CsdObject/CProject/CScene/CNode wrappers are Memory objects with
-- their own metatables over the game's Chao::CSD objects. The Csd chain and the
-- guest calls it makes (CScene::SetMotionByName, CNode::SetText,
-- CScene::GetNode...) are implemented in khronos_lua.cpp.

-- A Memory-derived metatable: the wrapper's own methods win, everything else
-- falls back to MemoryMT (the scripts also call Move/GetPTR/SetFLOAT on scenes,
-- e.g. `scene:Move("0x80"):SetFLOAT(frame)`).
local function deriveMemoryMeta(meta, kind)
    meta.__index = function(object, key)
        local value = meta[key]

        if value == nil then
            value = rawget(MemoryMT, key)
        end

        if value == nil then
            reportMissing(kind, key)
        end

        return value
    end

    meta.__eq = MemoryMT.__eq
    meta.__tostring = MemoryMT.__tostring
    return meta
end

local CsdObjectMT = deriveMemoryMeta({}, "CsdObject")
local CProjectMT = deriveMemoryMeta({}, "CProject")
local CSceneMT = deriveMemoryMeta({}, "CScene")
local CNodeMT = deriveMemoryMeta({}, "CNode")

-- Player --------------------------------------------------------------------
-- Core.xex: Player(id, ai) is Memory(ptr) with its metatable swapped to
-- PlayerMeta (defaults ID = 0, ActorPTR = 0, AI = false; falls back to
-- MemoryMeta), and stores ID, Flags = 0 and AI on the object.

local PlayerMT = deriveMemoryMeta({ ID = 0, ActorPTR = 0, AI = false }, "Player")

function Player(id, is_amigo)
    local index = toNumber(id or 0)
    local amigo = is_amigo == true
    local player = N.setmeta({ ptr = N.playerptr(index, amigo), move = 0 }, PlayerMT)
    player.ID = index
    player.Flags = 0
    player.AI = amigo
    return player
end

-- Re-resolves ptr from ID/AI (the actor may have been swapped) and returns self.
function PlayerMT:Reload()
    self.ptr = N.playerptr(self.ID, self.AI)
    return self
end

-- The DLL builds these with Memory(ptr) and swaps the metatable, so a missing
-- object is a null one, not nil (the natives ignore null pointers).
local function newCsdObject(pointer, meta)
    return N.setmeta({ ptr = pointer or 0, move = 0 }, meta)
end

function CsdObject(pointer)
    return newCsdObject(toNumber(pointer), CsdObjectMT)
end

-- Sonicteam::CsdObject + 0x24 -> Chao::CSD::CProject.
function CsdObjectMT:GetCProject()
    return newCsdObject(N.csdproject(self.ptr), CProjectMT)
end

-- Chao::CSD::CProject + 0x10 -> the m_Scenes map, looked up by scene name.
function CProjectMT:GetCScene(name)
    return newCsdObject(N.csdscene(self.ptr, tostring(name)), CSceneMT)
end

-- Chao::CSD::CScene -> CNode by name (the game's CScene::GetNode).
function CSceneMT:GetCNode(name)
    return newCsdObject(N.csdnode(self.ptr, tostring(name)), CNodeMT)
end

-- Chao::CSD::CScene state: offsets match api/Chao/CSD/Manager/csdmScene.h.

function CSceneMT:SetKeyFrame(frame)
    local value = toNumber(frame)
    N.writefloat(self.ptr + 116, value) -- 0x74 m_PrevMotionFrame
    N.writefloat(self.ptr + 120, value) -- 0x78 m_MotionFrame
end

function CSceneMT:GetKeyFrame() return N.readfloat(self.ptr + 120) end

function CSceneMT:SetKeyFrameRate(rate) N.writefloat(self.ptr + 124, toNumber(rate)) end -- 0x7C m_MotionSpeed
function CSceneMT:GetKeyFrameRate() return N.readfloat(self.ptr + 124) end

function CSceneMT:SetKeyFrameStart(frame) N.writefloat(self.ptr + 128, toNumber(frame)) end -- 0x80
function CSceneMT:GetKeyFrameStart() return N.readfloat(self.ptr + 128) end

function CSceneMT:SetKeyFrameEnd(frame) N.writefloat(self.ptr + 132, toNumber(frame)) end -- 0x84
function CSceneMT:GetKeyFrameEnd() return N.readfloat(self.ptr + 132) end

function CSceneMT:SetMotion(name) N.csdsetmotion(self.ptr, tostring(name)) end
function CSceneMT:SetMotionIndex(index) N.csdsetmotionindex(self.ptr, toNumber(index)) end

function CSceneMT:GetMotionIndex() return N.read32(self.ptr + 176) end -- 0xB0

function CSceneMT:SetMotionRepeatMode(mode) N.write32(self.ptr + 168, toNumber(mode)) end -- 0xA8 m_EndRepeatType
function CSceneMT:GetMotionRepeatFlag() return N.read32(self.ptr + 168) end

function CSceneMT:UpdateMotionFlag()
    N.write32(self.ptr + 168, 0) -- 0xA8
    N.write32(self.ptr + 172, 0) -- 0xAC
end

function CSceneMT:IsMotionEnd() return N.read32(self.ptr + 144) ~= 0 end -- 0x90 m_Field90

-- Clears the palette resource flag at +0x38 (what the DLL's Reload writes).
function CSceneMT:Reload()
    local palette = N.read32(self.ptr + 112) -- 0x70 m_pMotionPalette

    if palette ~= 0 then
        local resource = N.read32(palette + 8)

        if resource ~= 0 then
            N.write32(resource + 56, 0) -- 0x38
        end
    end
end

-- Chao::CSD::CNode: m_pMotionPattern at 0x2C, text holder at 0x40.

function CNodeMT:SetText(text) N.csdsettext(self.ptr, tostring(text)) end

function CNodeMT:GetText()
    local holder = N.read32(self.ptr + 64) -- 0x40

    if holder == 0 then
        return ""
    end

    local text = N.read32(holder + 4) -- stdx::string _Bx (buffer or pointer)

    if text == 0 then
        return ""
    end

    return N.readstring(text)
end

-- The Khronos DLL has no GetCString (its method is GetText), but
-- ui_utilities.GetFontText calls it anyway.
CNodeMT.GetCString = CNodeMT.GetText

function CNodeMT:SetPatternIndex(index) N.csdsetpatternindex(self.ptr, toNumber(index)) end

function CNodeMT:GetPatternIndex()
    local motionPattern = N.read32(self.ptr + 44) -- 0x2C m_pMotionPattern

    if motionPattern == 0 then
        return 0
    end

    local resource = N.read32(motionPattern + 8)

    if resource == 0 then
        return 0
    end

    -- PatternIndexFlags is the float at +0x40; the index is it / 10000 (truncated).
    local value = N.readfloat(resource + 64) * 0.0001

    if value >= 0 then
        return math.floor(value)
    end

    return math.ceil(value)
end

-- Buffer --------------------------------------------------------------------

-- Core.xex: BufferMeta = { count = 0, __index = BufferMeta, Free } whose own
-- metatable is { __index = MemoryMeta }; no __eq. Buffer(...) always packs its
-- arguments, even one (Buffer(ptr) is a block holding ptr), and returns
-- Memory(block) with BufferMeta and count = number of arguments. Free frees
-- ptr unconditionally.

local BufferMT = { count = 0 }
BufferMT.__index = BufferMT
N.setmeta(BufferMT, {
    __index = function(_, key)
        local value = rawget(MemoryMT, key)

        if value == nil then
            reportMissing("Buffer", key)
        end

        return value
    end
})

function Buffer(...)
    local object = Memory(N.buffer(VectorMT, arg))
    N.setmeta(object, BufferMT)
    object.count = arg.n
    return object
end

function BufferMT:Free()
    N.free(self.ptr)
end

-- DebugLabel ----------------------------------------------------------------

local DebugLabelMT = {}
DebugLabelMT.__index = DebugLabelMT
trapMissing(DebugLabelMT, "DebugLabel")

function DebugLabel(text, x, y)
    return N.setmeta({ text = text or "", x = x or 0, y = y or 0 }, DebugLabelMT)
end

function DebugLabelMT:SetText(text) self.text = text or "" end
function DebugLabelMT:GetText() return self.text end

-- Globals -------------------------------------------------------------------

function GetDirectoryARC(path, extension) return N.directoryarc(path, extension) end

-- String library -------------------------------------------------------------
-- The game's Lua has no string library at all; Khronos' Core.xex shipped a
-- complete Lua 5.0, so its scripts call string.format/find/gfind/sub/... .

if string == nil then
    string = {}
end

if string.format == nil then string.format = N.strformat end
if string.find == nil then string.find = N.strfind end
if string.sub == nil then string.sub = N.strsub end
if string.len == nil then string.len = N.strlen end
if string.rep == nil then string.rep = N.strrep end
if string.byte == nil then string.byte = N.strbyte end
if string.char == nil then string.char = N.strchar end
if string.lower == nil then string.lower = N.strlower end
if string.upper == nil then string.upper = N.strupper end

-- Lua 5.0's gfind returns an iterator over the captures of each match, or
-- over the whole match when the pattern has no captures.
if string.gfind == nil then
    string.gfind = function(subject, pattern)
        local position = 1
        local length = string.len(subject)

        return function()
            while position <= length do
                local first, last, capture = string.find(subject, pattern, position)

                if first == nil then
                    return nil
                end

                if last >= first then
                    position = last + 1

                    if capture ~= nil then
                        return capture
                    end

                    return string.sub(subject, first, last)
                end

                position = first + 1
            end

            return nil
        end
    end
end

-- Bit library ----------------------------------------------------------------
-- Khronos' DLL installed a `bit` table with uppercase names (bit.AND/bit.OR
-- on the mission's temporary-flag words, flags up to 2^32).

if bit == nil then
    bit = {}
end

if bit.AND == nil then bit.AND = N.bitand end
if bit.OR == nil then bit.OR = N.bitor end
if bit.XOR == nil then bit.XOR = N.bitxor end
if bit.NOT == nil then bit.NOT = N.bitnot end

-- Mission temporary flags -----------------------------------------------------
-- GetTemporaryFlag/SetTemporaryFlag are Khronos' DLL helpers over the mission
-- VM's flag array (Sonicteam::Mission::VirtualMachine::m_TemporaryFlags,
-- big-endian ints at +0x1C4; the game bounds the index at 32). flag_manager.lub
-- reserves handles 21 and 22.

local MISSION_TEMPORARY_FLAGS = 452 -- 0x1C4

function GetTemporaryFlag(mission_ptr, handle)
    if mission_ptr == nil or mission_ptr == 0 or handle == nil then
        return 0
    end

    return N.read32(mission_ptr + MISSION_TEMPORARY_FLAGS + handle * 4)
end

function SetTemporaryFlag(mission_ptr, handle, value)
    if mission_ptr == nil or mission_ptr == 0 or handle == nil then
        return
    end

    N.write32(mission_ptr + MISSION_TEMPORARY_FLAGS + handle * 4, value or 0)
end

-- Mission global flags --------------------------------------------------------
-- The game's own GetGlobalFlag/SetGlobalFlag Lua C functions (0x825156B0 / 0x82515600) only exist
-- in the mission VM's state, and they take the mission as a userdata. Khronos' scripts call these
-- names from every state with the mission pointer as a number, so the states that never get the
-- game's mission API need them from here. The primitives dispatch MsgGetGlobalFlag /
-- MsgSetGlobalFlag through the receiver at [mission + 4] (patches/lua_flag_patches.cpp).

function GetGlobalFlag(mission_ptr, flag_id)
    if mission_ptr == nil or mission_ptr == 0 or flag_id == nil then
        return 0
    end

    return N.getglobalflag(toNumber(mission_ptr), toNumber(flag_id))
end

function SetGlobalFlag(mission_ptr, flag_id, value)
    if mission_ptr == nil or mission_ptr == 0 or flag_id == nil then
        return
    end

    N.setglobalflag(toNumber(mission_ptr), toNumber(flag_id), toNumber(value))
end

-- Khronos' math aliases (khr_utilities.lua normally defines these, but the
-- helpers they replace are used by scripts that run before it).

-- Missing DLL globals are reported like missing methods.
if _G ~= nil then
    local globalsMeta = getmetatable(_G) or {}
    local previousIndex = globalsMeta.__index

    globalsMeta.__index = function(globals, key)
        if previousIndex ~= nil then
            local value

            if type(previousIndex) == "function" then
                value = previousIndex(globals, key)
            else
                value = previousIndex[key]
            end

            if value ~= nil then
                return value
            end
        end

        reportMissing("global", key)
    end

    N.setmeta(_G, globalsMeta)
end
)KHRONOS";

    // Exercises the string library the bootstrap installs. Returns a string
    // listing the checks that failed ("" when all of them passed).
    constexpr const char* kStringSelfTestSource = R"KHRONOS(
local problems = ""

local function check(name, condition)
    if not condition then
        problems = problems .. name .. "; "
    end
end

check("format int", string.format("%d", 42) == "42")
check("format float", string.format("%.2f", 1.5) == "1.50")
check("format string", string.format("%s!", "hi") == "hi!")
check("format hex", string.format("%X", 255) == "FF")
check("format zero pad", string.format("%08d", 7) == "00000007")
check("format width", string.format("%20s", "x") == string.rep(" ", 19) .. "x")
check("format percent", string.format("100%%") == "100%")

local first, last = string.find("GetPlayer", "^Get%u")
check("find anchor", first == 1 and last == 4)

local captureStart, captureEnd, capture = string.find("scripts/stage/khronos/khronos.lub", "^(.*)%.")
check("find capture", captureStart == 1 and capture == "scripts/stage/khronos/khronos")

check("find miss", string.find("getPlayer", "^Get%u") == nil)

check("sub", string.sub("abcdef", 2, 4) == "bcd")
check("sub from end", string.sub("abcdef", -2) == "ef")
check("len", string.len("abcd") == 4)
check("lower", string.lower("AbC") == "abc")
check("upper", string.upper("AbC") == "ABC")
check("rep", string.rep("ab", 3) == "ababab")
check("byte", string.byte("A") == 65)
check("char", string.char(65, 66) == "AB")

local parts = ""
for part in string.gfind("a/b/c", "([^/]+)") do
    parts = parts .. part
end
check("gfind", parts == "abc")

-- bit (61680 = 0xF0F0, 4080 = 0x0FF0; no hex literals in Lua 5.0)
check("bit and", bit.AND(61680, 4080) == 240)
check("bit or", bit.OR(61680, 4080) == 65520)
check("bit xor", bit.XOR(61680, 4080) == 65280)
check("bit not", bit.NOT(0) == 4294967295)
check("bit flag bit 31", bit.AND(2147483648, 2147483648) == 2147483648)
check("bit and miss", bit.AND(5, 2) == 0)

-- Mission temporary flags: handle 21 lives at +452 + 21*4 = 536.
local scratch = __khronos_native.alloc(1024)
__khronos_native.write32(scratch + 536, 0)
check("temporary flag reads zero", GetTemporaryFlag(scratch, 21) == 0)
SetTemporaryFlag(scratch, 21, 1234)
check("temporary flag round trip", GetTemporaryFlag(scratch, 21) == 1234)
check("temporary flag address", __khronos_native.read32(scratch + 536) == 1234)

-- Mission global flags: a mission with no message receiver at +4 makes the calls no-ops instead
-- of errors (the game's C functions would fault on the pointer argument). alloc does not zero,
-- and a stale pointer left at +4 would get a real MsgSetGlobalFlag.
__khronos_native.write32(scratch + 4, 0)
check("global flag no mission", GetGlobalFlag(nil, 123) == 0)
check("global flag no receiver", GetGlobalFlag(scratch, 123) == 0)
SetGlobalFlag(scratch, 123, 1)
SetGlobalFlag(nil, 123, 1)
__khronos_native.free(scratch)

-- The `player` table: a state with no player yet reads zero (the queries return numbers,
-- never nil, so khronos.input's bit.AND calls work whether or not a player exists).
check("player table", type(player) == "table")
check("player input number", type(player.GetPlayerInput(0)) == "number")
check("player raw buttons number", type(player.GetPlayerRawInput(0).Buttons) == "number")
check("player raw stick number", type(player.GetPlayerRawInput(0).LStickX) == "number")
-- Index 4 never has a player (GameImp::GetPlayer takes 0..3); nil and 0 are the real player,
-- whose buttons may be held.
check("player no input", player.GetPlayerInput(4) == 0)
check("player raw no buttons", player.GetPlayerRawInput(4).Buttons == 0)
check("player print", type(player.print) == "function")

-- Missing-binding reporting: names outside the DLL list read as nil, silently.
check("missing global nil", KhronosSelfTestNoSuchGlobal == nil)
check("missing method nil", Memory(0).KhronosSelfTestNoSuchMethod == nil)
check("missing csd method nil", CsdObject(0):GetCProject().KhronosSelfTestNoSuchMethod == nil)
check("missing vector field nil", Vector(1, 2, 3).KhronosSelfTestNoSuchField == nil)
check("csd falls back to memory", CsdObject(0).GetPTR ~= nil)
check("where string", type(__khronos_native.where()) == "string")

-- Player position: Memory(0) has no posture control (+0xDC), so GetPosition returns
-- a zero Vector instead of erroring and SetPosition is a no-op.
local zeroPosition = Memory(0):GetPosition()
check("position zero", zeroPosition[1] == 0 and zeroPosition[2] == 0 and zeroPosition[3] == 0)
check("position named", zeroPosition.x == 0 and zeroPosition.y == 0 and zeroPosition.z == 0)
Memory(0):SetPosition(1, 2, 3)
check("swap method", type(Memory(0).SWAP) == "function")
Memory(0):SWAP("sonic_new")

-- Memory follows the DLL: Move() grows `move` and leaves `ptr` (and __eq) alone,
-- accessors use ptr + move, FMove() folds, and a null field reads as Memory(0).
local cell = __khronos_native.alloc(16)
__khronos_native.write32(cell, 0)
__khronos_native.write32(cell + 4, cell)
local base = Memory(cell)
check("memory move keeps ptr", base:Move(4).ptr == cell and base:Move(4).move == 4)
check("memory move eq", base:Move(4) == base)
check("memory null pointer", base:GetPointer() == Memory(0))
check("memory null pointer not nil", base:GetPointer() ~= nil)
check("memory move pointer", base:Move(4):GetPointer().ptr == cell)
check("memory getter offset", base:Move(2):GetDWORD(2) == cell)
check("memory fmove", base:FMove(4).ptr == cell + 4 and base:FMove(4).move == 0)
base:Move(8):SetFLOAT(2.5)
check("memory setter move", __khronos_native.readfloat(cell + 8) == 2.5)
base:SetDWORD(12, 77)
check("memory setter offset", __khronos_native.read32(cell + 12) == 77)
check("memory valid", base:IsValidPTR() and not Memory(0):IsValidPTR())
check("memory null chain", Memory(0):GetPointer("0x180"):Move("0x8"):GetPointer() == Memory(0))
local amigo = Player(9, true)
check("player fields", amigo.ID == 9 and amigo.AI == true and amigo.Flags == 0 and amigo.ActorPTR == 0)
check("player reload", amigo:Reload() == amigo and amigo.ptr == 0 and amigo:GetPTR() == 0)
check("player eq memory", Player(9) == Memory(0))
__khronos_native.free(cell)

-- Chao::CSD wrappers: like the DLL, a null object stays an object (never nil) all
-- the way down CsdObject -> GetCProject -> GetCScene -> GetCNode, the natives ignore
-- it, and the wrappers resolve the Memory methods through their derived metatables.
local csd = CsdObject(0)
check("csd object", csd ~= nil and csd:GetPTR() == 0)
check("csd project method", type(csd.GetCProject) == "function")
check("csd memory method", type(csd.Move) == "function" and type(csd.GetFLOAT) == "function")
local nullScene = csd:GetCProject():GetCScene("score")
check("csd null scene", nullScene ~= nil and nullScene:GetPTR() == 0)
nullScene:SetMotion("Intro_Anim")
check("csd null node", nullScene:GetCNode("num"):GetPTR() == 0)
nullScene:GetCNode("num"):SetText("0")

-- Buffer packs like the DLL: numbers (and numeric strings) as int32 words, Vectors as
-- four floats, other values skipped; Free and the Memory methods resolve through it.
local packed = Buffer(81930, -1, Vector(1, 2, 3, 4), "7", {}, nil)
local packedAt = packed.ptr
check("buffer words", __khronos_native.read32(packedAt) == 81930
    and __khronos_native.read32(packedAt + 4) == 4294967295
    and __khronos_native.readfloat(packedAt + 8) == 1
    and __khronos_native.readfloat(packedAt + 20) == 4
    and __khronos_native.read32(packedAt + 24) == 7)
check("buffer count", packed.count == 6)
check("buffer methods", type(packed.Free) == "function" and type(packed.GetPTR) == "function")
check("buffer getptr", packed:GetPTR() == packedAt)
packed:Free()
local single = Buffer(1234)
check("buffer single packs", __khronos_native.read32(single.ptr) == 1234 and single.count == 1)
single:Free()

return problems
)KHRONOS";

    // ---------------------------------------------------------------------
    // State installation
    // ---------------------------------------------------------------------

    const char* g_chunkSource = nullptr;
    size_t g_chunkOffset = 0;
    size_t g_chunkLength = 0;
    uint32_t g_bootstrapAddress = 0;
    size_t g_bootstrapCapacity = 0;

    PPC_FUNC(ChunkReader)
    {
        if (g_chunkSource == nullptr || g_chunkOffset >= g_chunkLength)
        {
            ctx.r3.u64 = 0;
            return;
        }

        if (g_chunkLength > g_bootstrapCapacity)
        {
            const auto address = g_memory.MapVirtual(Guest_New(g_chunkLength));

            if (g_bootstrapAddress != 0)
                Guest_Delete(g_memory.base + g_bootstrapAddress);

            g_bootstrapAddress = address;
            g_bootstrapCapacity = g_chunkLength;
        }

        memcpy(g_memory.base + g_bootstrapAddress, g_chunkSource, g_chunkLength);

        const auto remaining = static_cast<uint32_t>(g_chunkLength - g_chunkOffset);
        *reinterpret_cast<be<uint32_t>*>(base + ctx.r5.u32) = remaining;
        ctx.r3.u64 = g_bootstrapAddress + static_cast<uint32_t>(g_chunkOffset);
        g_chunkOffset = g_chunkLength;
    }

    uint32_t g_chunkReaderAddress = 0;
    bool g_initialized = false;

    // Loads and runs a source string in the state through the guest lua_load.
    // Errors are caught by lua_pcall and logged; on success the chunk's
    // in_resultCount results stay on the stack.
    bool RunChunk(lua_State* in_pState, const char* in_source, const char* in_name, int in_resultCount)
    {
        g_chunkSource = in_source;
        g_chunkLength = strlen(in_source);
        g_chunkOffset = 0;

        // lua_load forwards `data' to the reader, which ignores it, but it must be
        // a guest pointer. Reuse the name: a second GuestString call would
        // overwrite it in the shared buffer.
        const auto pName = GuestString(in_name);
        const auto loadResult = lua50::lua_load(in_pState, lua50::lua_Chunkreader{ g_chunkReaderAddress },
            static_cast<void*>(pName), pName);

        if (loadResult != 0)
        {
            if (lua50::lua_isstring(in_pState, -1))
                LOGF_ERROR("KhronosLua: failed to load chunk {} ({}) : {}", in_name, loadResult, lua50::lua_tostring(in_pState, -1));
            else
                LOGF_ERROR("KhronosLua: failed to load chunk {} ({})", in_name, loadResult);

            lua50::lua_settop(in_pState, 0);
            return false;
        }

        const auto callResult = lua50::lua_pcall(in_pState, 0, in_resultCount, 0);

        if (callResult != 0)
        {
            if (lua50::lua_isstring(in_pState, -1))
                LOGF_ERROR("KhronosLua: chunk {} failed: {}", in_name, lua50::lua_tostring(in_pState, -1));
            else
                LOGF_ERROR("KhronosLua: chunk {} failed ({})", in_name, callResult);

            lua50::lua_settop(in_pState, 0);
            return false;
        }

        return true;
    }

    // Opens the standard Lua libraries the game gives its script states.
    //
    // The mission VM state (sub_8249FB78) opens them itself: luaL_openlibs
    // (sub_825D9660: base, coroutine and _LOADED), luaopen_table (sub_825D7D18)
    // and luaopen_math (sub_825DB498). The LuaSystem state (sub_825ED208) that
    // Khronos' loading-screen scripts run in only calls
    // lua_open/lua_atpanic/lua_settop, so its scripts had no
    // setmetatable/type/unpack at all. Khronos' Core.xex
    // shipped a complete Lua runtime, so its scripts assume these exist.
    //
    // All three are safe to call in every state: luaI_openlib (sub_825D6700)
    // looks the library table up in the globals and reuses it when it is
    // already there, so the mission VM's own calls just re-register the same
    // functions. luaopen_table/luaopen_math leave the library table on the
    // stack and return 1, hence the lua_settop(0) afterwards.
    void OpenStandardLibraries(lua_State* in_pState)
    {
        GuestToHostFunction<void>(sub_825D9660, in_pState); // luaL_openlibs (base, coroutine)
        GuestToHostFunction<void>(sub_825D7D18, in_pState); // luaopen_table
        GuestToHostFunction<void>(sub_825DB498, in_pState); // luaopen_math
        lua50::lua_settop(in_pState, 0);
    }

    // Exercises a host primitive through its guest closure (the guest indirect
    // call -> trampoline chain) and checks __khronos_native is the table the
    // bootstrap expects. The standard libraries have been opened already and
    // the Khronos scripts depend on them, so their absence is a failure.
    bool RunSelfTest(lua_State* in_pState)
    {
        PushString(in_pState, "setmetatable");
        lua50::lua_gettable(in_pState, lua50::LUA_GLOBALSINDEX);

        const bool hasBaseLibrary = lua50::lua_type(in_pState, -1) == lua50::LUA_TFUNCTION;
        lua50::lua_settop(in_pState, 0);

        if (!hasBaseLibrary)
        {
            LOG_ERROR("KhronosLua: self-test: the Lua base library is missing (setmetatable is not a function)");
            return false;
        }

        PushString(in_pState, "__khronos_native");
        lua50::lua_gettable(in_pState, lua50::LUA_GLOBALSINDEX);

        if (lua50::lua_type(in_pState, -1) != lua50::LUA_TTABLE)
        {
            LOG_ERROR("KhronosLua: self-test: __khronos_native is not a table");
            lua50::lua_settop(in_pState, 0);
            return false;
        }

        PushString(in_pState, "read32");
        lua50::lua_gettable(in_pState, -2);

        if (lua50::lua_type(in_pState, -1) != lua50::LUA_TFUNCTION)
        {
            LOG_ERROR("KhronosLua: self-test: __khronos_native.read32 is not a function");
            lua50::lua_settop(in_pState, 0);
            return false;
        }

        constexpr uint32_t kProbeValue = 0x12345678;
        auto* pProbe = static_cast<uint8_t*>(Guest_New(sizeof(uint32_t)));
        const auto probeAddress = g_memory.MapVirtual(pProbe);
        WriteU32(probeAddress, kProbeValue);

        lua50::lua_pushnumber(in_pState, static_cast<double>(probeAddress));

        const auto callResult = lua50::lua_pcall(in_pState, 1, 1, 0);
        bool ok = false;

        if (callResult != 0)
        {
            if (lua50::lua_isstring(in_pState, -1))
                LOGF_ERROR("KhronosLua: self-test: read32 failed: {}", lua50::lua_tostring(in_pState, -1));
            else
                LOGF_ERROR("KhronosLua: self-test: read32 failed ({})", callResult);
        }
        else if (lua50::lua_type(in_pState, -1) == lua50::LUA_TNUMBER
            && static_cast<uint32_t>(lua50::lua_tonumber(in_pState, -1)) == kProbeValue)
        {
            ok = true;
        }
        else
        {
            LOG_ERROR("KhronosLua: self-test: read32 returned the wrong value");
        }

        Guest_Delete(pProbe);
        lua50::lua_settop(in_pState, 0);

        if (!ok)
            return false;

        // The bootstrap's Memory wrapper only goes through the primitives, so
        // it must work even in a state that never opens the Lua base library.
        PushString(in_pState, "Memory");
        lua50::lua_gettable(in_pState, lua50::LUA_GLOBALSINDEX);

        if (lua50::lua_type(in_pState, -1) != lua50::LUA_TFUNCTION)
        {
            LOG_ERROR("KhronosLua: self-test: global Memory is not a function");
            lua50::lua_settop(in_pState, 0);
            return false;
        }

        constexpr uint32_t kMemoryPointer = 4660;
        lua50::lua_pushnumber(in_pState, static_cast<double>(kMemoryPointer));

        const auto memoryResult = lua50::lua_pcall(in_pState, 1, 1, 0);

        if (memoryResult != 0)
        {
            if (lua50::lua_isstring(in_pState, -1))
                LOGF_ERROR("KhronosLua: self-test: Memory failed: {}", lua50::lua_tostring(in_pState, -1));
            else
                LOGF_ERROR("KhronosLua: self-test: Memory failed ({})", memoryResult);

            lua50::lua_settop(in_pState, 0);
            return false;
        }

        PushString(in_pState, "ptr");
        lua50::lua_gettable(in_pState, -2);

        const bool memoryOk = lua50::lua_type(in_pState, -1) == lua50::LUA_TNUMBER
            && static_cast<uint32_t>(lua50::lua_tonumber(in_pState, -1)) == kMemoryPointer;

        if (!memoryOk)
        {
            LOG_ERROR("KhronosLua: self-test: Memory returned the wrong pointer");
            lua50::lua_settop(in_pState, 0);
            return false;
        }

        lua50::lua_settop(in_pState, 0);

        // The game has no string library, so the bootstrap installs one; check
        // the shapes the mod scripts rely on (formats, anchored patterns with
        // captures and the gfind iterator).
        if (!RunChunk(in_pState, kStringSelfTestSource, "=stringtest", 1))
            return false;

        const char* pProblems = nullptr;
        size_t problemCount = 1;

        if (lua50::lua_isstring(in_pState, -1))
        {
            pProblems = lua50::lua_tostring(in_pState, -1);
            problemCount = lua50::lua_strlen(in_pState, -1);
        }

        if (problemCount != 0)
            LOGF_ERROR("KhronosLua: self-test: string library check failed: {}",
                pProblems != nullptr ? pProblems : "(result is not a string)");

        lua50::lua_settop(in_pState, 0);
        return problemCount == 0;
    }

    struct NativeEntry
    {
        const char* name;
        int (*function)(lua_State*);
        uint32_t address;
    };

    // Registered once: the guest addresses are shared by every Lua state the
    // game creates (the trampoline dispatches on the state passed in r3).
    NativeEntry g_nativeEntries[] =
    {
        { "read8", &NativeRead8, 0 },
        { "read16", &NativeRead16, 0 },
        { "read32", &NativeRead32, 0 },
        { "readfloat", &NativeReadFloat, 0 },
        { "write8", &NativeWrite8, 0 },
        { "write16", &NativeWrite16, 0 },
        { "write32", &NativeWrite32, 0 },
        { "writefloat", &NativeWriteFloat, 0 },
        { "setmeta", &NativeSetMeta, 0 },
        { "parse", &NativeParse, 0 },
        { "readstring", &NativeReadString, 0 },
        { "alloc", &NativeAlloc, 0 },
        { "free", &NativeFree, 0 },
        { "log", &NativeLog, 0 },
        { "where", &NativeWhere, 0 },
        { "playerptr", &NativePlayerPointer, 0 },
        { "plugin", &NativePlayerPlugIn, 0 },
        { "playername", &NativePlayerName, 0 },
        { "playerstate", &NativePlayerState, 0 },
        { "setplayerstate", &NativeSetPlayerState, 0 },
        { "swapplayer", &NativeSwapPlayer, 0 },
        { "playerinput", &NativePlayerInput, 0 },
        { "playerrawinput", &NativePlayerRawInput, 0 },
        { "csdproject", &NativeCsdProject, 0 },
        { "csdscene", &NativeCsdScene, 0 },
        { "csdnode", &NativeCsdNode, 0 },
        { "csdsettext", &NativeCsdSetText, 0 },
        { "csdsetpatternindex", &NativeCsdSetPatternIndex, 0 },
        { "csdsetmotion", &NativeCsdSetMotion, 0 },
        { "csdsetmotionindex", &NativeCsdSetMotionIndex, 0 },
        { "callfunc", &NativeCallFunction, 0 },
        { "buffer", &NativeBuffer, 0 },
        { "directoryarc", &NativeDirectoryARC, 0 },
        { "strformat", &NativeStringFormat, 0 },
        { "strfind", &NativeStringFind, 0 },
        { "strsub", &NativeStringSub, 0 },
        { "strlen", &NativeStringLen, 0 },
        { "strrep", &NativeStringRep, 0 },
        { "strbyte", &NativeStringByte, 0 },
        { "strchar", &NativeStringChar, 0 },
        { "strlower", &NativeStringLower, 0 },
        { "strupper", &NativeStringUpper, 0 },
        { "bitand", &NativeBitAnd, 0 },
        { "bitor", &NativeBitOr, 0 },
        { "bitxor", &NativeBitXor, 0 },
        { "bitnot", &NativeBitNot, 0 },
        { "getglobalflag", &NativeGetGlobalFlag, 0 },
        { "setglobalflag", &NativeSetGlobalFlag, 0 },
    };

    // Registers the host function slots. The game creates its first Lua state
    // before InitPatches() runs, so this also happens on demand.
    void EnsureInitialized()
    {
        if (g_initialized)
            return;

        g_initialized = true;
        g_chunkReaderAddress = RegisterHostFunction(HostFunction{ &ChunkReader, nullptr });

        for (auto& rEntry : g_nativeEntries)
            rEntry.address = RegisterLuaFunction(rEntry.function);

        LOGF("KhronosLua: registered {} host functions at 0x{:08X}", g_hostFunctionCount, kHostFunctionBase);
    }

    void InstallState(uint32_t in_stateAddress, uint32_t in_returnAddress)
    {
        if (in_stateAddress == 0)
            return;

        EnsureInitialized();

        auto* pState = reinterpret_cast<lua_State*>(g_memory.base + in_stateAddress);

        OpenStandardLibraries(pState);

        // __khronos_native table.
        lua50::lua_newtable(pState);

        for (const auto& rEntry : g_nativeEntries)
        {
            PushString(pState, rEntry.name);

            const lua50::lua_CFunction closure(rEntry.address);
            lua50::lua_pushcclosure(pState, closure, 0);
            lua50::lua_settable(pState, -3);
        }

        SetGlobal(pState, "__khronos_native", -1);
        lua50::lua_settop(pState, 0);

        // Run the bootstrap chunk.
        if (RunChunk(pState, kBootstrapSource, "=khronos", 0))
        {
            LOGF("KhronosLua: installed the Khronos Lua API into state 0x{:08X} (return 0x{:08X})", in_stateAddress, in_returnAddress);

            if (RunSelfTest(pState))
                LOGF("KhronosLua: self-test passed in state 0x{:08X}", in_stateAddress);
        }

        lua50::lua_settop(pState, 0);

    }
}

void KhronosLua::Init()
{
    EnsureInitialized();
}

PPC_FUNC(sub_825DAAA0)
{
    __imp__sub_825DAAA0(ctx, base);
    InstallState(ctx.r3.u32, static_cast<uint32_t>(ctx.lr));
}

// luaB_print writes to the guest stdout, which the host never sees. Khronos
// reports every error its per-manager pcalls catch through print(). A
// bootstrap-level wrapper does not survive: the mission VM (sub_8249FB78)
// calls luaL_openlibs after lua_open, which puts this function back.
PPC_FUNC(sub_825D7D50)
{
    LogPrintArguments(reinterpret_cast<lua_State*>(base + ctx.r3.u32));
    __imp__sub_825D7D50(ctx, base);
}
