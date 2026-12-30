#pragma once

#include <cstdint>

// Mission flag access shared by the Lua flag API overrides (`lua_flag_patches.cpp`) and the
// native Khronos Lua API (`khronos_lua.cpp`), which needs GetGlobalFlag/SetGlobalFlag in the Lua
// states the game never registers its mission API into.
//
// `in_mission` is the mission VM pointer (`Sonicteam::Mission::VirtualMachine*`):
//   * temporary flags are inline: `VirtualMachine::m_TemporaryFlags` at +0x1C4, 32 words;
//   * global flags are message based: [vm + 4] is a `SoX::MessageReceiver` that forwards
//     MsgGetGlobalFlag (0x1E004) and MsgSetGlobalFlag (0x1E005) to the mission core.
namespace MissionFlagAccess
{
    constexpr uint32_t kTemporaryFlagsOffset = 0x1C4;
    constexpr uint32_t kTemporaryFlagCount = 32;
    constexpr uint32_t kMessageReceiverOffset = 0x04;

    bool IsValidMissionPointer(uint32_t in_mission);

    uint32_t GetTemporaryFlag(uint32_t in_mission, uint32_t in_index);
    void SetTemporaryFlag(uint32_t in_mission, uint32_t in_index, uint32_t in_value);

    // Returns false when the mission pointer is unusable, the receiver rejects the message, or
    // there is no receiver; `out_value` is then left at 0, as the game's own Lua function does.
    bool GetGlobalFlag(uint32_t in_mission, uint32_t in_flagId, uint32_t& out_value);
    bool SetGlobalFlag(uint32_t in_mission, uint32_t in_flagId, uint32_t in_value);
}
