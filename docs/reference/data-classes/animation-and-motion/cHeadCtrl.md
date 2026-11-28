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
| 0x8 | `mJntNo` | `s32` |  |  |
| 0xc | `mAngleBlend` | `f32` |  |  |
| 0x10 | `mAngleLimit` | `MtVector2` | 8 |  |
| 0x18 | `mLocal` | `bool` |  |  |
| 0x1c | `mLocalAxis` | `u32` |  |  |
| 0x20 | `mPitchBlend` | `f32` |  |  |
| 0x28 | `mPitchLimit` | `MtVector2` | 8 |  |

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
