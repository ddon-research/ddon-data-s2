---
status: reconstructed
---

# rFurnitureItem

Which item is which piece of furniture: each record maps an item id to a layout slot and the object that is placed *([inferred](../../glossary.md#inferred) from the member and file names)*. One file, `MyRoom/param/furniture_item.fni`.

## At a glance

| | |
| --- | --- |
| Extension | `.fni` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cFurnitureItem::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x027bc061` |
| [Base chain](../../glossary.md#base-chain) | `rFurnitureItem : rTbl2<cFurnitureItem> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFurnitureItem.h`](/recompilation/src/DD_ONLINE/prog/rFurnitureItem.h) (shared with [rFurnitureGroup](rFurnitureGroup.md) and [rFurnitureLayout](rFurnitureLayout.md)) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cFurnitureItem>::load` (0x1a92120), the default `loadCore` (0x1a92230), then `rFurnitureItem::loadData` (0x67b5b0) per record, 12 bytes on disk (the one file: 90 records, 1,088 bytes), three `u32` through `nDDOIO::readData`:

| Field | Offset in `cFurnitureItem` |
| --- | --- |
| `mItemId` | 0x8 |
| `mLayoutId` | 0xc |
| `mOmId` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/param/furniture_item.fni` (1,088 bytes): 90 records of `cFurnitureItem` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mItemId` | `mLayoutId` | `mOmId` |
| --- | --- | --- |
| 11760 | 1 | 502930 |
| 13225 | 2 | 502931 |
| 13226 | 3 | 502932 |
| 13227 | 4 | 502933 |
| 13228 | 5 | 502934 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 270 values compared. `mOmId` holds the same ids as [rFurnitureData](rFurnitureData.md)'s `mOmId` in `st0211.fnd` *(inferred from the equal values)*.

## Data model

Which items are furniture: 90 [`cFurnitureItem`](../../data-classes/game-data-tables/cFurnitureItem.md) records, each an item of the item list (11760 Arisen's Desk, 13225 Mini Table, 13226 Cabinet, ...), the [slot](rFurnitureLayout.md) it fills and the object placed for it. See [My room data](../../../explanation/resources/my-room-data.md).

<!-- data-model:generated begin -->
The classes `rFurnitureItem` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFurnitureItem.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cFurnitureItem`](../../data-classes/game-data-tables/cFurnitureItem.md) | The 90 furniture items and the slots they go in. | `MtObject` | 3 |
| `rFurnitureItem::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rFurnitureItem`

No data members.

### Nested types

#### `rFurnitureItem::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cFurnitureItem` | 3 | 24 | [`cFurnitureItem`](../../data-classes/game-data-tables/cFurnitureItem.md) |

### Readers

- `cFurniture::init` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `cFurniture::setFurnitureLayout` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureItem`, which the export leaves out
- `uStageMyRoom::initFurniture` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)
- `uStageMyRoom::uStageMyRoom` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 90 records of `cFurnitureItem` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 270 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 90 | 90 | 90 | 90 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/*.fni` | 1 | 90 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemId` | 0x8 | 90 | 90 | `11760` (Arisen's Desk) | `17105` (PlayStation® Awards Trophy) | `11760` (Arisen's Desk) (1), `13225` (Mini Table) (1), `13226` (Cabinet) (1) |
| `mLayoutId` | 0xc | 90 | 34 | `1` | `38` | `17` (8), `4` (8), `14` (5) |
| `mOmId` | 0x10 | 90 | 79 | `502930` | `999999` | `999999` (12), `502930` (1), `502931` (1) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/param/furniture_item.fni`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

`mLayoutId` and `mOmId` name the ids of [rFurnitureLayout](rFurnitureLayout.md) and [rFurnitureData](rFurnitureData.md) by their names only; no edge in the graph links them.

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/param/furniture_item.fni` | 1,088 | `MyRoom/param` |
| `MyRoom.arc:param\furniture_item` | 496 packed, 1,088 unpacked | `.` |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/param/furniture_item.fni.json`](/client/02030004-v2/MyRoom/param/furniture_item.fni.json).
