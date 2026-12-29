# gpu/shader

Handwritten replacement shaders used by the host renderer. Two parallel source trees:

- `hlsl/` — HLSL used for D3D12 and, after cross-compilation/SPIR-V generation, Vulkan.
- `msl/` — Metal Shading Language equivalents for macOS.

Shader families (one file per stage in each directory):

- `copy_color_ps`, `copy_depth_ps`, `copy_vs`, `copy_common` — texture/surface copies (with format conversion).
- `resolve_msaa_color_{2x,4x,8x}`, `resolve_msaa_depth_{2x,4x,8x}` + `resolve_msaa_*.hlsli/.metali` — MSAA resolves.
- `downsample_ps`, `gamma_correction_ps`, `movie_ps`, `conditional_survey_ps` — post-processing/screen passes.
- `enhanced_burnout_blur_vs/ps` — enhanced radial-blur alternative.
- `imgui_vs`, `imgui_ps`, `imgui_common` — custom ImGui pipeline (gradients, bevels, marquee).

Include files use `.hlsli` / `.metali`. Keep HLSL and MSL variants in sync; they are loaded/compiled by the tools during build (see `MarathonRecompLib` and `gpu/video.cpp` embedded shader handling).
