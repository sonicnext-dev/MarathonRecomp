# api/Acroarts

Mapped structures from the **Acroarts** animation middleware used by the game.

- `data/` — ACD (animation data) chunk types (`SpChunk`, `SpTypes`, `_acdHeader`, `_acdBranch*`, `_acdLeaf*`, `_acdTrunk*`, `_acdMom*`, controls/params) and resource arrays under `data/res/` (`_acdResArray*`, `_acdEXT/HCA/HCM/...`).
- `kine/` — ACK/SPK runtime structures (`AckDataInst`, `AckMomServer`, `SpkBase`, `SpkEssenceBase`, `SpkEssenceServer`, `SpkHeap`, `SpkHeapStatus`, `SpkSpangleBase`, `_ack*`, `_spkEssenceMaker`).

Follow `api/AGENTS.md` conventions (big-endian fields, offsets asserts, no `enum class`). The heap functions (`SpkHeap*`) are explicitly recompiled in `MarathonRecompLib/config/Marathon.toml.in`.
