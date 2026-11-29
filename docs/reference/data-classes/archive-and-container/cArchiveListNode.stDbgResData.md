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

No `cArchiveListNode::stDbgResData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rArchiveListArray`](../../resource-classes/archive-and-container/rArchiveListArray.md)

<!-- data-model:generated end -->
