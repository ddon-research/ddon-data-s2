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
| 0x8 | `mSpeedY` | `f32` |  | The jump's starting vertical speed. *(inferred: the field name)* |
| 0xc | `mSpeedZ` | `f32` |  | Its starting forward speed. *(inferred: the field name)* |
| 0x10 | `mGravity` | `f32` |  | The gravity during the jump, negative: -2.205 in 180 of 323 records. *(inferred: the field name and values)* |
| 0x14 | `mDampingZ` | `f32` |  | The damping of the forward speed. *(inferred: the field name)* |
| 0x18 | `mAddMoveSpeedXZ` | `f32` |  | Ground speed added during the jump. *(inferred: the field name)* |
| 0x1c | `mIsAwakening` | `bool` |  | Whether this is an awakened jump: true in 22 of 323. *(inferred: the field name)* |
| 0x20 | `mAwakeJumpAdd` | `f32` |  | The extra height of an awakened jump: 3.95 in 306. *(inferred: the field name)* |
| 0x28 | `mComment` | `MtString` | 8 | A designer's comment, a reflected property (`MtProperty`); not in the file. *(the load and save cover the other members only)* |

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
