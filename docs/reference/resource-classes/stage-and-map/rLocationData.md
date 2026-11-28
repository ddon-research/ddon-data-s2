---
status: reconstructed
---

# rLocationData

A [stage](../../glossary.md#stage)'s named locations: each a position with a radius, angle and range, a message number, a type, a warp point and whether it is a safe zone *([inferred](../../glossary.md#inferred) from the members of `rLocationData::Data`)*. One file per stage, held by its [rStageInfo](../stage-and-map/rStageInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.lcd` |
| Version | `DATA_VERSION` 16 (`u32` at 0x4, after the magic `lcd\0`) |
| [DTI](../../glossary.md#dti) id | `0x68bfa317` |
| [Base chain](../../glossary.md#base-chain) | `rLocationData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLocationData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 33 loose files; 33 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 33 of 33 files |
| Save | 33 of 33 [round-trip](../../glossary.md#round-trip) through a derived save (the load inverted) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rLocationData::load` (0x69fcb0, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x64636c (`lcd\0`).
2. `u32` version, 16.
3. A `u32` count, then that many `Data` records, each by `Data::load`, into `mpArray` and `mArrayNum`. A record holds `mPos`, `mRadius`, `mAngle`, `mRange`, `mMessageNo`, `mType`, `mWarpPointId`, `mSafeZone` and `mVersion`.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.lcd` (2,949 bytes): 89 records of `rLocationData::Data` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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

The first 8 of 9 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 623 values compared.

## Data model

Location data marks the named places of a stage: each record is a circle, optionally narrowed to a sector, that shows the place's name when a player enters it. 188 places over 33 stages; some are safe zones, and some carry a warp point. [rStageInfo](rStageInfo.md)'s `mprLocation` names the file of a stage.

<!-- data-model:generated begin -->
The classes `rLocationData` holds its data in, from the DWARF layout records: 3 types with 9 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rLocationData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rLocationData::Data` | A named place in a stage: a circle (with an angle range) that shows the place's name when entered. | `MtObject` | 9 |
| `rLocationData::Data::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rLocationData::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rLocationData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rLocationData::Data*` |  | The records, 188 over 33 files. |
| 0x78 | `mArrayNum` | `u32` |  | Their count. |

### Nested types

#### `rLocationData::Data`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | The place's centre, in world units. |
| 0x20 | `mRadius` | `f32` |  | Its radius, 350 to 90,500 (4,000 most often). |
| 0x24 | `mAngle` | `f32` |  | The direction of its sector, -180 to 180 degrees. |
| 0x28 | `mRange` | `f32` |  | The sector's width in degrees: 360 (a full circle) in 171 records, down to 55. |
| 0x2c | `mMessageNo` | `u16` |  | The place's name, a message number, 0 to 965 *(inferred: the name; the GMD it keys is not resolved here)*. |
| 0x2e | `mType` | `u16` |  | 0 (124) or 1 (64); ddon-extractor names them `TYPE_ONCE` and `TYPE_TRIGGER` (a lead). |
| 0x30 | `mWarpPointId` | `u32` |  | A warp point at the place, 0 (none, 164) to 23 *(inferred: the name)*. |
| 0x34 | `mSafeZone` | `bool` |  | The place is a safe zone; 17 records *(inferred: the name)*. |
| 0x38 | `mVersion` | `u32` |  | Always 0. |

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
