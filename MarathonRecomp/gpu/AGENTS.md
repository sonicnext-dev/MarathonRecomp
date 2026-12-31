# gpu

Host GPU backend: translates the guest Xenos/D3D9-style render calls used by the recompiled game into `plume` (Vulkan on Windows/Linux, Metal on macOS, optional D3D12 on Windows).

## Core files

- `video.cpp` (largest file) — device creation (`Video::CreateHostDevice`, backend selection/retry), per-frame lifecycle (`BeginCpuFrame`/`EndCpuFrame`, `WaitOnSwapChain`, `Present`), window/swapchain sizing, render-target presentation, ImGui render callback dispatch, and `PPC_FUNC` hooks for key guest device functions (`sub_8260AAB0`, etc.).
- `video.h` — `Video` facade, `GuestDevice`, `GuestResource`/`GuestTexture`/`GuestBuffer`/`GuestSurface`/`GuestShader`/`GuestVertexDeclaration` layouts, texture descriptor allocator, backend enum.
- `guest_device.cpp` — guest device state (`D3DXB` render states, sampler states, viewport), render-target/depth-stencil binding, intermediary upload allocator.
- `guest_convert.cpp` — mapping guest (`D3DXB*`) enums/formats/blend/cull/compare modes to `plume` types.
- `guest_shader.cpp` — shader cache (embedded blobs from `MarathonRecompLib`), shader lookup by hash, replaced/built-in shaders, linking with specialization constants.
- `pipeline.cpp` — `PipelineState` hashing/sanitising and graphics pipeline creation; `pipeline_precompile.cpp` asynchronously precompiles known pipelines at startup.
- `resources.cpp` — guest resource lifetimes (buffers/textures/surfaces), upload/download paths.
- `render_resolution.cpp` — computes the internal render resolution and per-named-buffer sizes (`RenderResolution::GetInternalSize` / `FindBufferSize`) for scaled rendering.
- `vertex_declaration.cpp` — converts guest vertex element arrays into `plume` input layouts and caches them by hash.
- `texture_loader.cpp` — loads DDS/TGA/PNG-like textures (via `ddspp`, `stb_image`) into `RenderTexture`, handles mip/format conversion.
- `surface_variant.cpp` — host render-target storage for guest surfaces, identified by EDRAM base/placement (`AcquireSurfaceVariant`/`ReleaseSurfaceVariant`), with cached framebuffers and deferred clears.
- `render_command.h`, `video_internal.h` — shared internal declarations/constants.

## Subdirectories

- `cache/` — generated pipeline state and vertex element caches (`pipeline_state_cache.h`, `vertex_declaration_cache.h`, `vertex_element_cache.h`); data, not logic.
- `imgui/` — ImGui integration: shader/font atlas snapshotting, custom ImGui callbacks and font building, common shader defines (`imgui_common.h`, `imgui_snapshot.*`, `imgui_font_builder.*`).
- `shader/hlsl/` — HLSL source for replacement shaders (copies, MSAA resolve, downsampling, gamma correction, movie quad, ImGui, burnout blur, conditional survey). `shader/msl/` mirrors these in Metal Shading Language for macOS.

## Notes

- Compile-time switches in `video.h`: `ASYNC_PSO_DEBUG`, `PSO_CACHING`, `PSO_CACHING_CLEANUP`.
- Guest shaders arrive as D3DXB bytecode and are recompiled into the cache by XenosRecomp at build time; `GetOrCreateShader`/`GetOrLinkShader` select the right variant.
- `Shader not found by hash: <h>` is followed by `__builtin_trap()` (`guest_shader.cpp:288`). The key is `XXH3_64bits` over the whole container, `virtualSize + physicalSize` bytes (`guest_shader.cpp:324`). XenosRecomp only picks up containers with `(flags & 0xFFFFFF00) == 0x102A1100`, `field1C == 0` and `field20 == 0` (`tools/XenosRecomp/XenosRecomp/main.cpp:134`). To find which file a hash should come from, hash the containers in the shipped `.fxo` files the same way; each entry in generated `shader/shader_cache.cpp` names its source file. A miss usually means the shader archives used at build time differ from the ones loaded at run time (see `MarathonRecompLib/private/AGENTS.md`).
- GPU resources reference guest memory (`GuestTexture::mappedMemory`), so memory synchronisation with `kernel/memory.cpp` matters.
- Backend-specific behaviour is guarded by `MARATHON_RECOMP_D3D12` / `MARATHON_RECOMP_METAL`.
