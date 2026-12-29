# hid/driver/sdl/message

- `msg_sdl_event.h` — `HID::MsgSDLEvent : Message<MsgSDLEvent>`, carrying `const SDL_Event* pEvent`.

This is the only message type between the SDL driver and the peripheral manager; it wraps raw SDL events that `PeripheralManagerSDL` dispatches to device-specific handling. Do not store the pointer beyond message processing — SDL reuses event storage.
