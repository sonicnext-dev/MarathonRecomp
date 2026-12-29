# gpu/cache

Generated cache data for the renderer, not handwritten logic.

- `pipeline_state_cache.h` — a table of prehashed `PipelineState` initialisers (shader hashes, blend/cull/depth/stencil state, vertex strides, formats, spec constants) used for pipeline precompilation/caching. Hashes match entries produced by the `PSO_CACHING` debug path in `gpu/pipeline.cpp`.
- `vertex_declaration_cache.h` — declared vertex-element arrays (`g_vertexElements_<hash>`), generated from captured guest vertex declarations.
- `vertex_element_cache.h` — corresponding raw `D3DXBVERTEXELEMENT` byte arrays for each hash.

These tables are data generated from runs of the game; do not hand-edit. Changes to `PipelineState` or vertex-element layout require regenerating them (or disabling the caches / enabling `PSO_CACHING` in `gpu/video.h`).
