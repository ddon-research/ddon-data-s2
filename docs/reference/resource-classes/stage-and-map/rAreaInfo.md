---
status: reconstructed
---

# rAreaInfo

The list of the world's areas, each with an id and a position on the world map *([inferred](../../glossary.md#inferred) from the member names `mAreaId`, `mPosX`, `mPosY`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ari` |
| Version | 2 (`u32` at 0x4, after the magic `ARI\0`) |
| [DTI](../../glossary.md#dti) id | `0x6ff78212` |
| [Base chain](../../glossary.md#base-chain) | `rAreaInfo : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAreaInfo.h`](/recompilation/src/DD_ONLINE/prog/rAreaInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | 1 of 1 [round-trip](../../glossary.md#round-trip) through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rAreaInfo::load` (0x643e00) reads through an `MtDataReader`:

1. `u32` magic, 0x495241 (`ARI\0`); any other value fails the load.
2. `u32` version, 2.
3. `mAreaInfo`, an `MtTypedArray<rAreaInfo::cAreaInfo>`, through `nDDOIO::readMtArray`: a `u32` count, then per entry `mAreaId` (`u32`), `mPosX` and `mPosY` (`s32`).

`rAreaInfo::save` (0x643cf0, an [approximate body](../../glossary.md#approximate-body)) writes the same fields in the same order.

## Sample values

`nativePC/rom/game_common/scr/area_list.ari` (216 bytes): 17 records in the extractor's `AreaInfoList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaId` | `AreaName` | `PosX` | `PosY` |
| --- | --- | --- | --- |
| 1 | {En: "Hidell Plains", Jp: "Hidell Plains"} | -55 | -15 |
| 2 | {En: "Breya Coast", Jp: "Breya Coast"} | -85 | 10 |
| 3 | {En: "Mysree Forest", Jp: "Mysree Forest"} | -30 | 72 |
| 4 | {En: "Volden Mines", Jp: "Volden Mines"} | 80 | 80 |
| 5 | {En: "Dowe Valley", Jp: "Dowe Valley"} | 51 | 25 |

## Data model

Area info places each area on the area map: an area id and a position on the screen. The names show this much; the evidence stops there.

<!-- data-model:generated begin -->
The classes `rAreaInfo` holds its data in, from the DWARF layout records: 3 types with 3 fields, 3 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAreaInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rAreaInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rAreaInfo::cAreaInfo` | An area and its place on the area map. | `MtObject` | 3 |
| `rAreaInfo::cAreaInfo::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rAreaInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mAreaInfo` | `MtTypedArray<rAreaInfo::cAreaInfo>` | 32 | The areas. |

### Nested types

#### `rAreaInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rAreaInfo::cAreaInfo`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAreaId` | `u32` |  | The area, an `rLandInfo` area id *(inferred: the name)*. |
| 0xc | `mPosX` | `s32` |  | Its X on the map screen *(inferred: the name)*. |
| 0x10 | `mPosY` | `s32` |  | Its Y on the map screen *(inferred: the name)*. |

#### `rAreaInfo::cAreaInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `nDDOIO::readMtArray` (`rAreaInfo/rAreaInfo.cpp`)
- `sGame::getAreaIdFromIdx` (`shared/sGame.cpp`)
- `~MtTypedArray` (`rAreaInfo/rAreaInfo.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (the reconstruction's own `load`, run over the client's files, stored no record of these files): 17 records in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 17 | 17 | 17 | 17 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/*.ari` | 1 | 17 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AreaId` |  | 17 | 17 | `1` (Hidell Plains) | `17` (Kingal Canyon) | `1` (Hidell Plains) (1), `10` (Zandora Wastelands) (1), `11` (Eastern Zandora) (1) |
| `AreaName.En` |  | 17 | 17 |  |  | `"Betland Plains"` (1), `"Bloodbane Isle"` (1), `"Breya Coast"` (1) |
| `AreaName.Jp` |  | 17 | 17 |  |  | `"Betland Plains"` (1), `"Bloodbane Isle"` (1), `"Breya Coast"` (1) |
| `PosX` |  | 17 | 16 | `-85` | `80` | `-55` (2), `-10` (1), `-2` (1) |
| `PosY` |  | 17 | 17 | `-190` | `150` | `-12` (1), `-120` (1), `-15` (1) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/area_list.gmd` (`AREA_NAME_1`, `AREA_NAME_10`, `AREA_NAME_11`, `AREA_NAME_17`).

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AreaInfo` | 17 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/scr/area_list.ari`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/scr/area_list.ari` | 216 | `game_common/scr` |
| `game_common.arc:scr\area_list` | 136 packed, 216 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).
