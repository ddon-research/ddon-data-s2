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
| 0x0 | `mpArcPath` | `const MT_CHAR*` |  |  |
| 0x8 | `mTagId` | `u32` |  |  |
| 0xc | `mGroup` | `u32` |  |  |
| 0x10 | `mType` | `u32` |  |  |
| 0x14 | `mNodeNum` | `u32` |  |  |
| 0x18 | `mpNodeArray` | `cArchiveListNode*` |  |  |

## Where the code reads it

- `rArchiveListArray::load` (`shared/rArchiveListArray.cpp`)
- `rArchiveListArray::searchListTag` (`shared/rArchiveListArray.cpp`)
- `sArchiveManager::getArchivePath` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcTag` (`shared/sArchiveManager.cpp`)
- `save` (`derived/rArchiveListArray.save.cpp`)

## Related

- The resource: [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md)

<!-- data-model:generated end -->
