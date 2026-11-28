# `cCatchInfoParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCatchInfoParam : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCatchInfoParam.h` |
| Reached from | [`rCatchInfoParam`](../../resource-classes/game-data-tables/rCatchInfoParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCatchType` | `u32` |  |  |
| 0xc | `mCatchActionTblNo` | `u32` |  |  |
| 0x10 | `mIsConst` | `bool` |  |  |
| 0x11 | `mRevAdjust` | `bool` |  |  |
| 0x12 | `mConstScaleOff` | `bool` |  |  |
| 0x13 | `mIsCheckSlaveDist` | `bool` |  |  |
| 0x14 | `mCheckSlaveDist` | `f32` |  |  |
| 0x18 | `mConstJointNo` | `u32` |  |  |
| 0x1c | `mLoopTimer` | `f32` |  |  |
| 0x20 | `mLeverGachaPoint` | `s32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCatchInfoParam::MyDTI::newInstance` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `getDataNum` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `load` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `loadCore` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `rCatchInfoParam::loadData` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `save` (`derived/rCatchInfoParam.save.cpp`)
- `~rTbl2` (`rCatchInfoParam/rCatchInfoParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCatchInfoParam`](../../resource-classes/game-data-tables/rCatchInfoParam.md)

<!-- data-model:generated end -->
