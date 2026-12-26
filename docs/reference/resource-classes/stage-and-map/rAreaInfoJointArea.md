---
status: reconstructed
---

# rAreaInfoJointArea

A table that pairs a joint-area id with an area id: which area each joint area belongs to *([inferred](../../glossary.md#inferred) from the member names `mMAJAId` and `mAreaId`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.arj` |
| Version | 2 (`u32` at 0x4, after the magic `ARJ\0`) |
| [DTI](../../glossary.md#dti) id | `0x61f41287` |
| [Base chain](../../glossary.md#base-chain) | `rAreaInfoJointArea : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAreaInfoJointArea.h`](/recompilation/src/DD_ONLINE/prog/rAreaInfoJointArea.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rAreaInfoJointArea::load` (0x644770) reads through an `MtDataReader`:

1. `u32` magic, 0x4A5241 (`ARJ\0`).
2. `u32` version, 2.
3. `mAreaInfoJointArea`, an `MtTypedArray<cAreaInfoJointArea>`, through `nDDOIO::readMtArray`: a `u32` count, then two `u32` per entry.

`rAreaInfoJointArea::save` (0x644670, an [approximate body](../../glossary.md#approximate-body)) writes each entry's `mAreaId` (offset 0xc) before its `mMAJAId` (offset 0x8), so that is the order of the two fields in a file.

## Sample values

`nativePC/rom/game_common/scr/area_ja_list.arj` (204 bytes): 24 records in the extractor's `AreaInfoJointAreaList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaId` | `Majaid` | `AreaName` |
| --- | --- | --- |
| 0 | 1 | "" |
| 11 | 1 | {En: "Eastern Zandora", Jp: "Eastern Zandora"} |
| 23 | 1 | "" |
| 12 | 1 | {En: "Mergoda Ruins", Jp: "Mergoda Ruins"} |
| 1 | 2 | {En: "Hidell Plains", Jp: "Hidell Plains"} |

## Data model

Area info joint area pairs a joint-area id with an area. The names show this much; what a joint area is in the game is not established here.

<!-- data-model:generated begin -->
The classes `rAreaInfoJointArea` holds its data in: 3 types with 2 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAreaInfoJointArea.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rAreaInfoJointArea::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rAreaInfoJointArea::cAreaInfoJointArea` | An area joined to a master-area id. | `MtObject` | 2 |
| `rAreaInfoJointArea::cAreaInfoJointArea::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rAreaInfoJointArea`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mAreaInfoJointArea` | `MtTypedArray<rAreaInfoJointArea::cAreaInfoJointArea>` | 32 | The pairs. |

### Nested types

#### `rAreaInfoJointArea::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rAreaInfoJointArea::cAreaInfoJointArea`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMAJAId` | `u32` |  | A joint-area id *(inferred: Master Area Joint Area, from the area-master tables beside it; a lead)*. |
| 0xc | `mAreaId` | `u32` |  | The area *(inferred: the name)*. |

#### `rAreaInfoJointArea::cAreaInfoJointArea::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sGame::createAreaInfoResource` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 24 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 24 | 24 | 24 | 24 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/*.arj` | 1 | 24 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AreaId` |  | 24 | 24 | `0` | `23` | `0` (1), `1` (1), `10` (1) |
| `Majaid` |  | 24 | 11 | `1` | `11` | `1` (4), `3` (3), `4` (3) |
| `AreaName.En` |  | 17 | 17 |  |  | `"Betland Plains"` (1), `"Bloodbane Isle"` (1), `"Breya Coast"` (1) |
| `AreaName.Jp` |  | 17 | 17 |  |  | `"Betland Plains"` (1), `"Bloodbane Isle"` (1), `"Breya Coast"` (1) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AreaInfoJointArea` | 24 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/scr/area_ja_list.arj`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/area_ja_list.arj` | 204 | `game_common/scr` |
| `game_common.arc:scr\area_ja_list` | 88 packed, 204 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/scr/area_ja_list.arj.json`](/client/02030004-v2/game_common/scr/area_ja_list.arj.json).
