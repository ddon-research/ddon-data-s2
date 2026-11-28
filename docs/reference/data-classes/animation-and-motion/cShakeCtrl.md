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
| 0x8 | `mJntNo` | `s32` |  |  |
| 0xc | `mShakeRot` | `f32` |  |  |
| 0x10 | `mShakeAxis` | `f32` |  |  |
| 0x14 | `mShakeTrans` | `f32` |  |  |
| 0x18 | `mJntNoChild` | `s32` |  |  |
| 0x1c | `mChildRate` | `f32` |  |  |
| 0x20 | `mAxis` | `u32` |  |  |
| 0x24 | `mFlag` | `u32` |  |  |
| 0x28 | `mIK` | `u32` |  |  |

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
