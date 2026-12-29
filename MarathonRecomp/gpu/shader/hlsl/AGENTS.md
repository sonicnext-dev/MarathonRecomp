# gpu/shader/hlsl

HLSL sources for the host renderer's replacement shaders (used by D3D12 and as the basis of Vulkan shaders after translation). Files are named `<purpose>_<stage>.hlsl`; shared code lives in `*.hlsli`.

Groups: copy (`copy_color_ps`, `copy_depth_ps`, `copy_vs`, `copy_common`), MSAA resolve (`resolve_msaa_color*`, `resolve_msaa_depth*` with `.hlsli`), post-processing (`downsample_ps`, `gamma_correction_ps`, `movie_ps`, `conditional_survey_ps`, `enhanced_burnout_blur_*`), and ImGui (`imgui_vs`, `imgui_ps`, `imgui_common.hlsli`).

`imgui_common.hlsli` must stay in sync with `gpu/imgui/imgui_common.h` (shader modifier constants and callback IDs). The entry-point signatures must match what `gpu/video.cpp` binds.
