# `cBakeJoint`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBakeJoint : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rBakeJoint.h` |
| Reached from | [`rBakeJoint`](../../resource-classes/animation-and-motion/rBakeJoint.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBake` | `bool` |  |  |
| 0x9 | `mRefJnt` | `u8` |  |  |

## Where the code reads it

- `allocData` (`rBakeJoint/rBakeJoint.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cBakeJoint::MyDTI::newInstance` (`rBakeJoint/rBakeJoint.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rBakeJoint/rBakeJoint.cpp`)
- `getDataNum` (`rBakeJoint/rBakeJoint.cpp`)
- `load` (`rBakeJoint/rBakeJoint.cpp`)
- `loadCore` (`rBakeJoint/rBakeJoint.cpp`)
- `rBakeJoint::loadCore` (`rBakeJoint/rBakeJoint.cpp`)
- `rBakeJoint::loadData` (`rBakeJoint/rBakeJoint.cpp`)
- `save` (`derived/rBakeJoint.save.cpp`)
- `~rTbl2` (`rBakeJoint/rBakeJoint.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rBakeJoint`](../../resource-classes/animation-and-motion/rBakeJoint.md)

<!-- data-model:generated end -->
