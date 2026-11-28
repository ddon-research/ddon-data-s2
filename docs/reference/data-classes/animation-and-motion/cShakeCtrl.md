# `cShakeCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShakeCtrl : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShakeCtrl.h` |
| Reached from | [`rShakeCtrl`](../../resource-classes/animation-and-motion/rShakeCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  | The joint that shakes, 0 to 105. |
| 0xc | `mShakeRot` | `f32` |  | How far the joint turns, 0 to 60, most often 5 or 10. *(inferred: the name)* |
| 0x10 | `mShakeAxis` | `f32` |  | The turn about the shake's axis, 0 to 30. *(inferred: the name)* |
| 0x14 | `mShakeTrans` | `f32` |  | How far the joint moves, 0 to 100. *(inferred: the name)* |
| 0x18 | `mJntNoChild` | `s32` |  | The index of the record the shake passes to, or -1; 0 to 4. *(inferred: the name)* |
| 0x1c | `mChildRate` | `f32` |  | The share that passes to it, 0.1 to 2. *(inferred: the name)* |
| 0x20 | `mAxis` | `u32` |  | The axis of the shake, 0 to 5. *(inferred: the name)* |
| 0x24 | `mFlag` | `u32` |  | An option bit, set on 992 of 1,793. *(inferred: the name)* |
| 0x28 | `mIK` | `u32` |  | Bits of the IK left on during the shake, 12 or 15 (0 on 14). *(inferred: the name, as `cMotionParam::mIKFlag`)* |

## Where the code reads it

- `allocData` (`rShakeCtrl/rShakeCtrl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cShakeCtrl::MyDTI::newInstance` (`rShakeCtrl/rShakeCtrl.cpp`)
- `cpShakeCtrl::findNearestCnsShakeCtrl` (`shared/cpShakeCtrl.cpp`)
- `cpShakeCtrl::updateShakeCtrl` (`shared/cpShakeCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rShakeCtrl/rShakeCtrl.cpp`)
- `getDataNum` (`rShakeCtrl/rShakeCtrl.cpp`)
- `load` (`rShakeCtrl/rShakeCtrl.cpp`)
- `loadCore` (`rShakeCtrl/rShakeCtrl.cpp`)
- `rShakeCtrl::loadCore` (`rShakeCtrl/rShakeCtrl.cpp`)
- `rShakeCtrl::loadData` (`rShakeCtrl/rShakeCtrl.cpp`)
- `save` (`derived/rShakeCtrl.save.cpp`)
- `~rTbl2` (`rShakeCtrl/rShakeCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShakeCtrl`](../../resource-classes/animation-and-motion/rShakeCtrl.md)

<!-- data-model:generated end -->
