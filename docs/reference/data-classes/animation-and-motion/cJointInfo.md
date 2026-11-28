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
| 0x8 | `mJntNo` | `u16` |  | The model's joint number, 0 to 253. |
| 0xa | `mAttr` | `u16` |  | Attribute bits of the joint, 1 (1,047 records) or 3 (441). *(inferred: the name)* |
| 0xc | `mRadius` | `f32` |  | A radius around the joint, 0 to 1000 world units; 50 and 60 are the commonest. *(inferred: the name)* |
| 0x10 | `mOfsPos` | `MtVector3` | 16 | An offset from the joint. *(inferred: the name)* |
| 0x20 | `mJointInfoID` | `u16` |  | The id the game asks for the joint by, 0 to 18 in each file. *(inferred: the name)* |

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
