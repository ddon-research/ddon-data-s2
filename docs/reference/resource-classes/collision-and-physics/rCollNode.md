---
status: partial
---

# rCollNode

A table of an object's collision nodes: per node its collision geometry, a node id, an index, flags and an attribute *([inferred](../../glossary.md#inferred) from the members of `cCollNode`)*. It is not one of the 291 [roots](../../glossary.md#root): the game reaches it only through [rObjCollision](rObjCollision.md).

## At a glance

| | |
| --- | --- |
| Extension | `coll_node` (`getExt`) |
| Version | 110 (`getDataVersion`, compared by `rTbl2<T>::loadRoot`) |
| [Base chain](../../glossary.md#base-chain) | `rCollNode : rTbl2<cCollNode> : rTbl2Base : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCollNode.h`](/recompilation/src/DD_ONLINE/prog/rCollNode.h) |

## Status

!!! warning "Partial"
    Not a root: the [census](../../glossary.md#census) measured no files for it. It is documented here from [DWARF](../../glossary.md#dwarf) and its [rendered bodies](../../glossary.md#rendered-body) only.

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table, `rCollNode` has its own `loadCore`, which reads the record count and allocates `mpData`, then calls `rCollNode::loadData` per record:

1. A new [rCollGeom](rCollGeom.md) in `mpCollGeom` (any old one is released), filled by `rCollGeom::loadRoot`; the record fails when that does.
2. `mAttr`, `mNodeID` and the remaining fields of `cCollNode` (`mIndex`, `mColNodeFlag`, `mHitCollisionFlag`).

The table also carries `mUParam32[4]` and `mUParam64[2]` of its own.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rObjCollision](rObjCollision.md) | member `rObjCollision::mpCollNode` @0x78 |

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
