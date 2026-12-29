# api/Sonicteam/SoX/Input

Mapped engine input manager:

- `Manager.h`, `Manager.inl` — input manager object and inline accessors/function pointers.
- `Listener.h` — input listener interface.

Host input is supplied by `hid/` and XAM input calls (`XamInputGetState`); this layer is the game-side consumer.
