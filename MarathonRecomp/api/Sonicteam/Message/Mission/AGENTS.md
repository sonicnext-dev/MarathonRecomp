# api/Sonicteam/Message/Mission

- `MsgGetGlobalFlag.h` — query a mission global flag (0x1E004, `{ FlagID, FlagValue }`).
- `MsgSetGlobalFlag.h` — set a mission global flag (0x1E005); the game's field order is `{ FlagValue, FlagID }` at 0x04/0x08.
- `VirtualMachine/MsgGetShortMission.h` — mission VM message.

See `api/Sonicteam/Message/AGENTS.md`.
