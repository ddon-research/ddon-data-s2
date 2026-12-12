---
status: reconstructed
---

# rMapSpotData

The spots a [stage](../../glossary.md#stage)'s map screen labels: each a position with a message id, a floor and a group, and whether the floor is checked *([inferred](../../glossary.md#inferred) from the members of `rMapSpotData::Data`)*. One file per stage, in `scr/msd`.

## At a glance

| | |
| --- | --- |
| Extension | `.msd` |
| Version | `DATA_VERSION` 0 (`u32` at 0x4, after the magic `msd\0`) |
| [DTI](../../glossary.md#dti) id | `0x71b58247` |
| [Base chain](../../glossary.md#base-chain) | `rMapSpotData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rMapSpotData.h`](/recompilation/src/DD_ONLINE/prog/rMapSpotData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 13 loose files; 13 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 13 of 13 files |
| Save | derived 13 of 13 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rMapSpotData::load` (0x6a4180, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x64736d (`msd\0`).
2. `u32` version, `DATA_VERSION`, 0.
3. A `u32` count, then that many `Data` records, each by `Data::load`, into `mpArray` and `mArrayNum`: `mPos`, `mMessId`, `mFloorNo`, `mGroupNo`, `mFloorCheck`. `DISABLE_NO`, -9999, marks an unused floor or group *(inferred from the name)*.

The game cannot write these files: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/scr/msd/st0200/scr/msd/st0200.msd` (212 bytes): 8 records of `rMapSpotData::Data` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mPos` † | `mMessId` | `mFloorNo` | `mGroupNo` | `mFloorCheck` |
| --- | --- | --- | --- | --- |
| {X: -6300, Y: 12398.2, Z: -4600} | 534 | -9999 | -9999 | false |
| {X: 1500, Y: 12398.2, Z: 5000} | 535 | -9999 | -9999 | false |
| {X: 1500, Y: 12398.2, Z: -7000} | 536 | -9999 | -9999 | false |
| {X: 2550, Y: 12398.2, Z: 3} | 537 | -9999 | -9999 | false |
| {X: -120, Y: 12398.2, Z: -13900} | 538 | -9999 | -9999 | false |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 32 values compared.

## Data model

Map spot data lists the named spots on a stage's map: a position, the message that names it and a floor. 35 spots over 13 stages; the floor and group numbers are always -9999 (none) in this client. [rMapSpotStageList](rMapSpotStageList.md) lists the stages that have such a file.

<!-- data-model:generated begin -->
The classes `rMapSpotData` holds its data in: 3 types with 5 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMapSpotData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rMapSpotData::Data` | A spot marked on a stage's map. | `MtObject` | 5 |
| `rMapSpotData::Data::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rMapSpotData::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rMapSpotData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rMapSpotData::Data*` |  | The spots, 35 over 13 files. |
| 0x78 | `mArrayNum` | `u32` |  | Their count. |

### Nested types

#### `rMapSpotData::Data`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 | The spot's position, in world units. |
| 0x20 | `mMessId` | `u32` |  | Its name, a message number, 456 to 966, each once *(inferred: the name)*. |
| 0x24 | `mFloorNo` | `s32` |  | The floor it is on; always -9999 (none). |
| 0x28 | `mGroupNo` | `s32` |  | A group number; always -9999 (none). |
| 0x2c | `mFloorCheck` | `bool` |  | Whether its floor is tested; true in 21 *(inferred: the name)*. |

#### `rMapSpotData::Data::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rMapSpotData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMapSpotData`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 35 records of `rMapSpotData::Data` in 13 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 140 values compared in 13 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 13 | 35 | 1 | 1 | 8 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/scr/msd/st#/scr/msd/*.msd` | 13 | 35 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMessId` | 0x20 | 35 | 35 | `456` | `966` | `456` (1), `459` (1), `480` (1) |
| `mFloorNo` | 0x24 | 35 | 1 | `-9999` | `-9999` | `-9999` (35) |
| `mGroupNo` | 0x28 | 35 | 1 | `-9999` | `-9999` | `-9999` (35) |
| `mFloorCheck` | 0x2c | 35 | 2 |  |  | `true` (21), `false` (14) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/scr/msd/st0200/scr/msd/st0200.msd`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `scr/msd/st*.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/scr/msd/st0200/scr/msd/st0200.msd` | 212 | `scr/msd/st0200/scr/msd` |
| `nativePC/rom/scr/msd/st0412/scr/msd/st0412.msd` | 37 | `scr/msd/st0412/scr/msd` |
| `scr/msd/st0200.arc:scr\msd\st0200` | 120 packed, 212 unpacked | `nativePC/rom/scr/msd` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/scr/msd/st0200/scr/msd/st0200.msd.json`](/client/02030004-v2/scr/msd/st0200/scr/msd/st0200.msd.json).
