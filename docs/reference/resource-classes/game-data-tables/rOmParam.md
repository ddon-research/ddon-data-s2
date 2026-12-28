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
| Header | [`recompilation/src/DD_ONLINE/prog/rOmParam.h`](/recompilation/src/DD_ONLINE/prog/rOmParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 2 of 2 files |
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
The classes `rOmParam` holds its data in: 2 types with 55 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `cFurniture::Info::createUnit` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `cLayoutSetOm::createUnitOm` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cLayoutSetOm::setLayoutUnitClient` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cLayoutSetOm::setLayoutUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetOm.cpp`)
- `cOmComponent::initMotionSe` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmComponent::initObjCollision` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmComponent::setEffect` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmControl::getOmParam` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::initLot` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::initZone` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::isNoZonePL` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveCtrlEmKill` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveCtrlNext` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveMapIcon` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::moveSbc` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmControl::~cOmControl` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cOmTreeControl::initSbc` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cQuestUnitGroup::createOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cpOmBadStatus::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmBase::setLinkNavExt` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmBowlOfLife::move` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmBreakTarget::setup` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmCarrying::ActDrop::init` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmCarrying::ActThrow::init` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- `cpOmDoor::setTouchCol` (`recompilation/src/DD_ONLINE/prog/cpOmComponent.cpp`)
- and 25 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 3,886 records in 2 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 3,886 | 1,943 | 1,943 | 1,943 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/obj/om/*.omp` | 1 | 1,943 |
| `nativePC/rom/game_common/obj/om/*.omp` | 1 | 1,943 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ArcTagID` |  | 3,886 | 1 | `1148846080` | `1148846080` | `1148846080` (3,886) |
| `Atk` |  | 3,886 | 2 |  |  | `false` (3,828), `true` (58) |
| `BlinkType` |  | 3,886 | 2 | `0` | `1` | `0` (3,764), `1` (122) |
| `BlinkTypeName` |  | 3,886 | 2 |  |  | `"OM_BLINK_NONE"` (3,764), `"OM_BLINK_NORMAL"` (122) |
| `ColliOffFrame` |  | 3,886 | 5 | `0` | `110` | `0` (3,842), `90` (28), `110` (10) |
| `DetailBehavior` |  | 3,886 | 24 | `0` | `163863` | `3` (886), `2` (826), `0` (696) |
| `FxIndex0` |  | 3,886 | 7 | `-1` | `10` | `-1` (3,822), `6` (26), `2` (14) |
| `FxIndex1` |  | 3,886 | 6 | `-1` | `11` | `-1` (3,844), `6` (14), `7` (14) |
| `FxIndex2` |  | 3,886 | 4 | `-1` | `12` | `-1` (3,874), `12` (6), `8` (4) |
| `FxIndex3` |  | 3,886 | 4 | `-1` | `13` | `-1` (3,876), `13` (6), `4` (2) |
| `JointNum` |  | 3,886 | 1 | `-1` | `-1` | `-1` (3,886) |
| `KeyOfs.X` |  | 3,886 | 13 | `-430.0` | `500.0` | `0.0` (3,816), `80.0` (18), `-360.0` (16) |
| `KeyOfs.Y` |  | 3,886 | 23 | `60.0` | `880.0` | `120.0` (3,728), `150.0` (20), `160.0` (18) |
| `KeyOfs.Z` |  | 3,886 | 24 | `-520.0` | `1280.0` | `0.0` (3,792), `1050.0` (16), `80.0` (12) |
| `KillLength` |  | 3,886 | 20 | `0.0` | `2000.0` | `100.0` (1,684), `300.0` (732), `200.0` (716) |
| `MapIcon` |  | 3,886 | 36 | `0` | `40` | `0` (3,418), `31` (80), `2` (74) |
| `Nav` |  | 3,886 | 2 |  |  | `false` (3,754), `true` (132) |
| `NavOBBExtent.X` |  | 3,886 | 21 | `50.0` | `2000.0` | `50.0` (3,768), `395.0` (22), `200.0` (20) |
| `NavOBBExtent.Y` |  | 3,886 | 2 | `50.0` | `100.0` | `50.0` (3,884), `100.0` (2) |
| `NavOBBExtent.Z` |  | 3,886 | 2 | `50.0` | `260.0` | `50.0` (3,884), `260.0` (2) |
| `NavOBBPos.X` |  | 3,886 | 3 | `0.0` | `140.0` | `0.0` (3,858), `140.0` (16), `80.0` (12) |
| `NavOBBPos.Y` |  | 3,886 | 1 | `0.0` | `0.0` | `0.0` (3,886) |
| `NavOBBPos.Z` |  | 3,886 | 1 | `0.0` | `0.0` | `0.0` (3,886) |
| `NightColor.X` |  | 3,886 | 3 | `0.336788` | `1.35` | `1.0` (3,878), `0.336788` (4), `1.35` (4) |
| `NightColor.Y` |  | 3,886 | 3 | `0.336788` | `1.35` | `1.0` (3,878), `0.336788` (4), `1.35` (4) |
| `NightColor.Z` |  | 3,886 | 3 | `0.336788` | `1.35` | `1.0` (3,878), `0.336788` (4), `1.35` (4) |
| `OffSeLength` |  | 3,886 | 1 | `0.0` | `0.0` | `0.0` (3,886) |
| `OmID` |  | 3,886 | 1,943 | `500000` | `610001` | `500000` (2), `500001` (2), `500010` (2) |
| `OmSetType` |  | 3,886 | 4 | `0` | `3` | `0` (2,472), `1` (1,378), `2` (30) |
| `OmSetTypeName` |  | 3,886 | 4 |  |  | `"OM_LOT_SET_TYPE_SM"` (2,472), `"OM_LOT_SET_TYPE_OM"` (1,378), `"OM_LOT_SET_TYPE_HM"` (30) |
| `ReqSeFlag` |  | 3,886 | 10 | `0` | `8193` | `0` (3,578), `1` (158), `512` (94) |
| `ResPathBrModel` |  | 3,886 | 55 | `0` | `6386482877172131728` | `0` (3,778), `6386482873114654278` (2), `6386482873293450067` (2) |
| `ResPathBrRigidBody` |  | 3,886 | 54 | `0` | `3048821125252754049` | `0` (3,780), `3048821121108587646` (2), `3048821121120532774` (2) |
| `ResPathBrSoftBody` |  | 3,886 | 6 | `0` | `7612707592002407638` | `0` (3,876), `7612707590196236240` (2), `7612707590290588765` (2) |
| `ResPathCaught` |  | 3,886 | 4 | `0` | `7709918546637987182` | `0` (3,830), `7709918546617169753` (50), `7709918546637987182` (4) |
| `ResPathCollision` |  | 3,886 | 915 |  |  | `[0, 0, 0, 0]` (1,844), `[5907728337642825742, 0, 5907728337772297053, 0]` (10), `[5907728337947635512, 0, 5907728338070813803, 0]` (10) |
| `ResPathEffectProvider` |  | 3,886 | 421 | `0` | `1304103949674214668` | `0` (3,018), `1304103945731673412` (4), `1304103946000874842` (4) |
| `ResPathJointInfo` |  | 3,886 | 3 | `0` | `5099088271162456281` | `0` (3,870), `5099088271158887067` (10), `5099088271162456281` (6) |
| `ResPathModel` |  | 3,886 | 1,745 | `0` | `6386482877271151711` | `0` (248), `6386482873521793522` (22), `6386482873901583161` (22) |
| `ResPathMotionList` |  | 3,886 | 104 | `0` | `8539402695396601576` | `0` (3,656), `8539402692916595065` (8), `8539402695182916517` (6) |
| `ResPathObjCollision` |  | 3,886 | 246 | `0` | `1845445334229210970` | `0` (3,266), `1845445331836922523` (22), `1845445333022420302` (18) |
| `ResPathOmZone` |  | 3,886 | 10 | `0` | `1968648532605404397` | `0` (3,866), `1968648530256185143` (4), `1968648528644238277` (2) |
| `ResPathRigidBody` |  | 3,886 | 31 | `0` | `3048821125264865705` | `0` (3,826), `3048821121176638757` (2), `3048821121441334033` (2) |
| `ResPathSoftBody` |  | 3,886 | 73 | `0` | `7612707593592332939` | `0` (3,736), `7612707593317991421` (6), `7612707592842246077` (4) |
| `ResPathSoundMotionSe` |  | 3,886 | 88 | `0` | `5522090618392870085` | `0` (3,664), `5522090617323879134` (12), `5522090614786498934` (10) |
| `ResPathSoundRequest` |  | 3,886 | 290 | `0` | `2003056640987342974` | `0` (3,234), `2003056639914769118` (12), `2003056637377388918` (10) |
| `ResPathSwingModel` |  | 3,886 | 181 | `0` | `2701367565407275368` | `0` (3,524), `2701367563112932945` (4), `2701367561124651141` (2) |
| `ResPathZone` |  | 3,886 | 6 | `0` | `1968648532195835309` | `0` (3,876), `1968648531014679492` (2), `1968648531504165042` (2) |
| `RigidForce` |  | 3,886 | 1 | `0.0` | `0.0` | `0.0` (3,886) |
| `RigidOfsY` |  | 3,886 | 4 | `0.0` | `80.0` | `50.0` (3,870), `0.0` (10), `20.0` (4) |
| `RigidTime` |  | 3,886 | 1 | `0.0` | `0.0` | `0.0` (3,886) |
| `RigidVelocity` |  | 3,886 | 3 | `300.0` | `500.0` | `400.0` (3,868), `300.0` (14), `500.0` (4) |
| `RigidWorldOfsY` |  | 3,886 | 11 | `3.0` | `10000.0` | `10.0` (3,594), `20.0` (106), `50.0` (90) |
| `SeIndex0` |  | 3,886 | 4 | `-1` | `200` | `-1` (3,822), `45` (28), `65` (24) |
| `SeIndex1` |  | 3,886 | 6 | `-1` | `201` | `-1` (3,844), `40` (24), `200` (6) |
| `SeIndex2` |  | 3,886 | 4 | `-1` | `201` | `-1` (3,874), `201` (6), `75` (4) |
| `SeIndex3` |  | 3,886 | 4 | `-1` | `203` | `-1` (3,876), `203` (6), `1` (2) |
| `ShotGroup` |  | 3,886 | 45 | `0` | `44` | `0` (3,790), `3` (8), `8` (4) |
| `TargetJntNo` |  | 3,886 | 1 | `1065353216` | `1065353216` | `1065353216` (3,886) |
| `TargetOfs.X` |  | 3,886 | 1 | `0.0` | `0.0` | `0.0` (3,886) |

And 10 fields more.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `OmParam` | 3,886 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/obj/om/pmparam.omp`.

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

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/om/pmparam.omp.json`](/client/02030004-v2/base/obj/om/pmparam.omp.json).
