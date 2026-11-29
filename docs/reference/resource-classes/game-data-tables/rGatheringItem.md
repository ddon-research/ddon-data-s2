---
status: reconstructed
---

# rGatheringItem

The items that can be gathered: each record pairs an item number with a gathering type *([inferred](../../glossary.md#inferred) from the member and file names)*. One file for the whole game, `game_common/param/gathering_item.gat`.

## At a glance

| | |
| --- | --- |
| Extension | `.gat` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cGatheringItem::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x3ba9e8ca` |
| [Base chain](../../glossary.md#base-chain) | `rGatheringItem : rTbl2<cGatheringItem> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rGatheringItem.h`](/recompilation/src/DD_ONLINE/prog/rGatheringItem.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cGatheringItem>::load` (0x1a92770), the default `loadCore` (0x1a92880), then `rGatheringItem::loadData` (0x67bac0) per record, 8 bytes on disk (the one file: 24 records, 200 bytes), both through `nDDOIO::readData`:

| Field | Type | Offset in `cGatheringItem` |
| --- | --- | --- |
| `mItemNo` | `u32` | 0x8 |
| `mType` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/gathering_item.gat` (200 bytes): 24 records of `cGatheringItem` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mItemNo` | `mType` |
| --- | --- |
| 58 | 1 |
| 9402 | 1 |
| 9405 | 1 |
| 9402 | 2 |
| 9405 | 2 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 48 values compared.

## Data model

Which tool opens which gathering point: [`cGatheringItem`](../../data-classes/game-data-tables/cGatheringItem.md) records pair a tool of the item list with a gathering type, the pickaxes (57, 9401, 9404), lumber knives (58, 9402, 9405) and lockpicks (9403, 9406) of the whole game.

<!-- data-model:generated begin -->
The classes `rGatheringItem` holds its data in, from the DWARF layout records: 2 types with 2 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rGatheringItem.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cGatheringItem`](../../data-classes/game-data-tables/cGatheringItem.md) | The gathering tools of the whole game. | `MtObject` | 2 |
| `rGatheringItem::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rGatheringItem`

No data members.

### Nested types

#### `rGatheringItem::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cGatheringItem` | 2 | 16 | [`cGatheringItem`](../../data-classes/game-data-tables/cGatheringItem.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cGatheringItem::MyDTI::newInstance` (`rGatheringItem/rGatheringItem.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rGatheringItem/rGatheringItem.cpp`)
- `getDataNum` (`rGatheringItem/rGatheringItem.cpp`)
- `load` (`rGatheringItem/rGatheringItem.cpp`)
- `loadCore` (`rGatheringItem/rGatheringItem.cpp`)
- `sOmManager::getGatheringItem` (`shared/sOmManager.cpp`)
- `save` (`derived/rGatheringItem.save.cpp`)
- `~rTbl2` (`rGatheringItem/rGatheringItem.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 24 records of `cGatheringItem` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 48 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 24 | 24 | 24 | 24 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.gat` | 1 | 24 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemNo` | 0x8 | 24 | 9 | `57` (Pickaxe) | `9406` (All-Purpose Lockpick) | `9404` (Artisan's Pickaxe) (6), `9401` (Enhanced Pickaxe) (4), `9405` (Artisan's Lumber Knife) (3) |
| `mType` | 0xc | 24 | 12 | `1` | `14` | `1` (3), `12` (3), `5` (3) |

Names from [`names.tsv`](../../names/names.tsv), the game's message files: `ui/gui_cmn/ui/00_message/common/item_name.gmd` (`ITEM_NAME_21`, `ITEM_NAME_76`, `ITEM_NAME_79`, `ITEM_NAME_80`, `ITEM_NAME_81`).

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/gathering_item.gat`.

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
| `nativePC/rom/game_common/param/gathering_item.gat` | 200 | `game_common/param` |
| `game_common.arc:param\gathering_item` | 88 packed, 200 unpacked | `.` |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).
