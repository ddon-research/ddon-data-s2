# `cChildRegionStatusParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cChildRegionStatusParam : MtObject` |
| Size | 352 bytes (0x160), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |
| Reached from | [`rChildRegionStatusParam`](../../resource-classes/game-data-tables/rChildRegionStatusParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNo` | `u32` |  | The region's number on the body; 0 in 57 of the 64 records. |
| 0xc | `mParentNo` | `u32[2]` |  | The two parent regions this region passes damage to (`cParentRegionStatusParam`) *(inferred from the name)*. |
| 0x14 | `mAttackTolerance` | `f32[4]` |  | The region's resistance to each of the four physical attack types *(inferred: indexed by `cAttackParam::mAttackType2`)*. |
| 0x24 | `mMagicTolerance` | `f32[7]` |  | The region's resistance to each element, `nDDOGame::ELEMENT_TYPE` (`ELEMENT_TYPE_NUM` = 7). |
| 0x40 | `mShrinkAdj` | `f32` |  | The multiplier on stagger taken here; 1 in every record. |
| 0x44 | `mBlowAdj` | `f32` |  | The multiplier on knock-back taken here; 1 in every record. |
| 0x48 | `mDownAdj` | `f32` |  | The multiplier on knock-down taken here; 0 or 1. |
| 0x4c | `mShrinkDamageRatePhys` | `f32[4]` |  | Stagger damage rates per physical attack type *(inferred from the name)*. |
| 0x5c | `mShrinkDamageRateMagic` | `f32[7]` |  | Stagger damage rates per element *(inferred from the name)*. |
| 0x78 | `mBlowDamageRatePhys` | `f32[4]` |  | Knock-back damage rates per physical attack type *(inferred from the name)*. |
| 0x88 | `mBlowDamageRateMagic` | `f32[7]` |  | Knock-back damage rates per element *(inferred from the name)*. |
| 0xa4 | `mDownDamageRatePhys` | `f32[4]` |  | Knock-down damage rates per physical attack type *(inferred from the name)*. |
| 0xb4 | `mDownDamageRateMagic` | `f32[7]` |  | Knock-down damage rates per element *(inferred from the name)*. |
| 0xd0 | `mRageShrinkAdj` | `f32` |  | The stagger multiplier while the enemy rages *(inferred from the name)*; 1 in every record. |
| 0xd4 | `mOcdAdj` | `f32` |  | The multiplier on condition power taken here; 1 in every record. |
| 0xd8 | `mShakeAdjPhys` | `f32[4]` |  | Shake-off rates per physical attack type *(inferred from the name)*. |
| 0xe8 | `mShakeAdjMagic` | `f32[7]` |  | Shake-off rates per element *(inferred from the name)*. |
| 0x104 | `mShakeAdjShake` | `f32` |  | The multiplier on shake attacks; 0 or 1. |
| 0x108 | `mHitStopAdj` | `f32` |  | The multiplier on hit stop; 1 in every record. |
| 0x10c | `mHitSlowAdj` | `f32` |  | The multiplier on hit slow; 1 in every record. |
| 0x110 | `mHitStopDefenceAttr` | `u32` |  | `nRegionStatus::HIT_STOP_DEFFENCE_ATTR`: 0 normal, 1 no hit stop, 2 no hit slow, 3 neither *(the enum: `setParamFromRes` copies it to `cChildRegionStatus`)*; 0 in every record. |
| 0x114 | `mCorePointType` | `u32` |  | `nRegionStatus::CORE_POINT_TYPE` (0 none, 1 core point, 2 to 9 erosion masks and tentacles): `setParamFromRes` casts it to that enum. 0 in every record. |
| 0x118 | `mCorePointID` | `s32` |  | The core point's id; -1 for none (every record). |
| 0x11c | `mCoreJointNo` | `s32` |  | The joint the core point sits on; -1 for none. |
| 0x120 | `mCoreJointOffset` | `MtVector3` | 16 | The core point's offset from that joint *(inferred from the name)*. |
| 0x130 | `mCoreEpvIndex` | `s32` |  | The core point's effect (`rEffectProvider` entry); -1 for none *(inferred from the name)*. |
| 0x134 | `mCoreEpvElementNo` | `s32` |  | The element within that effect entry; -1 for none *(inferred from the name)*. |
| 0x138 | `mSurface` | `u32` |  | The region's material for hit effects and sounds, `nRegionStatus::RESION_SURFACE_TYPE` (0 liquid, 1 meat, 2 bone, 3 wood, 4 stone, 5 iron, ...); 1 meat in every record *(the enum: the name and range)*. |
| 0x13c | `mIsClimbBonus` | `bool` |  | A climbing hit here earns the climbing bonus (`cpHpDamageCtrl::makeDamageAdj` reads it with `cAttackParam::mClimbAttackFlag2`); false in every record. |
| 0x13d | `mIsDownWeakRegion` | `bool` |  | The region is a weak point while the enemy is down *(inferred from the name)*; false in every record. |
| 0x140 | `mAttackReactionType` | `u32[4]` |  | The reaction to each of the four physical attack types *(inferred from the name)*. |
| 0x150 | `mIsElementWeakRegion` | `bool[7]` |  | Whether the region is weak to each element, per `nDDOGame::ELEMENT_TYPE` *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cChildRegionStatusParam` records: 64 records in 57 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNo` | 0x8 | 64 | 8 | `0` | `7` | `0` (57), `1` (1), `2` (1) |
| `mShrinkAdj` | 0x40 | 64 | 1 | `1` | `1` | `1` (64) |
| `mBlowAdj` | 0x44 | 64 | 1 | `1` | `1` | `1` (64) |
| `mDownAdj` | 0x48 | 64 | 2 | `0` | `1` | `0` (56), `1` (8) |
| `mRageShrinkAdj` | 0xd0 | 64 | 1 | `1` | `1` | `1` (64) |
| `mOcdAdj` | 0xd4 | 64 | 1 | `1` | `1` | `1` (64) |
| `mShakeAdjShake` | 0x104 | 64 | 2 | `0` | `1` | `0` (56), `1` (8) |
| `mHitStopAdj` | 0x108 | 64 | 1 | `1` | `1` | `1` (64) |
| `mHitSlowAdj` | 0x10c | 64 | 1 | `1` | `1` | `1` (64) |
| `mHitStopDefenceAttr` | 0x110 | 64 | 1 | `0` | `0` | `0` (64) |
| `mCorePointType` | 0x114 | 64 | 1 | `0` | `0` | `0` (64) |
| `mCorePointID` | 0x118 | 64 | 1 | `-1` | `-1` | `-1` (64) |
| `mCoreJointNo` | 0x11c | 64 | 1 | `-1` | `-1` | `-1` (64) |
| `mCoreEpvIndex` | 0x130 | 64 | 1 | `-1` | `-1` | `-1` (64) |
| `mCoreEpvElementNo` | 0x134 | 64 | 1 | `-1` | `-1` | `-1` (64) |
| `mSurface` | 0x138 | 64 | 1 | `1` | `1` | `1` (64) |
| `mIsClimbBonus` | 0x13c | 64 | 1 |  |  | `false` (64) |
| `mIsDownWeakRegion` | 0x13d | 64 | 1 |  |  | `false` (64) |

## Where the code reads it

- `cChildRegionStatus::setParamFromRes` (`recompilation/src/DD_ONLINE/prog/cChildRegionStatus.cpp`)
- `cpHpDamageCtrl::addChildRegion` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpRegionStatusCtrl::changeRegionStatusNo` (`recompilation/src/DD_ONLINE/prog/cpRegionStatusCtrl.cpp`)
- `rChildRegionStatusParam::loadData` (`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.cpp`)
- `rTbl2<cChildRegionStatusParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rChildRegionStatusParam`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rChildRegionStatusParamList`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rChildRegionStatusParam`](../../resource-classes/game-data-tables/rChildRegionStatusParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rChildRegionStatusParam`](../../resource-classes/game-data-tables/rChildRegionStatusParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011000/obj/hmem/region/hmem_child_region.crs.json`](/client/02030004-v2/EM/EM011000/obj/hmem/region/hmem_child_region.crs.json).
