# gpu/imgui

Rendering-side integration of Dear ImGui into the plume backend; menu logic itself lives in `ui/`.

- `imgui_common.{h,cpp}` — shared defines between C++ and the ImGui HLSL/MSL shaders (`IMGUI_SHADER_MODIFIER_*`), `ImGuiCallback`/`ImGuiCallbackData` union (gradient, shader modifier, origin, scale, marquee fade, outline, procedural origin, additive), and helpers to enqueue custom draw callbacks.
- `imgui_snapshot.{h,cpp}` — snapshots/wraps ImFontAtlas snapshots (captured during startup or installer) so ImGui textures/fonts are available across renderer reinitialisation.
- `imgui_font_builder.{h,cpp}` — builds the custom font atlas (texture + glyph ranges) used by the menus.

Custom callbacks are consumed in `gpu/video.cpp` when rendering the ImGui draw lists; shader sources are in `gpu/shader/{hlsl,msl}/imgui_*`.
