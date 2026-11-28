# `cTargetCursorOffset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cTargetCursorOffset : cUIResource : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rTargetCursorOffset.h` |
| Reached from | [`rTargetCursorOffset`](../../resource-classes/gui-and-text/rTargetCursorOffset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mJointNo` | `s32` |  |  |
| 0x10 | `mOffsetFromJoint` | `MtVector3` | 16 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cTargetCursorOffset::MyDTI::newInstance` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `getDataNum` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `load` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `loadCore` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `rTargetCursorOffset::loadData` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)
- `save` (`derived/rTargetCursorOffset.save.cpp`)
- `~rTbl2` (`rTargetCursorOffset/rTargetCursorOffset.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rTargetCursorOffset`](../../resource-classes/gui-and-text/rTargetCursorOffset.md)

<!-- data-model:generated end -->
