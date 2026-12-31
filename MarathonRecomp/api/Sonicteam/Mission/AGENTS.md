# api/Sonicteam/Mission

Mapped mission system classes:

- `Core.h` — mission core state/flags.
- `VirtualMachine.h` — mission script virtual machine.

Mission message types are in `api/Sonicteam/Message/Mission/`.

The mission VM's Lua state (`sub_8249FB78`) is the only one with the mission functions. They are a 21-entry `{name, fn}` array at 0x8203B8A8 registered by `sub_825ED168` with an explicit count (call at 0x825188EC), so there is no null terminator: the next words are an emotion table (`normal`, `joy`, ...). Entries: `printf`, `SetTemporaryFlag` 0x825154E8, `GetTemporaryFlag` 0x82515570, `SetGlobalFlag` 0x82515600, `GetGlobalFlag` 0x825156B0, `MissionClear`, `Result`, `PlayMovie`, `PlayEvent`, `ChangeArea`, `LoadInformation`, `CallMission`, `SetNextMission`, `OpenWindow`, `OpenHint`, `SetAnimationTalkWith`, `OpenShop`, `OpenSelect`, `StartCountdown`, `OpenMedal`, `MissionText`. The four flag functions take the VM userdata and are overridden in `patches/lua_flag_patches.cpp`.

The same state also opens `quat` (`luaL_reg` 0x8202AF78: `rotaxis`, `xrot`, `yrot`, `zrot`) and `Game` (0x8202AFA0, 11 entries: `Sleep` ... `StateChangeCallback`) via `luaI_openlib` at 0x8249FC14 / 0x8249FC3C.
