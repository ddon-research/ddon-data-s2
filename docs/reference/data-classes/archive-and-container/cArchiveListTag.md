# `cArchiveListTag`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cArchiveListTag` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rArchiveListTag.h` |
| Held by | `rArchiveListArray::stHeader::Tag` |
| Reached from | [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpArcPath` | `const MT_CHAR*` |  | The archive's path; stored as an offset, made a pointer by the load; `sArchiveManager::getArchivePath(tag)` returns it. |
| 0x8 | `mTagId` | `u32` |  | The tag's id. *(inferred: the name)* |
| 0xc | `mGroup` | `u32` |  | The tag's group. *(inferred: the name)* |
| 0x10 | `mType` | `u32` |  | The tag's kind. *(inferred: the name)* |
| 0x14 | `mNodeNum` | `u32` |  | The number of resource nodes. *(inferred: the name)* |
| 0x18 | `mpNodeArray` | `cArchiveListNode*` |  | The tag's nodes; stored as an offset, made a pointer by the load. *(read: `rArchiveListArray::load`)* |

## Values

The reconstruction's own `load` ran over 256 files of the resource classes that hold `cArchiveListTag`; no value of `cArchiveListTag` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rArchiveListArray::load` (`recompilation/src/DD_ONLINE/prog/rArchiveListArray.cpp`)
- `rArchiveListArray::searchListNode` (`recompilation/src/DD_ONLINE/prog/rArchiveListArray.cpp`)
- `rArchiveListArray::searchListTag` (`recompilation/src/DD_ONLINE/prog/rArchiveListArray.cpp`)
- `sArchiveManager::getArchivePath` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::getTagLoadState` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcTag` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rArchiveListArray`, which the export leaves out

## Related

- The resource class: [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md)

<!-- data-model:generated end -->

## Sample

A file of [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ala/ala/00.ala.json`](/client/02030004-v2/ala/ala/00.ala.json).
