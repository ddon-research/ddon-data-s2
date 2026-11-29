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

No `cArchiveListTag` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rArchiveListArray::load` (`shared/rArchiveListArray.cpp`)
- `rArchiveListArray::searchListTag` (`shared/rArchiveListArray.cpp`)
- `sArchiveManager::getArchivePath` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcTag` (`shared/sArchiveManager.cpp`)
- `save` (`derived/rArchiveListArray.save.cpp`)

## Related

- The resource: [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md)

<!-- data-model:generated end -->
