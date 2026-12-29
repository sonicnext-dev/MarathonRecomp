# api/Sonicteam/Player/Input

Mapped player input listeners/actions:

- `IListener.h`, `Listener.h`, `ListenerNormal.h`, `ListenerVehicle.h` — player input listener variants (on-foot vs. vehicle).
- `AccumulativeAction.h`, `TimedAction.h` — input action buffering/timing (e.g. jump/homing buffers patched in `patches/player_patches.cpp`).

Input state comes from `hid/` via XAM input.
