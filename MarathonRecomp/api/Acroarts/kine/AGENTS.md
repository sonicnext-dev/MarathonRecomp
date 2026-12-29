# api/Acroarts/kine

Mapped ACK/SPK runtime structures for the Acroarts animation engine:

- `AckDataInst.h`, `AckMomServer.h`, `SpkBase.h`, `SpkEssenceBase.h`, `SpkEssenceServer.h`, `SpkHeap.h`, `SpkHeapStatus.h`, `SpkSpangleBase.h`, `SpkTypes.h`.
- ACK internals: `_ackBase.h`, `_ackBranchStatus.h`, `_ackLeaf.h`, `_ackLeafStatus.h`, `_ackMomBase.h`, `_ackMomMaker.h`, `_ackPrimitiveControl.h`, `_ackTrunkStatus.h`, `_spkEssenceMaker.h`.

`SpkHeap` functions are explicitly listed in `MarathonRecompLib/config/Marathon.toml.in` so they are recompiled (allocator must run guest-side for animation memory).
