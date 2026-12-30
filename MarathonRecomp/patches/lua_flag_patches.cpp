#include <api/Marathon.h>
#include <api/lua50/lua.h>
#include <app.h>
#include <kernel/memory.h>
#include <kernel/function.h>
#include <os/logger.h>
#include <patches/lua_flag_patches.h>

#include <cstring>

// The game registers four mission flag helpers as Lua C functions (luaL_reg table at 0x8203B8A8,
// installed by the mission VM when it sets a state up):
//
//   sub_82515570 GetTemporaryFlag(L, userdata, index)        -> [userdata + 0x1C4 + index * 4]
//   sub_825154E8 SetTemporaryFlag(L, userdata, index, value)
//   sub_825156B0 GetGlobalFlag(L, userdata, flagId)          -> receiver at [userdata + 4] gets
//                                                               MsgGetGlobalFlag (0x1E004)
//   sub_82515600 SetGlobalFlag(L, userdata, flagId, value)   -> MsgSetGlobalFlag (0x1E005)
//
// Their first argument is a *userdata* whose payload is the mission VM pointer;
// lua_touserdata(L, 1) is the base the flag index is added to, and for the global flags
// [payload + 4] is the message receiver.
//
// Khronos' DLL exports the same four names, but its scripts pass the mission pointer itself - a
// plain number from khronos.pointers.GetMissionPointer() (`VirtualMachine*` read out of the
// mission core) - instead of a userdata:
//
//   scripts/stage/khronos/dll_helpers/medal_data.lub:397    GetGlobalFlag(m_ptr, v)
//   scripts/stage/khronos/physics_companion/gem_quest.lub   SetGlobalFlag(ptr, 6011, 1)
//   scripts/stage/khronos/dll_helpers/flag_manager.lub:49   GetTemporaryFlag(mission_ptr, handle)
//
// The mission VM's Lua state has the game's functions registered under those names, so a Khronos
// script running there calls the game's C function with a number: lua_touserdata returns the null
// pointer, and GetGlobalFlag immediately does `lwz r11,4(r31)` with r31 = 0 - SIGSEGV on guest
// address 4 while interacting with the shop in the Town hub (core 625284). Get/SetTemporaryFlag
// do not fault but read/write low guest memory instead of the flags.
//
// The overrides accept both conventions: a userdata argument runs the untouched original, a
// number is taken as the mission VM pointer. States that never get the game's mission API (the
// Khronos-created ones) get GetGlobalFlag/SetGlobalFlag from the native Khronos Lua bootstrap,
// which calls MissionFlagAccess directly - see patches/khronos_lua.cpp.

namespace
{
    constexpr uint32_t kMinGuestPointer = 0x20000;

    bool IsGuestRange(uint64_t in_address, uint64_t in_size)
    {
        return in_address >= kMinGuestPointer && in_address + in_size <= PPC_MEMORY_SIZE;
    }

    bool IsCodeRange(uint64_t in_address, uint64_t in_size)
    {
        return in_address >= PPC_CODE_BASE && in_address + in_size <= PPC_CODE_BASE + PPC_CODE_SIZE;
    }

    bool IsImageRange(uint64_t in_address, uint64_t in_size)
    {
        return in_address >= PPC_IMAGE_BASE && in_address + in_size <= PPC_IMAGE_BASE + PPC_IMAGE_SIZE;
    }

    enum class FlagApiConvention
    {
        Game,   // the game's own userdata argument: let the original code run
        Khronos // mission pointer as a number
    };

    // Truncates toward zero the way the game's C functions do (fctidz), saturating NaN and
    // out-of-range values to 0 instead of undefined behaviour.
    uint32_t ToFlagValue(double in_value)
    {
        if (!(in_value > -9223372036854775808.0 && in_value < 9223372036854775808.0))
            return 0;

        return static_cast<uint32_t>(static_cast<uint64_t>(static_cast<int64_t>(in_value)));
    }

