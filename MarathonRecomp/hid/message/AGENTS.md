# hid/message

Typed messages sent through the HID subsystem (and to game message receivers). Each type derives from `Message<T>` (`message.h`), carries a small payload, and is included by `messages.h`, which acts as the umbrella header.

Message types: peripheral attachment/detachment, push/pop gamepads, register/unregister keyboard, set gamepad/keyboard user, set LED / character LED, set vibration, set mouse capture, set prohibited inputs, get peripheral users.

Usage: `HID::GetManager()->BroadcastMessage<MsgSetVibration>(vibration)`; handlers implement `OnBroadcastMessage`/`OnProcessMessage` and switch on `Message::Is<T>()`. Add new messages as separate headers and include them in `messages.h`.
