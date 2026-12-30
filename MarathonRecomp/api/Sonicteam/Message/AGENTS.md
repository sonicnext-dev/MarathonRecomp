# api/Sonicteam/Message

Typed game messages in `Sonicteam::Message` style, grouped by receiving subsystem. Each header declares a message class used with the game's `MessageReceiver` mechanism (see `api/Sonicteam/SoX/Message.h`, `MessageReceiver.h` and host `message.h`).

Groups:

- `Camera/Cameraman/` — `MsgPushCameraMode`, `MsgSetDemoCameraMode`.
- `DevTitleMode/` — `MsgMoveCursor`, `MsgSelectCursor`.
- `Game/` — `MsgRegisterPlayer`, `MsgTextCardAction`.
- `HUDButtonWindow/`, `HUDGoldMedal/`, `HUDLoading/`, `HUDMessageWindow/`, `HUDPause/` — `MsgChangeState` variants.
- `HUDMainMenu/` — `MsgChangeState`, `MsgSetCursor`, `MsgTransition`.
- `Mission/` — `MsgGetGlobalFlag`, `MsgSetGlobalFlag`, `VirtualMachine/MsgGetShortMission`.
- `ObjJump123/` — `MsgGetNextPoint`.
- `PauseAdapter/` — `MsgGetText`.
- `Player/` — `MsgAmigoChange`, `MsgSuckPlayer`.

Conventions: same as `api/AGENTS.md`; message classes derive from the engine message base and store payload fields as big-endian values or guest pointers when crossing the guest boundary.
