# hid/driver

Host input backend implementations for the HID subsystem. Currently only `sdl/` exists, built on SDL3.

- `sdl/peripheral/peripheral_manager_sdl.{h,cpp}` — `PeripheralManagerSDL` (derives from `PeripheralManager`): initialises SDL gamepad/keyboard/mouse handling and processes `MsgSDLEvent` messages to create/update/remove peripheral objects.
- `sdl/peripheral/gamepad_sdl.h`, `keyboard_sdl.h`, `mouse_sdl.h` — per-device state implementations.
- `sdl/message/msg_sdl_event.h` — message carrying a raw `SDL_Event*` through the HID message bus.

New backends should subclass `PeripheralManager` and register the same message types.
