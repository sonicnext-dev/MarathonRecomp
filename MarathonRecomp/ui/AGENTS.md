# ui

Host window management and the custom ImGui UI.

- `game_window.{h,cpp}` — SDL window creation/configuration, icon, title, display modes, resize/move/fullscreen handling, platform window tweaks, render window integration.
- `common_menu.{h,cpp}` — base for custom menus: cursor navigation with gamepad/keyboard, title/description layout, scrolling description, open/close animation.
- `options_menu.{h,cpp}` — settings menu (System/Input/Audio/Video/Debug categories) driven by `Config` definitions; applies/resets options and restarts where required.
- `achievement_menu.{h,cpp}` — achievements and gold-medal screens opened from the main menu.
- `achievement_overlay.{h,cpp}` — toast overlay for unlocked achievements.
- `installer_wizard.{h,cpp}` — first-run installer UI: file/folder selection, progress, cancellation; calls `Installer`.
- `message_window.{h,cpp}`, `button_window.{h,cpp}` — in-game dialogs/button prompts.
- `black_bar.{h,cpp}`, `fader.{h,cpp}` — letterbox/pillarbox bars in menus and screen fade transitions.
- `imgui_utils.{h,cpp}` — ImGui helpers (UV coords, layout, text/button utilities).

Notes:

- Menu state is mostly static; rendering is enqueued through `Video::EnqueueImGuiDraw` and drawn inside the GPU frame (`gpu/video.cpp`).
- UI strings go through `Localise()` / config locales; add keys to `locale/`.
- Input handling uses the shared SDL event listener (`sdl_listener.h`) or gamepad state from `hid/`.
