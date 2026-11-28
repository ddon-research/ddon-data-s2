# `cHeadCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHeadCtrl : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHeadCtrl.h` |
| Reached from | [`rHeadCtrl`](../../resource-classes/animation-and-motion/rHeadCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  | The joint number of the neck or head joint, 1 to 130; 4 and 2 are the commonest. |
| 0xc | `mAngleBlend` | `f32` |  | The joint's share of the sideways turn, 0 to 1. *(inferred: the name)* |
| 0x10 | `mAngleLimit` | `MtVector2` | 8 | The joint's sideways limits. *(inferred: the name)* |
| 0x18 | `mLocal` | `bool` |  | Whether the turn is in the joint's own frame; true on 120 of 782. *(inferred: the name)* |
| 0x1c | `mLocalAxis` | `u32` |  | The joint's axis for that turn, 1 on 726 joints and 5 on 56. *(inferred: the name)* |
| 0x20 | `mPitchBlend` | `f32` |  | The joint's share of the up-and-down turn, 0 to 1. *(inferred: the name)* |
| 0x28 | `mPitchLimit` | `MtVector2` | 8 | The joint's up-and-down limits. *(inferred: the name)* |

## Where the code reads it

- `allocData` (`rHeadCtrl/rHeadCtrl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cHeadCtrl::MyDTI::newInstance` (`rHeadCtrl/rHeadCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rHeadCtrl/rHeadCtrl.cpp`)
- `getDataNum` (`rHeadCtrl/rHeadCtrl.cpp`)
- `load` (`rHeadCtrl/rHeadCtrl.cpp`)
- `loadCore` (`rHeadCtrl/rHeadCtrl.cpp`)
- `rHeadCtrl::loadCore` (`rHeadCtrl/rHeadCtrl.cpp`)
- `rHeadCtrl::loadData` (`rHeadCtrl/rHeadCtrl.cpp`)
- `save` (`derived/rHeadCtrl.save.cpp`)
- `~rTbl2` (`rHeadCtrl/rHeadCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rHeadCtrl`](../../resource-classes/animation-and-motion/rHeadCtrl.md)

<!-- data-model:generated end -->
