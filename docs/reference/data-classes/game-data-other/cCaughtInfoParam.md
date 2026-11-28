# `cCaughtInfoParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCaughtInfoParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.h` |
| Reached from | [`rCaughtInfoParam`](../../resource-classes/game-data-other/rCaughtInfoParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCatchType` | `u32` |  | A bit set of the catch kinds the row covers; ddon-extractor names its bits (`CATCH_TYPE_HUMAN_BEARDOWN`, `CATCH_TYPE_CYCLOPS`, `CATCH_TYPE_ORC`, …). |
| 0xc | `mCaughtActionTblNo` | `u32` |  | The row of the caught-action table the catch plays. *(inferred: the name)* |
| 0x10 | `mConstOffsetPos` | `MtVector3` | 16 | The fixed offset of the caught body from the catcher. *(inferred: the name)* |
| 0x20 | `mConstOffsetAngle` | `MtVector3` | 16 | The fixed rotation of the caught body. *(inferred: the name)* |

## Where the code reads it

- `allocData` (`shared/rCaughtInfoParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cCaughtInfoParam::MyDTI::newInstance` (`shared/rCaughtInfoParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCaughtInfoParam.cpp`)
- `getDataNum` (`shared/rCaughtInfoParam.cpp`)
- `load` (`shared/rCaughtInfoParam.cpp`)
- `loadCore` (`shared/rCaughtInfoParam.cpp`)
- `rCaughtInfoParam::loadData` (`shared/rCaughtInfoParam.cpp`)
- `save` (`derived/rCaughtInfoParam.save.cpp`)
- `~rTbl2` (`shared/rCaughtInfoParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCaughtInfoParam`](../../resource-classes/game-data-other/rCaughtInfoParam.md)

<!-- data-model:generated end -->
