# api/Sonicteam/Player/Input

Mapped player input listeners/actions:

- `IListener.h`, `Listener.h`, `ListenerNormal.h`, `ListenerVehicle.h` — player input listener variants (on-foot vs. vehicle).
- `AccumulativeAction.h`, `TimedAction.h` — input action buffering/timing (e.g. jump/homing buffers patched in `patches/player_patches.cpp`).

Input state comes from `hid/` via XAM input.

Vtables (RTTI): `ListenerNormal` 0x8200BD5C, `ListenerVehicle` 0x8200BDD4. Both share the `IListener` getters: slot +0x0C returns `&m_LeftStickNormal` (+0x50, `0x822210F8`), +0x10 `m_LeftStickLength` (+0x4C, `0x82221100`), +0x14 `m_State` (+0x48, `0x82221108`).
