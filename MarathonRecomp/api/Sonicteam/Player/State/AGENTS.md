# api/Sonicteam/Player/State

Mapped player state machines and contexts:

- Generic: `State.h`, `IContext.h`, `IMachine.h`, `Machine2.h`, `ICommonContext.h`, `ICommonContextIF.h`, `CommonContext.h`, `CommonContextIFFlags.h`, `CommonMiscFlagsSlot.h`, `CommonFall.h`, `CommonObject.h`, `CommonAmigo.h`, `ContextSpeedAndJump.h`, `FastContext.h`, `VehicleFlags.h`, `Object2.h`.
- Character contexts: `SonicContext.h`, `SonicObject.h`, `TailsContext.h`, `TailsFlight.h`.

Many gameplay patches replace or hook specific state functions in this area (see `patches/player_patches.cpp`).
