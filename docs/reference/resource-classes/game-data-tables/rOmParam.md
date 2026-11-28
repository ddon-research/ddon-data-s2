---
status: reconstructed
---

# rOmParam

The catalogue of [stage](../../glossary.md#stage) objects ("Om"): each record gives an object id and its unit class, the resources it is built from (model, collision, motion list, sounds, effects, swing model, soft and rigid bodies, their broken variants, zones, joint info) and its physics, night colour, navigation box and attack settings *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the resources it names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.omp` |
| Version | `u16` at 0x4 = 56 (`cOmParam::DATA_VERSION`), after the `rTable` magic `TBL\0` |
| [DTI](../../glossary.md#dti) id | `0x51980bff` |
| [Base chain](../../glossary.md#base-chain) | `rOmParam : rTable : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOmParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 2 of 2 files (all-roots run t649; golden t661 the same) |
| Save | own 2 of 2 [round trips](../../glossary.md#round-trip); derived 0 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An `rTable`, not an `rTbl2`: `rOmParam::load` (0x1aaa8b0) wraps the stream in a 4,096-byte `MtDataReader` and calls `loadData(MtDataReader&)` (0x1aaaa40; approximate, since the body oracle answers unavailable for its loop, while its load is exact on 2 of 2 files):

| Offset | Type | Field |
| --- | --- | --- |
| 0x0 | `u32` | magic, compared with `rTable::mMagic` (`TBL\0`) |
| 0x4 | `u16` | version, compared with `cOmParam::DATA_VERSION` (56) |
| 0x6 | `u16` | unused (`dmy`) |
| 0x8 | `u32` | record count |
| 0xc | records | each `new (16u) cOmParam`, filled by `loadData(in, pObj)` and added to `rTable::mArray` |

`rOmParam::loadData(MtDataReader&, cOmParam*)` (0x6c6660) reads a record with `nDDOIO::readData` at each field's [DWARF](../../glossary.md#dwarf) width, 351 bytes on disk (`pmparam.omp`: 1,943 records, 682,005 bytes). A `cResPath<…>` field is one `u64` (`cResPathBase::mId`), where the files carry the target class's DTI id. The order is not the member order:

| Order | Fields | On disk |
| --- | --- | --- |
| 1 | `mOmID` | `s32` |
| 2 | `mrModel`, `mrObjCollision`, `mrMotionList`, `mrSoundMotionSe` | `cResPath`, 8 bytes each |
| 3 | `mUnitDTIID`, `mUseComponent`, `mOmSetType` | `u32` each |
| 4 | `mrEffectProvider`, `mrSoundRequest` | `cResPath` |
| 5 | `mReqSeFlag` | `u32` |
| 6 | `mFxIndex[i]`, `mSeIndex[i]`, interleaved for i = 0 to 3 | `s32` each |
| 7 | `mrSwingModel`, `mrSoftBody`, `mrRigidBody`, `mrBrRigidBody`, `mrBrModel`, `mrBrSoftBody`, `mrCaught`, `mrZone`, `mrOmZone`, `mrJointInfo` | `cResPath` |
| 8 | `mDetailBehavior`, `mMapIcon` | `u32` |
| 9 | `mKillLength` | `f32` |
| 10 | `mbUseNightColor`, `mNightColor` | `bool` (1 byte), `MtVector3` (`readV3`) |
| 11 | `mRigidTime`, `mRigidForce`, `mRigidOfsY`, `mRigidVelocity`, `mRigidWorldOfsY`, `mRigid1Frame`, `mOffSeLength` | `f32` each |
| 12 | `mKeyOfs` | `MtVector3` |
| 13 | `mbNav`, `mNavOBBPos`, `mNavOBBExtent` | `bool`, two `MtVector3` |
| 14 | `mbAtk`, `mShotGroup`, `mWepType` | `bool`, `u32`, `s32` |
| 15 | `mThrowVelocity`, `mThrowVectorY` | `f32` |
| 16 | `mArcTagID`, `mTargetJntNo`, `mTargetOfs` | `u32`, `s32`, `MtVector3` |
| 17 | `mColliOffFrame`, `mBlinkType` | `u32` |
| 18 | `mrCollision[0][0]`, `[0][1]`, `[1][0]`, `[1][1]` | `cResPath` |
| 19 | `mVersion` | `u32` |

Two members are not in the file: `mOmComment` (`MtString`, 0x20) and `mJointNum` (`s32`, 0x2c).

`rOmParam::save` (0x1aaa920) wraps the stream in an `MtDataWriter` and calls the inlined `saveData(MtDataWriter&)`, which writes the magic, `cOmParam::DATA_VERSION` as a `u16`, a zero `u16` and the count, then `saveData(out, pData)` (0x6c6b10, a [recorded body](../../glossary.md#recorded-body)) per record in the load's order.

## Sample values

`nativePC/rom/base/obj/om/pmparam.omp` (682,005 bytes): 1943 records in the extractor's `OmParamTable` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `ArcTagID` | 1148846080 | 1148846080 | 1148846080 | 1148846080 | 1148846080 |
| `Atk` | false | false | false | false | false |
| `BlinkType` | 0 | 0 | 0 | 1 | 0 |
| `BlinkTypeName` | "OM_BLINK_NONE" | "OM_BLINK_NONE" | "OM_BLINK_NONE" | "OM_BLINK_NORMAL" | "OM_BLINK_NONE" |
| `ColliOffFrame` | 0 | 0 | 0 | 0 | 0 |
| `DetailBehavior` | 2 | 2 | 2 | 2 | 8 |
| `FxIndex0` | -1 | -1 | -1 | -1 | -1 |
| `FxIndex1` | -1 | -1 | -1 | -1 | -1 |

The first 8 of 60 members.

*Inferred:* the extractor's `ArcTagID` is 1148846080 (0x447A0000, the bits of the `f32` 1000) in all 1,943 records, and its first record's `TargetJntNo` is 1065353216 (0x3F800000, the bits of 1.0). The load reads these two as `u32` and `s32` (order 16 above), so either the file holds floats there or the extractor's fields are shifted; no field dump covers this file to decide.

## Data model

The catalogue of stage objects: each [`cOmParam`](../../data-classes/game-data-tables/cOmParam.md) is one object kind, the `Om` number a layout's object record places ([Stage layouts](../../../explanation/resources/stage-layouts.md)), with its unit class (`uOmModel` or `uOmSwingModel`), the 17 resources it is built from (model, collision, motions, sounds, effects, broken variants, zones), its physics and its map icon. 1,943 kinds per file.

<!-- data-model:generated begin -->
The classes `rOmParam` holds its data in, from the DWARF layout records: 2 types with 55 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rOmParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOmParam`](../../data-classes/game-data-tables/cOmParam.md) | One record per stage object kind, 1,943 per file. | `MtObject` | 55 |
| `rOmParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rOmParam`

No data members.

### Nested types

#### `rOmParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOmParam` | 55 | 416 | [`cOmParam`](../../data-classes/game-data-tables/cOmParam.md) |

### Other resources it names

- [`rCaughtInfoParam`](../game-data-other/rCaughtInfoParam.md)
- [`rCollision`](../collision-and-physics/rCollision.md)
- [`rDeformWeightMap`](../model-and-mesh/rDeformWeightMap.md)
- [`rEffectProvider`](../effect/rEffectProvider.md)
- [`rJointInfo`](../animation-and-motion/rJointInfo.md)
- [`rModel`](../model-and-mesh/rModel.md)
- [`rMotionList`](../animation-and-motion/rMotionList.md)
- [`rObjCollision`](../collision-and-physics/rObjCollision.md)
- [`rRigidBody`](../collision-and-physics/rRigidBody.md)
- [`rSoundMotionSe`](../sound/rSoundMotionSe.md)
- [`rSoundRequest`](../sound/rSoundRequest.md)
- [`rSwingModel`](../model-and-mesh/rSwingModel.md)
- [`rZone`](../stage-and-map/rZone.md)

### Readers

- `cOmComponent::initMotionSe` (`shared/cOmComponent.cpp`)
- `cOmControl::getOmParam` (`shared/cOmControl.cpp`)
- `cOmControl::initLot` (`shared/cOmControl.cpp`)
- `cOmParam::MyDTI::newInstance` (`rOmParam/rOmParam.cpp`)
- `sOmManager::findOmParam` (`shared/sOmManager.cpp`)
- `sOmManager::getGatherGrp` (`shared/sOmManager.cpp`)
- `sOmManager::setOMPResource` (`shared/sOmManager.cpp`)
- `uOmModel::getOmParam` (`shared/uOmModel.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

rOmParam has 13 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

The resource paths are DTI ids inside every sampled file (2 of 2):

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rModel](../model-and-mesh/rModel.md) | DTI in files: 934 hits |
| loads or holds | [rCollision](../collision-and-physics/rCollision.md) | DTI in files: 900 hits |
| loads or holds | [rEffectProvider](../effect/rEffectProvider.md) | DTI in files: 220 hits |
| loads or holds | [rSoundRequest](../sound/rSoundRequest.md) | DTI in files: 160 hits |
| loads or holds | [rObjCollision](../collision-and-physics/rObjCollision.md) | DTI in files: 150 hits |
| loads or holds | [rSwingModel](../model-and-mesh/rSwingModel.md) | DTI in files: 94 hits |
| loads or holds | [rSoundMotionSe](../sound/rSoundMotionSe.md) | DTI in files: 58 hits |
| loads or holds | [rMotionList](../animation-and-motion/rMotionList.md) | DTI in files: 56 hits |
| loads or holds | [rRigidBody](../collision-and-physics/rRigidBody.md) | DTI in files: 42 hits |
| loads or holds | [rDeformWeightMap](../model-and-mesh/rDeformWeightMap.md) | DTI in files: 40 hits |
| loads or holds | [rCaughtInfoParam](../game-data-other/rCaughtInfoParam.md) | DTI in files: 14 hits |
| loads or holds | [rJointInfo](../animation-and-motion/rJointInfo.md) | DTI in files: 4 hits |
| loads or holds | [rZone](../stage-and-map/rZone.md) | DTI in files: 4 hits |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in [ARCC](../../glossary.md#arcc) tables |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/om/pmparam.omp` | 682,005 | `base/obj/om` |
| `nativePC/rom/game_common/obj/om/pmparam.omp` | 682,005 | `game_common/obj/om` |
| `base.arc:obj\om\pmparam` | 47,088 packed, 682,005 unpacked | rom root |
