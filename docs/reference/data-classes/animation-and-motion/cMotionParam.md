# `cMotionParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMotionParam : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMotionParam.h` |
| Reached from | [`rMotionParam`](../../resource-classes/animation-and-motion/rMotionParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mInterFrame` | `f32` |  |  |
| 0xc | `mIsContinue` | `bool` |  |  |
| 0x10 | `mIKFlag` | `u32` |  |  |
| 0x14 | `mIKFlagFSM` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cMotionParam::MyDTI::newInstance` (`shared/rMotionParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rMotionParam.cpp`)
- `getDataNum` (`shared/rMotionParam.cpp`)
- `load` (`shared/rMotionParam.cpp`)
- `loadCore` (`shared/rMotionParam.cpp`)
- `rMotionParam::loadData` (`shared/rMotionParam.cpp`)
- `save` (`derived/rMotionParam.save.cpp`)
- `uHuman::callbackPreSetMotion` (`shared/uHuman.cpp`)
- `~rTbl2` (`shared/rMotionParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rMotionParam`](../../resource-classes/animation-and-motion/rMotionParam.md)

<!-- data-model:generated end -->
