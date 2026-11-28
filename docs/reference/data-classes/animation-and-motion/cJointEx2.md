# `cJointEx2`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJointEx2 : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJointEx2.h` |
| Reached from | [`rJointEx2`](../../resource-classes/animation-and-motion/rJointEx2.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `u8` |  |  |
| 0x9 | `mRefJntNo` | `u8` |  |  |
| 0xa | `mAxis` | `u8` |  |  |
| 0xb | `mLimitAxis` | `u8` |  |  |
| 0xc | `mRate` | `f32` |  |  |
| 0x10 | `mTwistRate` | `f32` |  |  |
| 0x20 | `mRotAdd` | `MtVector3` | 16 |  |
| 0x30 | `mLimitMin` | `f32` |  |  |
| 0x34 | `mLimitMax` | `f32` |  |  |

## Where the code reads it

- `allocData` (`rJointEx2/rJointEx2.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cJointEx2::MyDTI::newInstance` (`rJointEx2/rJointEx2.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rJointEx2/rJointEx2.cpp`)
- `getDataNum` (`rJointEx2/rJointEx2.cpp`)
- `load` (`rJointEx2/rJointEx2.cpp`)
- `loadCore` (`rJointEx2/rJointEx2.cpp`)
- `rJointEx2::loadCore` (`rJointEx2/rJointEx2.cpp`)
- `rJointEx2::loadData` (`rJointEx2/rJointEx2.cpp`)
- `save` (`derived/rJointEx2.save.cpp`)
- `~rTbl2` (`rJointEx2/rJointEx2.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rJointEx2`](../../resource-classes/animation-and-motion/rJointEx2.md)

<!-- data-model:generated end -->
