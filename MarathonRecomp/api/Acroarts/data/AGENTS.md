# api/Acroarts/data

Mapped ACD animation data chunk types:

- Header/types: `SpChunk.h`, `SpTypes.h`, `_acdHeader.h`, `_acdChunkArray.h`.
- Tree/chunks: `_acdBranch*.h` (branch, chain, control), `_acdLeaf*.h`, `_acdTrunk*.h`, `_acdMom*.h`, `_acdSimpleNotice.h`.
- Resource arrays (`res/`): `_acdResArray*` (camera, cell sprite, extra, light, model, primitive, screen), `_acdResource.h`, and array/resource types `_acdEXT/HCA/HCM/HLI/HLM/HMD/HMO/HMT/HSC/HSM/HSP/HTXArray.h`.

Raw animation data parsed by the recompiled Acroarts code; follow `api/AGENTS.md`.
