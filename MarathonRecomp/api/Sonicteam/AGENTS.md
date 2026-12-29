# api/Sonicteam

Mapped game classes in the `Sonicteam` namespace — the largest API namespace. Top-level headers cover the game framework; subdirectories cover subsystems.

Top-level highlights (all in `Sonicteam::`):
- Application/doc/game flow: `AppMarathon`, `DocMarathon`, `DocMarathonImp`, `DocMarathonState`, `DocState`, `Game`, `GameImp`, `GameMode`, `GameRootTask`, `Globals`, `MainMode`, `StageSelectMode`.
- Tasks: `Task` lives in `SoX/Engine/`; game tasks include `MainMenuTask`, `TitleTask`, `LoadingTask`, `PauseTask`, `ResultTask`, `SaveDataTask`, `HUD*Task`, `MessageWindowTask`, `StageTitleTask`, `SelectWindowTask`, `ButtonWindowTask`, `AlertWindowTask`.
- Players/objects/actors: `Actor`, `ActorManager`, `NamedActor`, `Player/*`, `Enemy/*`, `Prop/*`, `ObjectVehicle*`, `CTownsKeeper`, `TownsmanManager`.
- Rendering/graphics: `MyGraphicsDevice`, `MyRenderProcess`, `RenderProcessListener`, `WorldRenderProcess`, `Postprocess*`, `Reflection*`, `ShadowMapConfig`, `MyTexture`, `MyShader`, `Csd*`, `Text*`, `Movie*`.
- Systems: `AudioEngineXenon`, `LuaSystem`, `LuaNode`, `SaveData`, `StageMap`, `Package*`, `HintWindowTask`, `HUDCALLBACK`.

Subdirectories:

| Dir | Contents |
| --- | --- |
| `SoX/` | Core engine library: engine tasks/docs, AI, audio, graphics device/meshes/shaders, input, math, physics (Havok), scenery/camera. |
| `Camera/` | `Cameraman`, camera modes, `SonicCamera`, `DemoGMCamera`, `SnipeCamera`. |
| `Player/` | Player interface/flag/state types plus `Input/`, `Sound/`, `State/`, `Unit/`, `Weapon/`. |
| `Prop/` | Scene prop/actor system: `ActorCreators`, `ClassRegistry`, `Instance`, `Manager`, `Scene`, `SceneData*`, `Shape`. |
| `RenderAction/` | Render-command action objects (bloom, clear, copy, lock states, set render states, viewport/FBO, etc.). |
| `Message/` | Typed game message classes grouped by target subsystem (`HUD*`, `Player`, `Camera`, `Mission`, `PauseAdapter`, ...). |
| `Mission/` | Mission core and virtual machine (`Core`, `VirtualMachine`). |
| `Enemy/` | Enemy shot/figure effect classes. |
| `Combo/` | `AttackManager`, `ScoreManager`. |
| `SplinePath/` | Spline path scenes/instances/binary data. |
| `PathAnimation/` | Path animation controller/entity/animation. |
| `StdImageFilters/` | `BurnoutBlurFilter`, `SingleTechniqueFilter`. |
| `Spanverse/` | `_acmSubtitle` subtitle structure. |
| `KynapseSkel/` | Kynapse AI mesh entity attribute bridge. |
| `GameRule/` | `Context`. |
| `System/` | `Singleton`, `CreateStatic`, and peripheral manager implementations (`Peripheral/ManagerImpXenon`). |

Follow `api/AGENTS.md`: map only what is researched, prefix members `m_`, use `be<T>`/`xpointer<T>`, add offset/size static asserts, keep class layout assertions in sync with runtime hooks (patches cast and subclass these types).
