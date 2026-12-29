# hid

Input subsystem: emulates the Xbox 360 HID/peripheral stack and maps host SDL3 input onto guest controllers.

- `hid.{h,cpp}` — `HID::GetState`, `SetState`, `GetCapabilities`, `IsInputAllowed`; bridges guest XAM input calls to the peripheral manager/users.
- `peripheral/` — core model: `IPeripheral`, `IPeripheralManager`, `IPeripheralObserver`, `PeripheralManager`, `PeripheralUser`, peripheral types/vendors, gamepad/keyboard/mouse interfaces, mouse-capture state. Peripherals receive typed messages (`IMessage`).
- `message/` — message types sent to peripherals: attachment/detachment, gamepad push/pop, keyboard register/unregister, LED/character LED, vibration, user assignment, mouse capture, prohibited inputs, peripheral-user queries.
- `event/` — `LoadingLEDEvent` for loading indicator LED behaviour.
- `driver/sdl/` — SDL3 backend: `peripheral_manager_sdl.*` creates gamepads/keyboards/mice, `peripheral/gamepad_sdl.h`, `keyboard_sdl.h`, `mouse_sdl.h` implement device state and vibration, `message/msg_sdl_event.h` carries raw SDL events.

Notes:

- Input is polled/forwarded during `AppMarathonRecomp::Update()` (`SDL_PumpEvents`), and `App_Run_PostUpdate` controls mouse capture based on game state and pause.
- Keyboard/mouse bindings come from `user/config.cpp`; gamepad is primary.
- New peripheral messages should derive from `IMessage` and use `BroadcastMessage<T>`; handlers live in `OnBroadcastMessage`/`OnProcessMessage`.
