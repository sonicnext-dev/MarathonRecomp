# hid/peripheral

Core peripheral model and manager, independent of the SDL backend.

- Interfaces: `i_peripheral.h`, `i_peripheral_manager.h`, `i_peripheral_observer.h`; concrete `peripheral.{h,cpp}`, `peripheral_manager.{h,cpp}`, `peripheral_observer.{h,cpp}`.
- Device state: `gamepad.h`, `keyboard.h`, `mouse.h` (header-only bases); shared `peripheral_type.h`, `peripheral_vendor.h`, `mouse_capture_state.h`.
- Users: `peripheral_user.{h,cpp}` — per-user input state and vibration, obtained via `PeripheralManager::GetUser(userId)` and used by `HID::GetState`/`SetState`/`GetCapabilities`.

`PeripheralManager` tracks attached peripherals, finds the "mutator" (last active input device), dispatches broadcast/process messages, walks peripherals, and notifies observers. The concrete manager is created by the driver layer (`PeripheralManagerSDL`).
