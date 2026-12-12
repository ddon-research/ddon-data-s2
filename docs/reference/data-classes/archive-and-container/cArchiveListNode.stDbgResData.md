# `cArchiveListNode::stDbgResData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cArchiveListNode::stDbgResData` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rArchiveListTag.h` |
| Held by | `cArchiveListNode::mpDbgResData`, `rArchiveListArray::mpDbgResDat` |
| Reached from | [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpDTI` | `const MtDTI*` |  | The resource's class. *(inferred: the name)* |
| 0x8 | `mpPath` | `MT_CHAR*` |  | The resource's path. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 256 files of the resource classes that hold `cArchiveListNode::stDbgResData`; no value of `cArchiveListNode::stDbgResData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md)

<!-- data-model:generated end -->

## Sample

A file of [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ala/ala/00.ala.json`](/client/02030004-v2/ala/ala/00.ala.json).
