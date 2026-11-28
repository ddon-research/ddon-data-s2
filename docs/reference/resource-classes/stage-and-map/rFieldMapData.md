---
status: reconstructed
---

# rFieldMapData

The points the map screen shows for a field or a stage: each with a type, message ids, a stage, a point on the map and a position in the world, and whether the wide map shows it *([inferred](../../glossary.md#inferred) from the members of `rFieldMapData::Data` and from the files' folders, `ui/02_map` and `scr/lm`, landmarks)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fmd` |
| Version | `DATA_VERSION` 18 (`u32` at 0x4, after the magic `fmd\0`) |
| [DTI](../../glossary.md#dti) id | `0x34ff7212` |
| Base chain | `rFieldMapData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFieldMapData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 77 loose files; 77 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 77 of 77 files |
| Save | 77 of 77 round-trip through a derived save (the load inverted); the class has no save of its own |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFieldMapData::load` (0x678fd0, a [recorded body](../../glossary.md#body)) reads through an `MtDataReader`:

1. `u32` magic, 0x646d66 (`fmd\0`).
2. `u32` version, equal to `DATA_VERSION`, 18.
3. A `u32` count, then that many `Data` records, each read by `Data::load`, into `mpArrayData` and `mArrayDataNum`. A record holds `mType`, `mMessId`, `mSpotMessId`, `mID`, `mStageNo`, `mPoint` (two floats), `mWorldPos`, `mDispWideMap`, `mVersion` and `mQuestId`.

The game cannot write these files: `rFieldMapData` inherits `cResource::save`, which returns false.

## Sample values

`nativePC/rom/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd` (8,499 bytes): 207 records of `rFieldMapData::Data` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mType` | 7 | 7 | 7 | 7 | 7 |
| `mMessId` | 460 | 461 | 462 | 530 | 463 |
| `mSpotMessId` | 0 | 0 | 0 | 0 | 0 |
| `mID` | 0 | 0 | 0 | 0 | 0 |
| `mStageNo` | -1 | -1 | -1 | -1 | -1 |
| `mPoint` † | {X: 18.4617, Y: 41.0114} | {X: 7.54099, Y: 41.4917} | {X: 22.0522, Y: 33.437} | {X: 26.8317, Y: 26.47} | {X: 28.865, Y: 46.0005} |
| `mWorldPos` † | {X: -115383, Y: 3853.83, Z: -89885.7} | {X: -224590, Y: 0.007813, Z: -85082.9} | {X: -79477.8, Y: 5835.24, Z: -165630} | {X: -31683.2, Y: 14600.8, Z: -235300} | {X: -11350.2, Y: 11805.4, Z: -39994.7} |
| `mDispWideMap` | true | true | true | false | true |

The first 8 of 10 members. † ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 1,242 values compared.

## Data model

<!-- data-model:generated begin -->
The classes `rFieldMapData` holds its data in, from the DWARF layout records: 3 types with 10 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rFieldMapData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFieldMapData::Data` |  | `MtObject` | 10 |
| `rFieldMapData::Data::MyDTI` |  | `MtDTI` | 0 |
| `rFieldMapData::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rFieldMapData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayData` | `rFieldMapData::Data*` |  |  |
| 0x78 | `mArrayDataNum` | `u32` |  |  |

### Nested types

#### `rFieldMapData::Data`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  |  |
| 0xc | `mMessId` | `s32` |  |  |
| 0x10 | `mSpotMessId` | `u32` |  |  |
| 0x14 | `mID` | `u32` |  |  |
| 0x18 | `mStageNo` | `s32` |  |  |
| 0x1c | `mPoint` | `MtFloat2` | 8 |  |
| 0x30 | `mWorldPos` | `MtVector3` | 16 |  |
| 0x40 | `mDispWideMap` | `bool` |  |  |
| 0x44 | `mVersion` | `u32` |  |  |
| 0x48 | `mQuestId` | `u32` |  |  |

#### `rFieldMapData::Data::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFieldMapData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `save` (`derived/rFieldMapData.save.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `ui/02_map/map/*.arc`, `scr/lm/*.arc` and `ui/gui_cmn.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/scr/lm/landMarkField01/scr/lm/landMarkField01.fmd` | 8,499 | `scr/lm/landMarkField01/scr/lm` |
| `nativePC/rom/ui/02_map/map/field003/field003_m00_0100_0000/ui/02_map/map/field003/field003_m00_0100_0000.fmd` | 381 | `ui/02_map/map/field003/…` |
| `ui/gui_cmn.arc:scr\st0100\etc\st0100` | 2,560 packed, 4,194 unpacked | `nativePC/rom/ui` |
