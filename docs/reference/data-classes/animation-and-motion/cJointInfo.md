# `cJointInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJointInfo : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJointInfo.h` |
| Reached from | [`rJointInfo`](../../resource-classes/animation-and-motion/rJointInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `u16` |  |  |
| 0xa | `mAttr` | `u16` |  |  |
| 0xc | `mRadius` | `f32` |  |  |
| 0x10 | `mOfsPos` | `MtVector3` | 16 |  |
| 0x20 | `mJointInfoID` | `u16` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cJointInfo::MyDTI::newInstance` (`shared/rJointInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rJointInfo.cpp`)
- `getDataNum` (`shared/rJointInfo.cpp`)
- `load` (`shared/rJointInfo.cpp`)
- `loadCore` (`shared/rJointInfo.cpp`)
- `rJointInfo::loadData` (`shared/rJointInfo.cpp`)
- `save` (`derived/rJointInfo.save.cpp`)
- `~rTbl2` (`shared/rJointInfo.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rJointInfo`](../../resource-classes/animation-and-motion/rJointInfo.md)

<!-- data-model:generated end -->
