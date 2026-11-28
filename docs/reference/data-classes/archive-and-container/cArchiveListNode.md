# `cArchiveListNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cArchiveListNode` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rArchiveListTag.h` |
| Held by | `cArchiveListTag::mpNodeArray` |
| Reached from | [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mSearchId` | `u32` |  |  |
| 0x4 | `mTagId` | `u32` |  |  |
| 0x8 | `mResId` | `u64` |  |  |
| 0x10 | `mpDbgResData` | `cArchiveListNode::stDbgResData*` |  |  |

## Where the code reads it

- `rArchiveListArray::load` (`shared/rArchiveListArray.cpp`)
- `rArchiveListArray::searchListNode` (`shared/rArchiveListArray.cpp`)
- `sArchiveManager::createRes` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::getArchiveListNodeOnTag` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcRes` (`shared/sArchiveManager.cpp`)

## Related

- The resource: [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md)

<!-- data-model:generated end -->
