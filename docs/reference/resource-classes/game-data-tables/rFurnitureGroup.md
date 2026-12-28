---
status: reconstructed
---

# rFurnitureGroup

The groups of furniture in the player's room: each group has an id, the camera used to show it, the index of its name in a [GMD](../../glossary.md#gmd) message file, and a sort number *([inferred](../../glossary.md#inferred) from the member and file names)*. One file, `MyRoom/param/furniture_group.fng`.

## At a glance

| | |
| --- | --- |
| Extension | `.fng` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cFurnitureGroup::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x7f65a700` |
| [Base chain](../../glossary.md#base-chain) | `rFurnitureGroup : rTbl2<cFurnitureGroup> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cFurnitureGroup>::load` (0x1a91a20), the default `loadCore` (0x1a91b30), then `rFurnitureGroup::loadData` (0x67aac0) per record, 13 bytes on disk (the one file: 9 records, 125 bytes), through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cFurnitureGroup` |
| --- | --- | --- |
| `mID` | `u32` | 0x8 |
| `mCameraNo` | `u32` | 0xc |
| `mGmdIdx` | `u32` | 0x10 |
| `mSortNo` | `u8` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/param/furniture_group.fng` (125 bytes): 9 records of `cFurnitureGroup` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mID` | `mCameraNo` | `mGmdIdx` | `mSortNo` |
| --- | --- | --- | --- |
| 1 | 120 | 0 | 10 |
| 2 | 121 | 1 | 20 |
| 3 | 122 | 2 | 30 |
| 4 | 123 | 3 | 40 |
| 7 | 124 | 4 | 50 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 36 values compared.

## Data model

The room's furniture menu by group: nine [`cFurnitureGroup`](../../data-classes/game-data-tables/cFurnitureGroup.md) records, Study, Kitchen, Bed, Table, Bath, Interior Decoration, Furniture, Loungewear and one more, each with the camera that shows it and its name's GMD index. Slots ([rFurnitureLayout](rFurnitureLayout.md)) belong to a group. See [My room data](../../../explanation/resources/my-room-data.md).

<!-- data-model:generated begin -->
The classes `rFurnitureGroup` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFurnitureGroup.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cFurnitureGroup`](../../data-classes/game-data-tables/cFurnitureGroup.md) | The nine furniture groups of the room's menu. | `MtObject` | 4 |
| `rFurnitureGroup::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rFurnitureGroup`

No data members.

### Nested types

#### `rFurnitureGroup::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cFurnitureGroup` | 4 | 24 | [`cFurnitureGroup`](../../data-classes/game-data-tables/cFurnitureGroup.md) |

### Readers

- `cFurnitureMenuFlow::start` (`recompilation/src/DD_ONLINE/prog/cFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureGroupListItems::getCameraNo` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureGroupListItems::getItemString` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- `nFurnitureMenuFlow::cFurnitureGroupListItems::init` (`recompilation/src/DD_ONLINE/prog/nFurnitureMenuFlow.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureGroup`, which the export leaves out
- `uStageMyRoom::initFurniture` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)
- `uStageMyRoom::uStageMyRoom` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 9 records of `cFurnitureGroup` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 36 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 9 | 9 | 9 | 9 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/*.fng` | 1 | 9 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 9 | 9 | `1` | `11` | `1` (1), `10` (1), `11` (1) |
| `mCameraNo` | 0xc | 9 | 9 | `120` | `128` | `120` (1), `121` (1), `122` (1) |
| `mGmdIdx` | 0x10 | 9 | 9 | `0` | `8` | `0` (1), `1` (1), `2` (1) |
| `mSortNo` | 0x14 | 9 | 9 | `1` | `80` | `1` (1), `10` (1), `20` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/param/furniture_group.fng`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/furniture_group.fng` | 125 | `MyRoom/param` |
| `MyRoom.arc:param\furniture_group` | 88 packed, 125 unpacked | `.` |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/param/furniture_group.fng.json`](/client/02030004-v2/MyRoom/param/furniture_group.fng.json).
