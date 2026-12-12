---
status: partial
---

# rCollIndex

A table that maps an object's collision entries to their collision nodes and attack data, with a link id *([inferred](../../glossary.md#inferred) from the members `mNode`, `mAttack`, `mLinkID` and `mLinkTop` of `cCollIndex`)*. It is not one of the 291 [roots](../../glossary.md#root): the game reaches it only through [rObjCollision](rObjCollision.md).

## At a glance

| | |
| --- | --- |
| Extension | `coll_idx` (`getExt`) |
| Version | 110 (`getDataVersion`, compared by `rTbl2<T>::loadRoot`) |
| [Base chain](../../glossary.md#base-chain) | `rCollIndex : rTbl2<cCollIndex> : rTbl2Base : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCollIndex.h`](/recompilation/src/DD_ONLINE/prog/rCollIndex.h) |

## Status

!!! warning "Partial"
    Not a root: the [census](../../glossary.md#census) measured no files for it. It is documented here from [DWARF](../../glossary.md#dwarf) and its [rendered body](../../glossary.md#rendered-body) only.

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through the shared `rTbl2<cCollIndex>` machinery, which calls `rCollIndex::loadData` once per record: `mNode`, `mAttack`, `mLinkID` (`s16` each), then `mLinkTop` as a `u8` that is true when it is not zero. A new `cCollIndex` starts with `mNode` and `mAttack` at -1.

### The record

Offsets, types and sizes are [DWARF](../../glossary.md#dwarf)'s; the file holds the four members in the order the table lists them, 7 bytes per record.

#### `cCollIndex`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNode` | `s16` |  | A collision node's index; -1 in a new record. *(inferred: the name)* |
| 0xa | `mAttack` | `s16` |  | An attack parameter's index; -1 in a new record. *(inferred: the name)* |
| 0xc | `mLinkID` | `s16` |  | A link id. *(inferred: the name)* |
| 0xe | `mLinkTop` | `bool` |  | Read as a `u8`, true when not zero. *(inferred: the name)* |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rObjCollision](rObjCollision.md) | member `rObjCollision::mpCollIndex` @0x70 |

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
