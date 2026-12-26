---
status: reconstructed
---

# rArchiveListArray

An index of archives and the resources in them: a list of tags, each with an archive path and an array of nodes naming resources by DTI id and path, so the game can find which [rArchive](rArchive.md) holds a resource *([inferred](../../glossary.md#inferred) from the members `Tag`, `mpArcPath`, `mpNodeArray` and the 1,527 archive paths in its files)*. 256 files, `ala/ala/00.ala` to `ff.ala`, and a launcher set.

## At a glance

| | |
| --- | --- |
| Extension | `.ala` |
| Version | `DATA_VERSION` 11 (`u32` at 0x0, before `MagicNo`) |
| [DTI](../../glossary.md#dti) id | `0x04640630` |
| [Base chain](../../glossary.md#base-chain) | `rArchiveListArray : cResource : MtObject` |
| Category | [Archive and container](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rArchiveListArray.h`](/recompilation/src/DD_ONLINE/prog/rArchiveListArray.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 256 loose files; 256 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 256 of 256 files, after translation |
| Save | derived 256 of 256 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rArchiveListArray::load` (0x642d00, a [recorded body](../../glossary.md#recorded-body)) allocates one buffer for the whole file into `mpHeader` and reads:

1. The `stHeader`: `Version` (11), `MagicNo`, `ConvHash`, `TagNum`, `TargetTagNo`.
2. The rest of the file into `Tag[]`. For each of the `TagNum` tags, the stored offsets `mpNodeArray` and `mpArcPath` become pointers into the buffer, and each node's `mpDbgResData` is cleared.

The game cannot write these files; the derived save is written by hand.

## Sample values

`nativePC/rom/ala/ala/00.ala` (17,422 bytes): 123 records in the extractor's `Tag` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `ArcPath` | `ArcPathPointer` | `Group` | `NodeArray` | `NodeArrayPointer` | `NodeNum` | `TagId` | `Type` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| "om\om502508" | 14560 | 0 | [3 entries] | 2968 | 3 | 52889600 | 0 |
| "stage\st0123\lot\st0123_16m19n" | 14572 | 0 | [6 entries] | 3040 | 6 | 144075904 | 0 |
| "event\st0572\st0572ev000" | 14603 | 0 | [12 entries] | 3184 | 12 | 151132928 | 0 |
| "om\om502300" | 14628 | 0 | [1 entries] | 3472 | 1 | 158465152 | 0 |
| "ui\02_map\map\rm002\rm002_m02_0101_0000" | 14640 | 0 | [1 entries] | 3496 | 1 | 316216704 | 0 |

## Data model

An index of archives: tags (archive groups), each with the archive's path and its nodes, each node a resource by its 64-bit id and a search id. The load turns the stored offsets into pointers. [Archives](../../../explanation/resources/archives.md) explains the role.

<!-- data-model:generated begin -->
The classes `rArchiveListArray` holds its data in: 5 types with 18 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rArchiveListArray.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rArchiveListArray::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rArchiveListArray`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rArchiveListArray::stHeader*` |  | The whole file as one block: the header, then the tags, their nodes and paths. *(read: `load`)* |
| 0x78 | `mpDbgResDat` | `cArchiveListNode::stDbgResData*` |  | Debug data per resource, cleared by the load. *(read: `load`)* |

### Nested types

#### `rArchiveListArray::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rArchiveListArray::stHeader`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Version` | `u32` |  | 11. *(read: `load`)* |
| 0x4 | `MagicNo` | `u32` |  | The file's magic. *(inferred: the name)* |
| 0x8 | `ConvHash` | `u32` |  | A hash of the conversion that wrote the file. *(inferred: the name)* |
| 0xc | `TagNum` | `u16` |  | The number of tags (archive groups). *(read: `load`)* |
| 0xe | `TargetTagNo` | `u16` |  | The tag the list is for. *(inferred: the name)* |
| 0x10 | `Tag` | `cArchiveListTag[1]` | 32 | The `TagNum` tags; the load turns their stored offsets into pointers. *(read: `load`)* |

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cArchiveListNode` | 4 | 24 | [`cArchiveListNode`](../../data-classes/archive-and-container/cArchiveListNode.md) |
| `cArchiveListNode::stDbgResData` | 2 | 16 | [`cArchiveListNode::stDbgResData`](../../data-classes/archive-and-container/cArchiveListNode.stDbgResData.md) |
| `cArchiveListTag` | 6 | 32 | [`cArchiveListTag`](../../data-classes/archive-and-container/cArchiveListTag.md) |

### Readers

- `sArchiveManager::createRes` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::getArchiveListNodeOnTag` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::getArchivePath` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::getTagLoadState` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcRes` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcTag` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::loadAlaFile` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rArchiveListArray`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 17,723 records in 256 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 256 | 17,723 | 0 | 120 | 162 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ala/ala/*.ala` | 128 | 17,717 |
| `nativePC/rom/launcher/ala/ala_launcher/*.ala` | 128 | 6 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ArcPath` |  | 17,723 | over 10,000 |  |  | `"ui\news\situation\news_event_sub_01_1001…"` (12), `"ui\00_message\loading\loading_message_00…"` (10), `"ui\00_message\loading\loading_message_01…"` (9) |
| `ArcPathPointer` |  | 17,723 | 8,623 | `64` | `28416` | `18785` (11), `18096` (10), `18223` (10) |
| `Group` |  | 17,723 | 1 | `0` | `0` | `0` (17,723) |
| `NodeArray[].DbgResDataNum` |  | 78,876 | 1 | `0` | `0` | `0` (78,876) |
| `NodeArray[].DbgResDataPointer` |  | 78,876 | 1 | `0` | `0` | `0` (78,876) |
| `NodeArray[].PathCRC` |  | 78,876 | over 10,000 | `0` | `4294887093` | `1526045931` (201), `3286605395` (185), `2427246878` (164) |
| `NodeArray[].ResId` |  | 78,876 | over 10,000 | `0` | `9211996073981309830` | `8324073804676832851` (185), `2602902374074328542` (148), `3855102070766992794` (132) |
| `NodeArray[].ResIdType` |  | 78,876 | 277 |  |  | `"rLayout"` (13,928), `"rGUIMessage"` (6,918), `"rMsgSet"` (4,738) |
| `NodeArray[].SearchId` |  | 78,876 | 6,202 | `371492` | `4294967295` | `2376010222` (4,815), `2433781432` (4,260), `1818001298` (3,490) |
| `NodeArray[].TagId` |  | 78,876 | 677 | `0` | `4292327926` | `0` (76,765), `3565935934` (185), `372725732` (55) |
| `NodeArrayPointer` |  | 17,723 | 864 | `40` | `24928` | `4192` (43), `13048` (41), `13840` (41) |
| `NodeNum` |  | 17,723 | 86 | `0` | `262` | `1` (5,536), `2` (5,395), `3` (1,630) |
| `TagId` |  | 17,723 | over 10,000 | `564832` | `4294923451` | `3129132169` (2), `1000200331` (1), `1000234682` (1) |
| `Type` |  | 17,723 | 1 | `0` | `0` | `0` (17,723) |
| `NodeArray` |  | 26 | 1 |  |  | `[]` (26) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `ArchiveListNode` | 78,876 |
| `ArchiveListTag` | 17,723 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ala/ala/00.ala`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rArchive](rArchive.md) | 1,527 paths and 159 DTI ids in 12 of 24 sampled files |
| names | 104 more classes | DTI ids, such as [rLayout](../stage-and-map/rLayout.md) 1,313, [rModel](../model-and-mesh/rModel.md) 407, [rTexture](../texture-and-material/rTexture.md) 402 (with 132 paths), [rCollision](../collision-and-physics/rCollision.md) 276 |
| named by | [rLanguageResIDConverter](rLanguageResIDConverter.md) | 128 DTI ids in its one file |
| held by | [rArchive](rArchive.md) | `ala.arc`, `launcher/ala.arc` |

## Layout differences

`cArchiveListTag::mpNodeArray` and `mpArcPath` are offsets in pointer-sized slots: 4 bytes in the PC files, 8 in the PS4 layout. The host widens the records with `pc32` before the PS4 load reads them ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ala/ala/00.ala` | 17,422 | `ala/ala` |
| `nativePC/rom/launcher/ala/ala_launcher/2a.ala` | 16 | `launcher/ala/ala_launcher` |
| `ala.arc:ala\00` | 6,448 packed, 17,422 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ala/ala/00.ala.json`](/client/02030004-v2/ala/ala/00.ala.json).
