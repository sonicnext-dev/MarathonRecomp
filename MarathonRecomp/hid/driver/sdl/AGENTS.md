# hid/driver/sdl

SDL3 input driver glue.

- `peripheral/peripheral_manager_sdl.{h,cpp}` — manages SDL3 gamepads, keyboard and mouse; handles hotplug (attach/detach), gamepad user assignment, vibration and mouse capture; processes `MsgSDLEvent`.
- `peripheral/gamepad_sdl.h` — SDL gamepad state + rumble/vibration.
- `peripheral/keyboard_sdl.h` — SDL keyboard state, maps keys to guest buttons per config bindings.
- `peripheral/mouse_sdl.h` — mouse state relative/absolute handling and capture.
- `message/msg_sdl_event.h` — `HID::MsgSDLEvent` wrapping `const SDL_Event*`.

SDL events are pumped in `AppMarathonRecomp::Update()` and forwarded to the HID manager. Add new device behaviour here and translate it into `hid/message/` messages rather than touching guest-facing code.
