# api/Sonicteam/Player

Mapped player subsystem: interfaces, posture/physics/control types and player-specific objects.

- Core: `Object.h`, `LockOn.h`/`LockOnListener.h`, `Homing.h`, `Gravity.h`, `ImpulseManager.h`, `MovableBody.h`, `PhysicsBodyList.h`, `PostureControl.h`/`PostureEdge.h`/`PostureRodeo.h`, `RootFrame.h`, `Score.h`, `SonicGauge.h`, `Zock.h`, `Path*.h`, listener interfaces.
- Flags/interfaces: `CommonContextIFFlags.h`, `I*` interfaces (collision, export flags, force, gauge, lock-on, notification, path, posture, stepable, variable, ...).
- Subdirectories: `Input/` (input listeners/actions), `Sound/` (character-specific sound modules), `State/` (player state machines/contexts for Sonic/Tails/etc.), `Unit/` (test case), `Weapon/` (`SonicWeapons`).

Player state machine and input classes are frequently subclassed by patches (`SonicCameraEx`, state overrides in `patches/`). Keep layouts exact.
