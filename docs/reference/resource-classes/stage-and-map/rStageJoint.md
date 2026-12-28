---
status: reconstructed
---

# rStageJoint

How a large field [stage](../../glossary.md#stage) is split into a grid of areas and which parts each area joins: a grid parameter (start, cell size, cell counts and an area index per cell), a list of part records and a record kept for the whole stage *([inferred](../../glossary.md#inferred) from the members of `rStageJoint::Param`, `Info` and `mPersistentInfo`)*. Only 8 field stages have one.

## At a glance

| | |
| --- | --- |
| Extension | `.sja` |
| Version | `DATA_VERSION` 19 (at 0x4, after the magic `sja\0`) |
| [DTI](../../glossary.md#dti) id | `0x5d25e20a` |
| [Base chain](../../glossary.md#base-chain) | `rStageJoint : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStageJoint.h`](/recompilation/src/DD_ONLINE/prog/rStageJoint.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 8 loose files; 8 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 8 of 8 files |
| Save | derived 8 of 8 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageJoint::load` (0x6f7810, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x616a73 (`sja\0`), and `u32` version, 19.
2. `mParam` by `Param::load`: `mStartX`, `mStartZ`, `mDeltaX`, `mDeltaZ` (`f32`), `mAreaNumX`, `mAreaNumZ` (`u32`) and the area grid `mpArea`.
3. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`.
4. `mPersistentInfo`, one more `Info`.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sja` (11,960 bytes): 24 records in the extractor's `ArrayInfo` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `Color` | {A: 255, B: 255, G: 0, R: 0} | {A: 255, B: 255, G: 0, R: 115} | {A: 255, B: 255, G: 0, R: 255} | {A: 255, B: 112, G: 0, R: 255} | {A: 255, B: 0, G: 112, R: 255} |
| `Comment` | "" | "" | "" | "" | "" |
| `EfcColorZoneResId` | 0 | 0 | 0 | 0 | 0 |
| `EfcCtrlZoneResId` | 0 | 0 | 0 | 0 | 0 |
| `EffSbc0` | "scr\fd\collision\ma000_00_e00" | "scr\fd\collision\ma001_00_e00" | "scr\fd\collision\ma002_00_e00" | "scr\fd\collision\ma003_00_e00" | "scr\fd\collision\ma004_00_e00" |
| `EffSbc1` | "" | "" | "" | "" | "" |
| `EffSbc2` | "" | "" | "" | "" | "" |
| `Epv` | "effect\epv\st\st\st0100\p_ma000_00" | "effect\epv\st\st\st0100\p_ma001_00" | "effect\epv\st\st\st0100\p_ma002_00" | "effect\epv\st\st\st0100\p_ma003_00" | "effect\epv\st\st\st0100\p_ma004_00" |

The first 8 of 25 members.

## Data model

A stage joint cuts a large field stage into a grid of areas and says which files each area loads: a grid (start, cell size and counts, an area index per cell), one record per area naming its model, collisions, light, navigation mesh, trees, effects and sound, and one record for what stays loaded everywhere. Only 8 field stages have one *(inferred: so that only the areas near the player load, from the grid)*.

<!-- data-model:generated begin -->
The classes `rStageJoint` holds its data in: 7 types with 30 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStageJoint.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageJoint::Info` | One area's files: model, collisions, light, navigation mesh, trees, effects, sound, and the areas it joins. | `MtObject` | 22 |
| `rStageJoint::Info::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageJoint::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rStageJoint::Param` | The grid: where it starts, the cell size, the cell counts and each cell's area. | `MtObject` | 7 |
| `rStageJoint::Param::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rStageJoint`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParam` | `rStageJoint::Param` | 40 | The grid parameter, read first. |
| 0x98 | `mpArrayInfo` | `rStageJoint::Info*` |  | The area records. |
| 0xa0 | `mArrayInfoNum` | `u32` |  | Their count. |
| 0xa8 | `mPersistentInfo` | `rStageJoint::Info` | 896 | One more record, read last: what stays loaded in every area *(inferred: the name)*. |

### Nested types

#### `rStageJoint::Info`

A class of 896 bytes (0x380); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModel` | `MT_CHAR[64]` |  | The area's model scheduler path. |
| 0x48 | `mScrSbc` | `MT_CHAR[3][64]` |  | Up to three scenery collision paths. |
| 0x108 | `mEffSbc` | `MT_CHAR[3][64]` |  | Up to three effect collision paths. |
| 0x1c8 | `mLight` | `MT_CHAR[64]` |  | The light scheduler path. |
| 0x208 | `mNaviMesh` | `MT_CHAR[64]` |  | The navigation mesh path. |
| 0x248 | `mPlantTree` | `MT_CHAR[64]` |  | The tree placement path (`rPlantTree`). |
| 0x288 | `mEpv` | `MT_CHAR[64]` |  | The effect provider path. |
| 0x2c8 | `mSndInfo` | `MT_CHAR[64]` |  | The sound info path. |
| 0x308 | `mJoint` | `s8[16]` |  | Up to 16 areas this one joins, -1 for none *(inferred: the name)*. |
| 0x318 | `mColor` | `MtColor` | 4 | An editor colour *(inferred)*. |
| 0x31c | `mEpvIndexAlways` | `s32` |  | The effect provider's entry played always. |
| 0x320 | `mEpvIndexDay` | `s32` |  | Its entry by day. |
| 0x324 | `mEpvIndexNight` | `s32` |  | Its entry by night. |
| 0x328 | `mEfcColorZone` | `cResPathEx` | 8 | The effect colour zone. |
| 0x330 | `mEfcCtrlZone` | `cResPathEx` | 8 | The effect control zone. |
| 0x338 | `mIndoorZoneScr` | `cResPathEx` | 8 | The scenery's indoor zone. |
| 0x340 | `mIndoorZoneEfc` | `cResPathEx` | 8 | The effects' indoor zone. |
| 0x348 | `mLightAndFogZone` | `cResPathEx` | 8 | The light and fog zone. |
| 0x350 | `mZoneUnitCtrl` | `cResPathEx[3]` | 24 | Up to three unit control zones. |
| 0x368 | `mZoneStatus` | `cResPathEx` | 8 | The status zone. |
| 0x370 | `mComment` | `MtString` | 8 | The designer's comment. |
| 0x378 | `mVersion` | `u32` |  | The content version *(inferred: the name)*. |

#### `rStageJoint::Info::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageJoint::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rStageJoint::Param`

A class of 40 bytes (0x28); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStartX` | `f32` |  | The grid's start in X. |
| 0xc | `mStartZ` | `f32` |  | The grid's start in Z. |
| 0x10 | `mDeltaX` | `f32` |  | A cell's size in X. |
| 0x14 | `mDeltaZ` | `f32` |  | A cell's size in Z. |
| 0x18 | `mAreaNumX` | `u32` |  | How many cells across. |
| 0x1c | `mAreaNumZ` | `u32` |  | How many cells down. |
| 0x20 | `mpArea` | `s8* *` |  | Per cell, the area record it belongs to (an `s8` index), `mAreaNumX` by `mAreaNumZ`. |

#### `rStageJoint::Param::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cResPathBase` | 1 | 8 | [`cResPathBase`](../../data-classes/stage-and-map/cResPathBase.md) |
| `cResPathEx` | 0 | 8 | [`cResPathEx`](../../data-classes/stage-and-map/cResPathEx.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStageJoint`, which the export leaves out
- `uStageJointCtrl::getJointAreaList` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)
- `uStageJointCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)
- `uStageJointCtrl::setup` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)
- `uStageJointCtrl::uStageJointCtrl` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 487 records in 8 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 8 | 487 | 24 | 72 | 106 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/stage/st#/st#/scr/st#/etc/*.sja` | 8 | 487 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Color.A` |  | 487 | 1 | `255` | `255` | `255` (487) |
| `Color.B` |  | 487 | 3 | `0` | `255` | `255` (460), `0` (24), `112` (3) |
| `Color.G` |  | 487 | 5 | `0` | `255` | `255` (434), `0` (41), `125` (6) |
| `Color.R` |  | 487 | 5 | `0` | `255` | `255` (428), `0` (47), `136` (6) |
| `Comment` |  | 487 | 1 |  |  | `""` (487) |
| `EfcColorZoneResId` |  | 487 | 1 | `0` | `0` | `0` (487) |
| `EfcCtrlZoneResId` |  | 487 | 1 | `0` | `0` | `0` (487) |
| `EffSbc0` |  | 487 | 333 |  |  | `""` (45), `"scr\fd\collision\ja012_00_e00"` (3), `"scr\fd\collision\ma000_00_e00"` (3) |
| `EffSbc1` |  | 487 | 4 |  |  | `""` (484), `"scr\fd\collision\ma005_00_e01"` (1), `"scr\fd\collision\ma008_01_e00"` (1) |
| `EffSbc2` |  | 487 | 2 |  |  | `""` (486), `"scr\fd\collision\ma005_00_e02"` (1) |
| `Epv` |  | 487 | 25 |  |  | `""` (415), `"effect\epv\st\st\st0100\p_ja004_00"` (5), `"effect\epv\st\st\st0100\p_ja005_00"` (5) |
| `EpvIndexAlways` |  | 487 | 2 | `-1` | `0` | `-1` (415), `0` (72) |
| `EpvIndexDay` |  | 487 | 2 | `-1` | `1` | `-1` (415), `1` (72) |
| `EpvIndexNight` |  | 487 | 2 | `-1` | `2` | `-1` (415), `2` (72) |
| `IndoorZoneEfcResId` |  | 487 | 1 | `0` | `0` | `0` (487) |
| `IndoorZoneScrResId` |  | 487 | 1 | `0` | `0` | `0` (487) |
| `Joint` |  | 487 | 329 |  |  | `[0, 1, -1, -1, -1, -1, …]` (3), `[0, 2, -1, -1, -1, -1, …]` (3), `[0, 3, -1, -1, -1, -1, …]` (3) |
| `Light` |  | 487 | 13 |  |  | `""` (475), `"scr\fd\sdl\ja006_l00"` (1), `"scr\fd\sdl\ma000_l00"` (1) |
| `LightAndFogZoneResId` |  | 487 | 1 | `0` | `0` | `0` (487) |
| `Model` |  | 487 | 25 |  |  | `""` (453), `"scr\fd\sdl\ja000_m00"` (3), `"scr\fd\sdl\ja001_m00"` (3) |
| `NaviMesh` |  | 487 | 26 |  |  | `""` (459), `"scr\fd\etc\st0101_nav"` (4), `"scr\fd\etc\ja000_nav"` (1) |
| `PlantTree` |  | 487 | 25 |  |  | `""` (459), `"scr\st0100\etc\st0100_ja012"` (3), `"scr\st0100\etc\st0100_ma000"` (3) |
| `ScrSbc0` |  | 487 | 251 |  |  | `""` (144), `"scr\fd\collision\ja000_00_h00"` (3), `"scr\fd\collision\ja001_00_h00"` (3) |
| `ScrSbc1` |  | 487 | 8 |  |  | `""` (475), `"scr\sfd\sfd001\collision\sfd001_00_hg099"` (4), `"scr\fd\collision\ma000_01_h00"` (3) |
| `ScrSbc2` |  | 487 | 3 |  |  | `""` (484), `"scr\fd\collision\ma000_02_h00"` (2), `"scr\fd\collision\ma005_00_h02"` (1) |
| `SndInfo` |  | 487 | 27 |  |  | `""` (459), `"sound\etc\st0101\st0101_00"` (2), `"sound\etc\st0101\st0101_23"` (2) |
| `ZoneStatusResId` |  | 487 | 1 | `0` | `0` | `0` (487) |
| `ZoneUnitCtrlResId` |  | 487 | 1 |  |  | `[0, 0, 0]` (487) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `StageJointInfo` | 487 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sja`.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-stagejoint.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rCollision](../collision-and-physics/rCollision.md) | 814 paths in 8 of 8 files |
| names | [rEffectProvider](../effect/rEffectProvider.md) | 72 paths in 3 of 8 files |
| names | [rScheduler](../event-and-camera/rScheduler.md) | 56 paths in 8 of 8 files |
| names | [rNavigationMesh](rNavigationMesh.md) | 28 paths in 3 of 8 files |
| names | [rPlantTree](rPlantTree.md) | 28 paths in 3 of 8 files |
| names | [rSoundAreaInfo](../sound/rSoundAreaInfo.md) | 28 paths in 3 of 8 files |
| named by | [rStageInfo](rStageInfo.md) | 3 paths in 2 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the field `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sja` | 11,960 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0122/st0122/scr/st0122/etc/st0122.sja` | 18,240 | `stage/st0122/st0122/scr/st0122/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100` | 1,336 packed, 11,960 unpacked | `nativePC/rom/stage/st0100` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100.sja.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100.sja.json).
