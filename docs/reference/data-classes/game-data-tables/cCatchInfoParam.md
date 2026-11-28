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
| 0x8 | `mCatchType` | `u32` |  | The catch, `nCatch::CATCH_TYPE` (1 `HUMAN_BEARDOWN` to 21 `BLACK_KNIGHT`); 2 `CYCLOPS` in 19 of 83 records. |
| 0xc | `mCatchActionTblNo` | `u32` |  | The number of the catch's action table, 1 to 9 *(inferred from the name)*. |
| 0x10 | `mIsConst` | `bool` |  | The caught unit is held fixed at the joint (`mConstJointNo`) *(inferred from the name)*. |
| 0x11 | `mRevAdjust` | `bool` |  | The hold's orientation is reversed *(inferred from the name)*. |
| 0x12 | `mConstScaleOff` | `bool` |  | The hold ignores the catcher's scale *(inferred from the name)*. |
| 0x13 | `mIsCheckSlaveDist` | `bool` |  | The catch checks the distance to the caught unit (`mCheckSlaveDist`) *(inferred from the name)*. |
| 0x14 | `mCheckSlaveDist` | `f32` |  | That distance; 200 in every record *(inferred from the name)*. |
| 0x18 | `mConstJointNo` | `u32` |  | The catcher's joint that holds the caught unit; 255 for none (39 records) *(inferred from the name)*. |
| 0x1c | `mLoopTimer` | `f32` |  | How long the hold loops, in frames; 0 to 452 *(inferred from the name)*. |
| 0x20 | `mLeverGachaPoint` | `s32` |  | The struggle points the caught player must mash to escape; 50 to 999,999 (an unescapable hold) *(inferred: the name, "gacha" the Japanese word for mashing a lever)*. |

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
