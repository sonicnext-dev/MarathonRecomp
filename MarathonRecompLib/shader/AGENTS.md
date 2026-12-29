# MarathonRecompLib/shader

- `shader_cache.h` — interface header for the generated shader cache (`generated/shader/shader_cache.cpp` from XenosRecomp). Declares `ShaderCacheEntry` (hash, compressed DXIL/SPIR-V/AIR offsets and sizes, specialization-constant mask, original filename, owning `GuestShader*`) and the tables `g_shaderCacheEntries`, `g_compressedDxilCache`, `g_compressedAirCache`, `g_compressedSpirvCache` with their sizes.

The header is copied next to the generated shader cache during the build. Consumed by `gpu/guest_shader.cpp` to find and decompress compiled shaders for the active backend.
