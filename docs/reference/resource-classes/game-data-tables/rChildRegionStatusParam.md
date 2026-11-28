---
status: reconstructed
---

# rChildRegionStatusParam

The hit regions ("child regions") of an enemy's body: per region, its parent regions, its physical and magic tolerances, how it scales shrink, blow, down and shake reactions, its core (weak point) joint, its surface and its weak-element flags *(inferred from the member names)*. Files sit under `obj/hmem/region` and in the player's `param/region`; the same records also arrive nested inside [rChildRegionStatusParamList](rChildRegionStatusParamList.md).

## At a glance

| | |
| --- | --- |
| Extension | `.crs` |
| Version | `u32` at 0x0 = 65 (`getDataVersion()`) |
| DTI id | `0x4083fa81` |
| Base chain | `rChildRegionStatusParam : rTbl2<cChildRegionStatusParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 57 loose files; 57 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 57 of 57 files (all-roots run t649) |
| Save | own 0; derived 57 of 57 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cChildRegionStatusParam>::load` (0x1aafd90), the default `loadCore` (0x1aafea0), then `rChildRegionStatusParam::loadData` (0x6e3ab0, recorded) per record, 324 bytes on disk (`hmem_child_region`: 1 record, 332 bytes). The read order, each field at its DWARF width:

1. `mNo` (`u32`), `mParentNo[0..1]` (`u32`), `mAttackTolerance[0..3]` (`f32`);
2. `mMagicTolerance[1..6]` (`f32`): the loop starts at 1, so index 0 is never read;
3. `mShrinkAdj`, `mBlowAdj`, `mDownAdj`, `mOcdAdj`, `mRageShrinkAdj` (`f32`);
4. for shrink, blow and down in turn, the damage rates `…Phys[0..3]` and `…Magic[0..6]` (`f32`), then `mShakeAdjPhys[0..3]` and `mShakeAdjMagic[0..6]`;
5. `mShakeAdjShake`, `mHitStopAdj`, `mHitSlowAdj` (`f32`), `mHitStopDefenceAttr`, `mSurface` (`u32`), `mIsClimbBonus`, `mIsDownWeakRegion` (`bool`);
6. the core point: `mCorePointType` (`u32`), `mCorePointID`, `mCoreJointNo` (`s32`), `mCoreJointOffset` (`readV3`), `mCoreEpvIndex`, `mCoreEpvElementNo` (`s32`);
7. `mAttackReactionType[0..3]` (`u32`), then six `mIsElementWeakRegion` flags (`bool`).

`cChildRegionStatusParam` holds them in member order (0x8 to 0x157). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs` (332 bytes): 1 record of `cChildRegionStatusParam` (352 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mNo` | 0 |
| `mShrinkAdj` | 1 |
| `mBlowAdj` | 1 |
| `mDownAdj` | 0 |
| `mRageShrinkAdj` | 1 |
| `mOcdAdj` | 1 |
| `mShakeAdjShake` | 0 |
| `mHitStopAdj` | 1 |

The first 8 of 18 printed members; 14 members the dump does not print are left out. ddon-extractor's JSON disagrees on 3 of 17 scalar values compared, and the reconstruction's load decides: `mBlowAdj` reads 1 here and 0 in the extractor, `mDownAdj` 0 and 1, `mShakeAdjShake` 0 and 1. The extractor's values for the members the dump does not print are left out for that reason.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rChildRegionStatusParamList](rChildRegionStatusParamList.md) | each record's `mpChildRegion`, read by `loadRoot` from the same stream |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 57 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 4 hits in 4 of 24 sampled `.ala` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs` | 332 | `EM/EM011000/obj/hmem/region` |
| `nativePC/rom/EM/EM011025/obj/hmem/region/hmem_child_region2.crs` | 332 | `EM/EM011025/obj/hmem/region` |
| `Human.arc:obj\pl\pl000000\param\region\HumanChildRegionParam` | 96 packed, 2,600 unpacked | rom root |
