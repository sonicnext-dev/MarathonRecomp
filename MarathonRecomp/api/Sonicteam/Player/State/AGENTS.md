# api/Sonicteam/Player/State

Mapped player state machines and contexts:

- Generic: `State.h`, `IContext.h`, `IMachine.h`, `Machine2.h`, `ICommonContext.h`, `ICommonContextIF.h`, `CommonContext.h`, `CommonContextIFFlags.h`, `CommonMiscFlagsSlot.h`, `CommonFall.h`, `CommonObject.h`, `CommonAmigo.h`, `ContextSpeedAndJump.h`, `FastContext.h`, `VehicleFlags.h`, `Object2.h`.
- Character contexts: `SonicContext.h`, `SonicObject.h`, `TailsContext.h`, `TailsFlight.h`.

Many gameplay patches replace or hook specific state functions in this area (see `patches/player_patches.cpp`).

`Machine2`: the `IMachine` base sits at +0x20 (vtable 0x8200BAD8), and `Player::Object` +0xE4 holds that base pointer, not the `Machine2` start. `GetStateMachine<Machine2>()` adjusts through `static_cast`; raw guest code must subtract 0x20. `m_StateID` +0x50 is the running state, +0x54 the pending one. `IMachine` slot +0x0C (`0x8221DF20`) queues a state into +0x54 only if a state object is registered for it; slot +0x20 (`0x8221DC80`) returns +0x50. Writing +0x50 directly relabels the running state without a transition (see `NativeSetPlayerState` in `patches/khronos_lua.cpp`).

Context vtables (RTTI): `SonicContext` 0x8200B55C, `SuperContext` 0x8200B71C, `PrincessContext` 0x8200ABB8, `SnowBoardContext` 0x8200ADD8, `FastContext` 0x8200A728.