    FlagApiConvention GetFlagApiConvention(lua50::lua_State* in_pState, uint32_t& out_mission)
    {
        out_mission = 0;

        if (lua50::lua_touserdata(in_pState, 1) != nullptr)
            return FlagApiConvention::Game;

        if (lua50::lua_isnumber(in_pState, 1))
            out_mission = ToFlagValue(lua50::lua_tonumber(in_pState, 1));

        return FlagApiConvention::Khronos;
    }

    uint32_t ReadGuest32(uint32_t in_address)
    {
        uint32_t value;
        memcpy(&value, g_memory.base + in_address, sizeof(value));
        return __builtin_bswap32(value);
    }

    void WriteGuest32(uint32_t in_address, uint32_t in_value)
    {
        in_value = __builtin_bswap32(in_value);
        memcpy(g_memory.base + in_address, &in_value, sizeof(in_value));
    }

    Sonicteam::SoX::MessageReceiver* GetMissionReceiver(uint32_t in_mission)
    {
        if (!MissionFlagAccess::IsValidMissionPointer(in_mission))
            return nullptr;

        const uint32_t receiver = ReadGuest32(in_mission + MissionFlagAccess::kMessageReceiverOffset);

        if (!IsGuestRange(receiver, sizeof(Sonicteam::SoX::MessageReceiver)))
            return nullptr;

        // A real receiver has its vtable in the image (.rdata, below the code) and its
        // ProcessMessage slot in the recompiled code. Khronos' scripts run
        // `khronos.pointers.GetMissionPointer()` results through these functions unchecked, and
        // that walk can produce garbage when a link of the chain is null; calling into it would
        // fault, so reject it here instead.
        const uint32_t vtable = ReadGuest32(receiver);

        if (!IsImageRange(vtable, 8) || !IsCodeRange(ReadGuest32(vtable + 4), 4))
        {
            static int s_warned = 0;

            if (s_warned < 4)
            {
                ++s_warned;

                uint32_t core = 0;
                uint32_t vm = 0;

                if (const auto pApp = AppMarathonRecomp::GetInstance())
                {
                    if (const auto pGame = pApp->GetGame())
                    {
                        if (pGame->m_pMissionCore)
                        {
                            core = static_cast<uint32_t>(pGame->m_pMissionCore.ptr);

                            if (pGame->m_pMissionCore->m_pVirtualMachine)
                                vm = static_cast<uint32_t>(pGame->m_pMissionCore->m_pVirtualMachine.ptr);
                        }
                    }
                }

                LOGF("MissionFlagAccess: mission 0x{:08X} has an invalid message receiver 0x{:08X} "
                        "(vtable 0x{:08X}); ignoring the flag access [game core 0x{:08X}, vm 0x{:08X}, "
                        "words {:08X} {:08X} {:08X} {:08X}]",
                    in_mission, receiver, vtable, core, vm, ReadGuest32(in_mission),
                    ReadGuest32(in_mission + 4), ReadGuest32(in_mission + 8), ReadGuest32(in_mission + 12));
            }

            return nullptr;
        }

        return reinterpret_cast<Sonicteam::SoX::MessageReceiver*>(g_memory.base + receiver);
    }
}

bool MissionFlagAccess::IsValidMissionPointer(uint32_t in_mission)
{
    return IsGuestRange(in_mission, kTemporaryFlagsOffset + kTemporaryFlagCount * 4);
}

uint32_t MissionFlagAccess::GetTemporaryFlag(uint32_t in_mission, uint32_t in_index)
{
    if (!IsValidMissionPointer(in_mission) || in_index >= kTemporaryFlagCount)
        return 0;

    return ReadGuest32(in_mission + kTemporaryFlagsOffset + in_index * 4);
}

void MissionFlagAccess::SetTemporaryFlag(uint32_t in_mission, uint32_t in_index, uint32_t in_value)
{
    if (!IsValidMissionPointer(in_mission) || in_index >= kTemporaryFlagCount)
        return;

    WriteGuest32(in_mission + kTemporaryFlagsOffset + in_index * 4, in_value);
}

