---
status: reconstructed
---

# rChildRegionStatusParam

The hit regions ("child regions") of an enemy's body: per region, its parent regions, its physical and magic tolerances, how it scales shrink, blow, down and shake reactions, its core (weak point) joint, its surface and its weak-element flags *([inferred](../../glossary.md#inferred) from the member names)*. Files sit under `obj/hmem/region` and in the player's `param/region`; the same records also arrive nested inside [rChildRegionStatusParamList](rChildRegionStatusParamList.md).

## At a glance

| | |
| --- | --- |
| Extension | `.crs` |
| Version | `u32` at 0x0 = 65 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x4083fa81` |
| [Base chain](../../glossary.md#base-chain) | `rChildRegionStatusParam : rTbl2<cChildRegionStatusParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h`](/recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 57 loose files; 57 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 57 of 57 files |
| Save | own 0; derived 57 of 57 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cChildRegionStatusParam>::load` (0x1aafd90), the default `loadCore` (0x1aafea0), then `rChildRegionStatusParam::loadData` (0x6e3ab0, recorded) per record, 324 bytes on disk (`hmem_child_region`: 1 record, 332 bytes). The read order, each field at its [DWARF](../../glossary.md#dwarf) width:

1. `mNo` (`u32`), `mParentNo[0..1]` (`u32`), `mAttackTolerance[0..3]` (`f32`);
2. `mMagicTolerance[1..6]` (`f32`): the loop starts at 1, so index 0 is never read;
3. `mShrinkAdj`, `mBlowAdj`, `mDownAdj`, `mOcdAdj`, `mRageShrinkAdj` (`f32`);
4. for shrink, blow and down in turn, the damage rates `…Phys[0..3]` and `…Magic[0..6]` (`f32`), then `mShakeAdjPhys[0..3]` and `mShakeAdjMagic[0..6]`;
5. `mShakeAdjShake`, `mHitStopAdj`, `mHitSlowAdj` (`f32`), `mHitStopDefenceAttr`, `mSurface` (`u32`), `mIsClimbBonus`, `mIsDownWeakRegion` (`bool`);
6. the core point: `mCorePointType` (`u32`), `mCorePointID`, `mCoreJointNo` (`s32`), `mCoreJointOffset` (`readV3`), `mCoreEpvIndex`, `mCoreEpvElementNo` (`s32`);
7. `mAttackReactionType[0..3]` (`u32`), then six `mIsElementWeakRegion` flags (`bool`).

`cChildRegionStatusParam` holds them in member order (0x8 to 0x157). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs` (332 bytes): 1 record of `cChildRegionStatusParam` (352 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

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

The first 8 of 18 printed members; 14 members the dump does not print are left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON disagrees on 3 of 17 scalar values compared, and the reconstruction's load decides: `mBlowAdj` reads 1 here and 0 in the extractor, `mDownAdj` 0 and 1, `mShakeAdjShake` 0 and 1. The extractor's values for the members the dump does not print are left out for that reason.

## Data model

An `rChildRegionStatusParam` (`.crs`) describes the body regions of a unit, the parts a hit can strike: for each, its number and its two parent regions, its resistance to the four physical attack types and to the seven elements, multipliers on stagger, knock-back, knock-down, conditions, shake and hit stop, the damage those reactions take per attack type and element, the surface it is made of (`RESION_SURFACE_TYPE`), the core point it carries, and whether it is a climbing or down weak point. `cChildRegionStatus::setParamFromRes` copies every field into the live region. 57 files, the human enemies' (`hmem_child_region*.crs`) and `HumanChildRegionParam.crs`; the enemies' own come through [rChildRegionStatusParamList](rChildRegionStatusParamList.md).

<!-- data-model:generated begin -->
The classes `rChildRegionStatusParam` holds its data in: 2 types with 32 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rChildRegionStatusParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cChildRegionStatusParam`](../../data-classes/game-data-tables/cChildRegionStatusParam.md) | One body region (a child region) of a unit: its resistances, reaction multipliers, surface and core point. | `MtObject` | 32 |
| `rChildRegionStatusParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rChildRegionStatusParam`

