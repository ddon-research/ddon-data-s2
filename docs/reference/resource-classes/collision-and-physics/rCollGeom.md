---
status: partial
---

# rCollGeom

The collision shapes of one collision node: per shape its kind, options, priority and layer, the joints it follows, a radius, two angle ranges, two offsets and an extent *([inferred](../../glossary.md#inferred) from the members of `cCollGeom`)*. It is not one of the 291 [roots](../../glossary.md#root): the game reaches it only through [rCollNode](rCollNode.md), inside the `.col` files of [rObjCollision](rObjCollision.md).

## At a glance

| | |
| --- | --- |
| Extension | `coll_geom` (`getExt`) |
| Version | 110 (`getDataVersion`, compared by `rTbl2<T>::loadRoot`) |
| [Base chain](../../glossary.md#base-chain) | `rCollGeom : rTbl2<cCollGeom> : rTbl2Base : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCollGeom.h`](/recompilation/src/DD_ONLINE/prog/rCollGeom.h) |

## Status

!!! warning "Partial"
    Not a root: the [census](../../glossary.md#census) measured no files for it. It is documented here from [DWARF](../../glossary.md#dwarf) and the reconstruction's load only.

## Inner workings

Each `cCollNode` record of an [rCollNode](rCollNode.md) table starts with one of these tables: `rCollNode::loadData` creates a new `rCollGeom` in `mpCollGeom` and calls its `loadRoot` on the same stream, so the table's own version and count sit inside the node's record. The [rTbl2](../../formats/rtbl2.md) table loads through the shared `rTbl2<cCollGeom>` machinery, which calls `rCollGeom::loadData` once per record. It reads the members in the order the table below lists them, which is also their order in memory: six bytes (`mShape` to `mDmy0`), five 16-bit values (`mIndex` to `mRangeCheckBaseJnt`), `mRadius`, the two angle ranges as four floats (`mAngle0.x`, `mAngle0.y`, `mAngle1.x`, `mAngle1.y`), the three vectors `mOffset0`, `mOffset1` and `mExtent`, and last `mIsUseData`.

### The record

Offsets, types and sizes are [DWARF](../../glossary.md#dwarf)'s.

#### `cCollGeom`

A class of 112 bytes (0x70); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShape` | `u8` |  | The kind of shape. *(inferred: the name)* |
| 0x9 | `mOption` | `u8` |  | Option bits. *(inferred: the name)* |
| 0xa | `mScaleOption` | `u8` |  | How the shape follows the owner's scale. *(inferred: the name)* |
| 0xb | `mPriority` | `u8` |  | The shape's priority. *(inferred: the name)* |
| 0xc | `mLayer` | `u8` |  | The collision layer. *(inferred: the name)* |
| 0xd | `mDmy0` | `u8` |  | A spare byte, read like the others. *(inferred: the name)* |
| 0xe | `mIndex` | `u16` |  | The shape's index. *(inferred: the name)* |
| 0x10 | `mJnt0` | `s16` |  | The first joint the shape follows. *(inferred: the name)* |
| 0x12 | `mJnt1` | `s16` |  | The second joint, for a shape between two joints. *(inferred: the name)* |
| 0x14 | `mRegionNo` | `u16` |  | The body region the shape belongs to. *(inferred: the name)* |
| 0x16 | `mRangeCheckBaseJnt` | `s16` |  | The joint a range check measures from. *(inferred: the name)* |
| 0x18 | `mRadius` | `f32` |  | The shape's radius. *(inferred: the name)* |
| 0x20 | `mAngle0` | `MtVector2` |  | A first angle range, read as two floats. *(inferred: the name)* |
| 0x28 | `mAngle1` | `MtVector2` |  | A second angle range, read as two floats. *(inferred: the name)* |
| 0x30 | `mOffset0` | `MtVector3` |  | The offset from the first joint. *(inferred: the name)* |
| 0x40 | `mOffset1` | `MtVector3` |  | The offset from the second joint. *(inferred: the name)* |
| 0x50 | `mExtent` | `MtVector3` |  | The shape's extent on each axis. *(inferred: the name)* |
| 0x60 | `mIsUseData` | `bool` |  | Whether the shape is in use. *(inferred: the name)* |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rCollNode](rCollNode.md) | member `cCollNode::mpCollGeom`, created in `rCollNode::loadData` |

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
