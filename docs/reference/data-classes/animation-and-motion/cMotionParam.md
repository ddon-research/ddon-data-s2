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
| 0x8 | `mInterFrame` | `f32` |  | The frames of the blend into the motion, or -1 for the default (299,655 of the 302,847 records); 0 to 20 otherwise. *(inferred: the name)* |
| 0xc | `mIsContinue` | `bool` |  | Whether the motion continues from the one before instead of restarting; true on 16,300 records. *(inferred: the name)* |
| 0x10 | `mIKFlag` | `u32` |  | Bits of which IK the motion uses: 4 on nearly every record, 12 on 1,999. *(inferred: the name)* |
| 0x14 | `mIKFlagFSM` | `u32` |  | The same bits when a script plays the motion; 4 on nearly every record. *(inferred: the name)* |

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