No data members.

### Nested types

#### `rChildRegionStatusParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cChildRegionStatusParam` | 32 | 352 | [`cChildRegionStatusParam`](../../data-classes/game-data-tables/cChildRegionStatusParam.md) |

### Readers

- `cChildRegionStatus::setParamFromRes` (`recompilation/src/DD_ONLINE/prog/cChildRegionStatus.cpp`)
- `cpHpDamageCtrl::addChildRegion` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::initChildRegion` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::setResChildRegion` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpRegionStatusCtrl::changeRegionStatusNo` (`recompilation/src/DD_ONLINE/prog/cpRegionStatusCtrl.cpp`)
- `rTbl2<cChildRegionStatusParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rChildRegionStatusParam`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rChildRegionStatusParamList`, which the export leaves out
- `uHuman::setupBeforeContext` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 64 records of `cChildRegionStatusParam` in 57 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON differs on 168 of 1,088 values compared in 57 files; the dump's values stand (the first 10 listed):

| File | Record | Field | Key | Dump | Extractor |
| --- | --- | --- | --- | --- | --- |
| `nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs` | 0 | `mBlowAdj` | `BlowAdj` | `1` | `0.0` |
| `nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs` | 0 | `mDownAdj` | `DownAdj` | `0` | `1.0` |
| `nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs` | 0 | `mShakeAdjShake` | `ShakeAdjShake` | `0` | `1.0` |
| `nativePC/rom/EM/EM011001/obj/hmem/region/hmem_child_region.crs` | 0 | `mBlowAdj` | `BlowAdj` | `1` | `0.0` |
| `nativePC/rom/EM/EM011001/obj/hmem/region/hmem_child_region.crs` | 0 | `mDownAdj` | `DownAdj` | `0` | `1.0` |
| `nativePC/rom/EM/EM011001/obj/hmem/region/hmem_child_region.crs` | 0 | `mShakeAdjShake` | `ShakeAdjShake` | `0` | `1.0` |
| `nativePC/rom/EM/EM011002/obj/hmem/region/hmem_child_region.crs` | 0 | `mBlowAdj` | `BlowAdj` | `1` | `0.0` |
| `nativePC/rom/EM/EM011002/obj/hmem/region/hmem_child_region.crs` | 0 | `mDownAdj` | `DownAdj` | `0` | `1.0` |
| `nativePC/rom/EM/EM011002/obj/hmem/region/hmem_child_region.crs` | 0 | `mShakeAdjShake` | `ShakeAdjShake` | `0` | `1.0` |
| `nativePC/rom/EM/EM011003/obj/hmem/region/hmem_child_region.crs` | 0 | `mBlowAdj` | `BlowAdj` | `1` | `0.0` |

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 57 | 64 | 1 | 1 | 8 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/hmem/region/*.crs` | 56 | 56 |
| `nativePC/rom/Human/obj/pl/pl#/param/region/*.crs` | 1 | 8 |

#### Field values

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

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rChildRegionStatusParamList](rChildRegionStatusParamList.md) | each record's `mpChildRegion`, read by `loadRoot` from the same stream |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 57 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 4 hits in 4 of 24 sampled `.ala` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011000/obj/hmem/region/hmem_child_region.crs` | 332 | `EM/EM011000/obj/hmem/region` |
| `nativePC/rom/EM/EM011025/obj/hmem/region/hmem_child_region2.crs` | 332 | `EM/EM011025/obj/hmem/region` |
| `Human.arc:obj\pl\pl000000\param\region\HumanChildRegionParam` | 96 packed, 2,600 unpacked | rom root |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011000/obj/hmem/region/hmem_child_region.crs.json`](/client/02030004-v2/EM/EM011000/obj/hmem/region/hmem_child_region.crs.json).
