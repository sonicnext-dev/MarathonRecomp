# api/Sonicteam/SoX/Engine

Mapped engine core task/document framework:

- `Task.h` — base task (`Component` + `MessageReceiver`): flags, parent/child/sibling links, `Update`, root-layer helpers, `GetName`.
- `Doc.h`, `DocMode.h` — document root and mode; hosts the root task tree.
- `GTask.h` — global task manager.
- `Application.h` — application base (implemented by `ApplicationXenon` / `AppMarathon`).
- `RenderProcess.h`, `RenderProcessListener.h`, `RenderScheduler.h` — render loop scheduling.
- `View.h` — view/camera binding.

This is the backbone of the game loop: `AppMarathonRecomp` overrides `Application` flows and walks `Doc::m_pRootTask` in `app.cpp`.
