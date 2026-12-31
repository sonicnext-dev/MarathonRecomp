# hid/event

Patch events that interact with HID state.

- `loading_led_event.h` — `HID::LoadingLEDEvent : ContextHookEvent<Sonicteam::LoadingTask>`: when a loading task starts, inspects the loading screen's stage-title/CSD data to pick the player character (Sonic/Shadow/Silver or partner variants) and broadcasts `MsgSetCharacterLED`, setting the controller LED to that character's colour/profile. It reads `CNode::m_pMotionPattern`, whose asserted offset (0x50) is in doubt; see `api/Chao/CSD/Manager/AGENTS.md`.

Events in this directory are registered by patch code (see `patches/loading_patches.*`) and use `hid/message/` types for output.
