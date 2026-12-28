---
status: reconstructed
---

# rFurnitureLayout

The furniture slots of the player's room: each slot has an id, the group it belongs to, whether its furniture can be removed, a sort number and the index of its name in a [GMD](../../glossary.md#gmd) message file *([inferred](../../glossary.md#inferred) from the member and file names)*. One file, `MyRoom/param/furniture_layout.fnl`.

## At a glance

| | |
| --- | --- |
| Extension | `.fnl` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cFurnitureLayout::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x032417b3` |
| [Base chain](../../glossary.md#base-chain) | `rFurnitureLayout : rTbl2<cFurnitureLayout> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFurnitureItem.h`](/recompilation/src/DD_ONLINE/prog/rFurnitureItem.h) (shared with [rFurnitureItem](rFurnitureItem.md)) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cFurnitureLayout>::load` (0x1a91da0), the default `loadCore` (0x1a91eb0), then `rFurnitureLayout::loadData` (0x67b0f0) per record, 14 bytes on disk (the one file: 35 records, 498 bytes), through `nDDOIO::readData`. The read order differs from the member order:

| Order | Field | Type | Offset in `cFurnitureLayout` |
| --- | --- | --- | --- |
| 1 | `mID` | `u32` | 0x8 |
| 2 | `mIsRemovable` | `bool`, one byte | 0x10 |
| 3 | `mGroupId` | `u32` | 0xc |
| 4 | `mGmdIdx` | `u32` | 0x14 |
| 5 | `mSortNo` | `u8` | 0x11 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/param/furniture_layout.fnl` (498 bytes): 35 records of `cFurnitureLayout` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mID` | `mGroupId` | `mIsRemovable` | `mSortNo` | `mGmdIdx` |
| --- | --- | --- | --- | --- |
| 1 | 1 | false | 21 | 0 |
| 2 | 1 | true | 24 | 1 |
| 3 | 1 | true | 22 | 2 |
| 4 | 1 | true | 23 | 3 |
| 5 | 1 | false | 26 | 4 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 175 values compared.

## Data model

The room's furniture slots: 35 [`cFurnitureLayout`](../../data-classes/game-data-tables/cFurnitureLayout.md) records (Table Type, Balcony, Cabinet Type, Carpet Type, ...), each in a [group](rFurnitureGroup.md), removable or fixed, with a sort number and a GMD name. Items ([rFurnitureItem](rFurnitureItem.md)) go in a slot. See [My room data](../../../explanation/resources/my-room-data.md).

<!-- data-model:generated begin -->
The classes `rFurnitureLayout` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFurnitureLayout.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cFurnitureLayout`](../../data-classes/game-data-tables/cFurnitureLayout.md) | The 35 slots of the room. | `MtObject` | 5 |
| `rFurnitureLayout::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rFurnitureLayout`

No data members.

### Nested types

#### `rFurnitureLayout::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cFurnitureLayout` | 5 | 24 | [`cFurnitureLayout`](../../data-classes/game-data-tables/cFurnitureLayout.md) |

### Readers

- `cFurniture::change` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `cFurniture::init` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `cFurnitureMenuFlow::start` (`recompilation/src/DD_ONLINE/prog/cFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureGroupListItems::init` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::add` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::getItemListIndex` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::getItemListSize` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::getItemString` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureListItems::init` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureLayout`, which the export leaves out
- `uStageMyRoom::initFurniture` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)
- `uStageMyRoom::uStageMyRoom` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 35 records of `cFurnitureLayout` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 175 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 35 | 35 | 35 | 35 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/*.fnl` | 1 | 35 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 35 | 35 | `1` | `38` | `1` (1), `10` (1), `11` (1) |
| `mGroupId` | 0xc | 35 | 9 | `1` | `11` | `2` (8), `1` (6), `4` (6) |
| `mIsRemovable` | 0x10 | 35 | 2 |  |  | `true` (26), `false` (9) |
| `mSortNo` | 0x11 | 35 | 34 | `11` | `94` | `33` (2), `11` (1), `12` (1) |
| `mGmdIdx` | 0x14 | 35 | 35 | `0` | `34` | `0` (1), `1` (1), `10` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/param/furniture_layout.fnl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

`mGroupId` names the id of [rFurnitureGroup](rFurnitureGroup.md) by its name only; no edge in the graph links them.

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/furniture_layout.fnl` | 498 | `MyRoom/param` |
| `MyRoom.arc:param\furniture_layout` | 200 packed, 498 unpacked | `.` |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/param/furniture_layout.fnl.json`](/client/02030004-v2/MyRoom/param/furniture_layout.fnl.json).
