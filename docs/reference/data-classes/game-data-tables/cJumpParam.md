# `cJumpParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJumpParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJumpParamTbl.h` |
| Reached from | [`rJumpParamTbl`](../../resource-classes/game-data-tables/rJumpParamTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSpeedY` | `f32` |  |  |
| 0xc | `mSpeedZ` | `f32` |  |  |
| 0x10 | `mGravity` | `f32` |  |  |
| 0x14 | `mDampingZ` | `f32` |  |  |
| 0x18 | `mAddMoveSpeedXZ` | `f32` |  |  |
| 0x1c | `mIsAwakening` | `bool` |  |  |
| 0x20 | `mAwakeJumpAdd` | `f32` |  |  |
| 0x28 | `mComment` | `MtString` | 8 |  |

## Where the code reads it

- `allocData` (`shared/rJumpParamTbl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cJumpParam::MyDTI::newInstance` (`shared/rJumpParamTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rJumpParamTbl.cpp`)
- `getDataNum` (`shared/rJumpParamTbl.cpp`)
- `load` (`shared/rJumpParamTbl.cpp`)
- `loadCore` (`shared/rJumpParamTbl.cpp`)
- `rJumpParamTbl::loadData` (`shared/rJumpParamTbl.cpp`)
- `save` (`derived/rJumpParamTbl.save.cpp`)
- `~rTbl2` (`shared/rJumpParamTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rJumpParamTbl`](../../resource-classes/game-data-tables/rJumpParamTbl.md)

<!-- data-model:generated end -->
