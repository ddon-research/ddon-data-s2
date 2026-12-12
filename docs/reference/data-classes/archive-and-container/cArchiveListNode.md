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
| 0x0 | `mSearchId` | `u32` |  | The search id the game asks by: `sArchiveManager::createRes(tagName, searchName)` turns a name such as `RES_ID_ITEM_PARAM` into it with `convSearchId` and finds the node with `searchListNode(tag, searchId)`. |
| 0x4 | `mTagId` | `u32` |  | The tag (archive group) the node belongs to, from `convTagId` of a name such as `base`. *(read: `searchListNode`'s callers)* |
| 0x8 | `mResId` | `u64` |  | The resource's 64-bit id (its class and path, as `sResource::makeID` forms it), which `createRes` passes to `sResource::create`; 0 means none. |
| 0x10 | `mpDbgResData` | `cArchiveListNode::stDbgResData*` |  | Debug data, null after `rArchiveListArray::load`. *(read: `load`)* |

## Values

The reconstruction's own `load` ran over 256 files of the resource classes that hold `cArchiveListNode`; no value of `cArchiveListNode` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rArchiveListArray::load` (`recompilation/src/DD_ONLINE/prog/rArchiveListArray.cpp`)
- `rArchiveListArray::searchListNode` (`recompilation/src/DD_ONLINE/prog/rArchiveListArray.cpp`)
- `sArchiveManager::createRes` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::getArchiveListNodeOnTag` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::isEnableArcRes` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)

## Related

- The resource class: [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md)

<!-- data-model:generated end -->

## Sample

A file of [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ala/ala/00.ala.json`](/client/02030004-v2/ala/ala/00.ala.json).
