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
| Header | `recompilation/src/DD_ONLINE/prog/rArchiveListArray.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 256 loose files; 256 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent |
| Load | 256 of 256 files, after translation |
| Save | 256 of 256 [round-trip](../../glossary.md#round-trip) through a derived save |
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
The classes `rArchiveListArray` holds its data in, from the DWARF layout records: 5 types with 18 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `sArchiveManager::createRes` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::getArchiveListNodeOnTag` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::getArchivePath` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcRes` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcTag` (`shared/sArchiveManager.cpp`)
- `save` (`derived/rArchiveListArray.save.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
