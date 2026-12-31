# api/Sonicteam/Player

Mapped player subsystem: interfaces, posture/physics/control types and player-specific objects.

- Core: `Object.h`, `LockOn.h`/`LockOnListener.h`, `Homing.h`, `Gravity.h`, `ImpulseManager.h`, `MovableBody.h`, `PhysicsBodyList.h`, `PostureControl.h`/`PostureEdge.h`/`PostureRodeo.h`, `RootFrame.h`, `Score.h`, `SonicGauge.h`, `Zock.h`, `Path*.h`, listener interfaces.
- Flags/interfaces: `CommonContextIFFlags.h`, `I*` interfaces (collision, export flags, force, gauge, lock-on, notification, path, posture, stepable, variable, ...).
- Subdirectories: `Input/` (input listeners/actions), `Sound/` (character-specific sound modules), `State/` (player state machines/contexts for Sonic/Tails/etc.), `Unit/` (test case), `Weapon/` (`SonicWeapons`).

Player state machine and input classes are frequently subclassed by patches (`SonicCameraEx`, state overrides in `patches/`). Keep layouts exact.

`Player::Object`: vtable 0x82003564 (slot 2 `sub_82195500` is the per-package restart, which `debug_patches.cpp` calls `Update`), `MessageReceiver` base at +0x20 vtable 0x82003558. Ctor `sub_82194D88`; character package swap `0x82195D20(player, name)`. Flag word +0x214 is not mapped in `Object.h`: `sub_821966E0` passes it with `this+0xE4` to `sub_821B7400` (plug-in broadcast); writers OR in 0x10 (0x8219887C), 0x4 (0x82198AB4), 0x200 (0x821982A8); the restart zeroes it at 0x82195824, the ctor never does (fix and story: `patches/AGENTS.md`, `player_patches.cpp`).

`AmigoChange` (Super package plug-in, no header): ctor `sub_8223A4F8` (called at 0x8219EDD4), vtable 0x8200D118, flag-handler base at +0x28 (vtable 0x8200D0C8, handler slot +0x14 `sub_8223A3B0`). A rising flag bit 0x8 pushes FixCamera (`sub_8223A120`, 0x14005), a falling one pops it (`sub_8223A2F8`, 0x14006); the dtor `sub_8223A5D0` does not pop.
