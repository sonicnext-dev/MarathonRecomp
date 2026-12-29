# api/Kaim

Mapped **Kaim** AI/navigation middleware types:

- Agent/AI: `CAgent`, `CBrain`, `CBrainService`, `CBaseService`, `CAction`, `CActionAttribute`, `CData`, `CDataReader`, `CConstraint`, `IConstraint`, `CHeuristic`, `IHeuristic`.
- World/graph: `CWorld`, `CWorldService`, `CGraphData`, `CGraphManager`, `CNode`, `CEdge`, `CSpatialGraph`, `CPathObject`, `CPathObjectManager`, `CPropagationGraphTraversal`, `CSmartGraphTraversal`, `CPointPair`.
- Entities/attributes: `CEntity`, `CEntityAttribute`, `CEntityDefinition`, `CEntityProfile`, `CEntityInfo`, `CEntityInfoManager`, `CEntityInfoFilter`, `CEntityEyePosition`, `CEntityHeadDirection`, `CEntityMaxSpeed`, `CEntityVisualAcuteness`, `CEntityWidth`.
- Utility containers: `CArray`, `CStdArray`, `CVarList`, `CVector`, `CVertex`, `CObject`, `CTeam`, `CTimeManager`.

The Kaim bridge to the engine lives in `api/Sonicteam/KynapseSkel/` and `api/Sonicteam/` (`KynapseUtility`, etc.).
