# hid/driver/sdl/peripheral

SDL3 device implementations used by `PeripheralManagerSDL`:

- `peripheral_manager_sdl.{h,cpp}` — driver manager (init, SDL event handling, attach/detach of devices).
- `gamepad_sdl.h` — gamepad peripheral (state, vibration, LED/user assignment).
- `keyboard_sdl.h` — keyboard peripheral (key → guest button mapping using `Config` bindings).
- `mouse_sdl.h` — mouse peripheral (buttons/wheel mapped to guest inputs, capture state).

Each device object implements the interfaces from `hid/peripheral/` and is registered with the `PeripheralManager`.