bool MissionFlagAccess::GetGlobalFlag(uint32_t in_mission, uint32_t in_flagId, uint32_t& out_value)
{
    out_value = 0;

    auto* pReceiver = GetMissionReceiver(in_mission);

    if (pReceiver == nullptr)
        return false;

    auto msg = guest_stack_var<Sonicteam::Message::Mission::MsgGetGlobalFlag>(in_flagId);

    if (!pReceiver->ProcessMessage(msg.get()))
        return false;

    out_value = msg->FlagValue;
    return true;
}

bool MissionFlagAccess::SetGlobalFlag(uint32_t in_mission, uint32_t in_flagId, uint32_t in_value)
{
    auto* pReceiver = GetMissionReceiver(in_mission);

    if (pReceiver == nullptr)
        return false;

    auto msg = guest_stack_var<Sonicteam::Message::Mission::MsgSetGlobalFlag>(in_flagId, in_value);
    return pReceiver->ProcessMessage(msg.get());
}

// GetTemporaryFlag(L, mission, index)
PPC_FUNC_IMPL(__imp__sub_82515570);
PPC_FUNC(sub_82515570)
{
    auto* pState = reinterpret_cast<lua50::lua_State*>(base + ctx.r3.u32);
    uint32_t mission = 0;

    if (GetFlagApiConvention(pState, mission) == FlagApiConvention::Game)
    {
        __imp__sub_82515570(ctx, base);
        return;
    }

    const auto index = ToFlagValue(lua50::lua_tonumber(pState, 2));
    const auto value = MissionFlagAccess::GetTemporaryFlag(mission, index);

    lua50::lua_pushnumber(pState, static_cast<double>(value));
    ctx.r3.u64 = 1;
}

// SetTemporaryFlag(L, mission, index, value)
PPC_FUNC_IMPL(__imp__sub_825154E8);
PPC_FUNC(sub_825154E8)
{
    auto* pState = reinterpret_cast<lua50::lua_State*>(base + ctx.r3.u32);
    uint32_t mission = 0;

    if (GetFlagApiConvention(pState, mission) == FlagApiConvention::Game)
    {
        __imp__sub_825154E8(ctx, base);
        return;
    }

    const auto index = ToFlagValue(lua50::lua_tonumber(pState, 2));
    const auto value = ToFlagValue(lua50::lua_tonumber(pState, 3));

    MissionFlagAccess::SetTemporaryFlag(mission, index, value);
    ctx.r3.u64 = 0;
}

// GetGlobalFlag(L, mission, flagId)
PPC_FUNC_IMPL(__imp__sub_825156B0);
PPC_FUNC(sub_825156B0)
{
    auto* pState = reinterpret_cast<lua50::lua_State*>(base + ctx.r3.u32);
    uint32_t mission = 0;

    if (GetFlagApiConvention(pState, mission) == FlagApiConvention::Game)
    {
        __imp__sub_825156B0(ctx, base);
        return;
    }

    const auto flagId = ToFlagValue(lua50::lua_tonumber(pState, 2));
    uint32_t value = 0;

    MissionFlagAccess::GetGlobalFlag(mission, flagId, value);

    lua50::lua_pushnumber(pState, static_cast<double>(value));
    ctx.r3.u64 = 1;
}

// SetGlobalFlag(L, mission, flagId, value)
PPC_FUNC_IMPL(__imp__sub_82515600);
PPC_FUNC(sub_82515600)
{
    auto* pState = reinterpret_cast<lua50::lua_State*>(base + ctx.r3.u32);
    uint32_t mission = 0;

    if (GetFlagApiConvention(pState, mission) == FlagApiConvention::Game)
    {
        __imp__sub_82515600(ctx, base);
        return;
    }

    const auto flagId = ToFlagValue(lua50::lua_tonumber(pState, 2));
    const auto value = ToFlagValue(lua50::lua_tonumber(pState, 3));

    MissionFlagAccess::SetGlobalFlag(mission, flagId, value);
    ctx.r3.u64 = 0;
}
