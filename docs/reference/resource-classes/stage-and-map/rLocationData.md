---
status: reconstructed
---

# rLocationData

A stage's named locations: each a position with a radius, angle and range, a message number, a type, a warp point and whether it is a safe zone *([inferred](../../glossary.md#inferred) from the members of `rLocationData::Data`)*. One file per stage, held by its [rStageInfo](../stage-and-map/rStageInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.lcd` |
| Version | `DATA_VERSION` 16 (`u32` at 0x4, after the magic `lcd\0`) |
| [DTI](../../glossary.md#dti) id | `0x68bfa317` |
| Base chain | `rLocationData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLocationData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 33 loose files; 33 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 33 of 33 files |
| Save | 33 of 33 round-trip through a derived save (the load inverted) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rLocationData::load` (0x69fcb0, a [recorded body](../../glossary.md#body)) reads through an `MtDataReader`:

1. `u32` magic, 0x64636c (`lcd\0`).
2. `u32` version, 16.
3. A `u32` count, then that many `Data` records, each by `Data::load`, into `mpArray` and `mArrayNum`. A record holds `mPos`, `mRadius`, `mAngle`, `mRange`, `mMessageNo`, `mType`, `mWarpPointId`, `mSafeZone` and `mVersion`.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.lcd` (2,949 bytes): 89 records of `rLocationData::Data` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mPos` † | {X: -120083, Y: 2654.33, Z: -85421.1} | {X: -111819, Y: 4056.76, Z: -60776.9} | {X: -86905.1, Y: 4682.36, Z: -55375.1} | {X: -229493, Y: 2519.3, Z: -51228.4} | {X: -207025, Y: 1947.66, Z: -77436.4} |
| `mRadius` | 50000 | 7000 | 3000 | 64500 | 5800 |
| `mAngle` | -147.08841 | -95.224815 | 23.442015 | 4.572378 | -49.475143 |
| `mRange` | 360 | 320 | 360 | 360 | 360 |
| `mMessageNo` | 460 | 451 | 519 | 461 | 452 |
| `mType` | 1 | 1 | 0 | 1 | 1 |
| `mWarpPointId` | 0 | 2 | 0 | 0 | 3 |
| `mSafeZone` | false | true | false | false | true |

The first 8 of 9 members. † ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 623 values compared.

## Data model

<!-- data-model:generated begin -->
The classes `rLocationData` holds its data in, from the DWARF layout records: 3 types with 9 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rLocationData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rLocationData::Data` |  | `MtObject` | 9 |
| `rLocationData::Data::MyDTI` |  | `MtDTI` | 0 |
| `rLocationData::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rLocationData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rLocationData::Data*` |  |  |
| 0x78 | `mArrayNum` | `u32` |  |  |

### Nested types

#### `rLocationData::Data`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 |  |
| 0x20 | `mRadius` | `f32` |  |  |
| 0x24 | `mAngle` | `f32` |  |  |
| 0x28 | `mRange` | `f32` |  |  |
| 0x2c | `mMessageNo` | `u16` |  |  |
| 0x2e | `mType` | `u16` |  |  |
| 0x30 | `mWarpPointId` | `u32` |  |  |
| 0x34 | `mSafeZone` | `bool` |  |  |
| 0x38 | `mVersion` | `u32` |  |  |

#### `rLocationData::Data::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rLocationData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `save` (`derived/rLocationData.save.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprLocation`, a `res_ptr<rLocationData>`; 6 paths in 3 of 24 sampled files; inner resource (33 loaded on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.lcd` | 2,949 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0407/st0407/scr/st0407/etc/st0407.lcd` | 111 | `stage/st0407/st0407/scr/st0407/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100` | 1,952 packed, 2,949 unpacked | `nativePC/rom/stage/st0100` |
