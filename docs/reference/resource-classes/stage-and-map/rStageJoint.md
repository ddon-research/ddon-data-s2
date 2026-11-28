---
status: reconstructed
---

# rStageJoint

How a large field stage is split into a grid of areas and which parts each area joins: a grid parameter (start, cell size, cell counts and an area index per cell), a list of part records and a record kept for the whole stage *([inferred](../../glossary.md#inferred) from the members of `rStageJoint::Param`, `Info` and `mPersistentInfo`)*. Only 8 field stages have one.

## At a glance

| | |
| --- | --- |
| Extension | `.sja` |
| Version | `DATA_VERSION` 19 (at 0x4, after the magic `sja\0`) |
| [DTI](../../glossary.md#dti) id | `0x5d25e20a` |
| Base chain | `rStageJoint : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageJoint.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 8 loose files; 8 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 8 of 8 files |
| Save | 8 of 8 round-trip through a derived save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rStageJoint::load` (0x6f7810, a [recorded body](../../glossary.md#body)) reads through an `MtDataReader`:

1. `u32` magic, 0x616a73 (`sja\0`), and `u32` version, 19.
2. `mParam` by `Param::load`: `mStartX`, `mStartZ`, `mDeltaX`, `mDeltaZ` (`f32`), `mAreaNumX`, `mAreaNumZ` (`u32`) and the area grid `mpArea`.
3. A `u32` count, then that many `Info` records by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`.
4. `mPersistentInfo`, one more `Info`.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.sja` (11,960 bytes): 24 records in the extractor's `ArrayInfo` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

<!-- data-model:generated begin -->
The classes `rStageJoint` holds its data in, from the DWARF layout records: 7 types with 30 fields, 5 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rStageJoint.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rStageJoint::Info` |  | `MtObject` | 22 |
| `rStageJoint::Info::MyDTI` |  | `MtDTI` | 0 |
| `rStageJoint::MyDTI` |  | `MtDTI` | 0 |
| `rStageJoint::Param` |  | `MtObject` | 7 |
| `rStageJoint::Param::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rStageJoint`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParam` | `rStageJoint::Param` | 40 |  |
| 0x98 | `mpArrayInfo` | `rStageJoint::Info*` |  |  |
| 0xa0 | `mArrayInfoNum` | `u32` |  |  |
| 0xa8 | `mPersistentInfo` | `rStageJoint::Info` | 896 |  |

### Nested types

#### `rStageJoint::Info`

A class of 896 bytes (0x380); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModel` | `MT_CHAR[64]` |  |  |
| 0x48 | `mScrSbc` | `MT_CHAR[3][64]` |  |  |
| 0x108 | `mEffSbc` | `MT_CHAR[3][64]` |  |  |
| 0x1c8 | `mLight` | `MT_CHAR[64]` |  |  |
| 0x208 | `mNaviMesh` | `MT_CHAR[64]` |  |  |
| 0x248 | `mPlantTree` | `MT_CHAR[64]` |  |  |
| 0x288 | `mEpv` | `MT_CHAR[64]` |  |  |
| 0x2c8 | `mSndInfo` | `MT_CHAR[64]` |  |  |
| 0x308 | `mJoint` | `s8[16]` |  |  |
| 0x318 | `mColor` | `MtColor` | 4 |  |
| 0x31c | `mEpvIndexAlways` | `s32` |  |  |
| 0x320 | `mEpvIndexDay` | `s32` |  |  |
| 0x324 | `mEpvIndexNight` | `s32` |  |  |
| 0x328 | `mEfcColorZone` | `cResPathEx` | 8 |  |
| 0x330 | `mEfcCtrlZone` | `cResPathEx` | 8 |  |
| 0x338 | `mIndoorZoneScr` | `cResPathEx` | 8 |  |
| 0x340 | `mIndoorZoneEfc` | `cResPathEx` | 8 |  |
| 0x348 | `mLightAndFogZone` | `cResPathEx` | 8 |  |
| 0x350 | `mZoneUnitCtrl` | `cResPathEx[3]` | 24 |  |
| 0x368 | `mZoneStatus` | `cResPathEx` | 8 |  |
| 0x370 | `mComment` | `MtString` | 8 |  |
| 0x378 | `mVersion` | `u32` |  |  |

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
| 0x8 | `mStartX` | `f32` |  |  |
| 0xc | `mStartZ` | `f32` |  |  |
| 0x10 | `mDeltaX` | `f32` |  |  |
| 0x14 | `mDeltaZ` | `f32` |  |  |
| 0x18 | `mAreaNumX` | `u32` |  |  |
| 0x1c | `mAreaNumZ` | `u32` |  |  |
| 0x20 | `mpArea` | `s8* *` |  |  |

#### `rStageJoint::Param::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cResPathBase` | 1 | 8 | [`cResPathBase`](../../data-classes/stage-and-map/cResPathBase.md) |
| `cResPathEx` | 0 | 8 | [`cResPathEx`](../../data-classes/stage-and-map/cResPathEx.md) |

### Readers

- `save` (`derived/rStageJoint.save.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
