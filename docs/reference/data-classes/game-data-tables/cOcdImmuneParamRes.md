# `cOcdImmuneParamRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdImmuneParamRes : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cOcdParamRes.h` |
| Reached from | [`rOcdImmuneParamRes`](../../resource-classes/game-data-tables/rOcdImmuneParamRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOcdUID` | `u32` |  | The condition, an object-condition id: the group in the high bits (0 good, 1 bad, 2 enchant, 3 human, 4 enemy) and the index below; the bad ones are `nObjCondition::OCD_BAD_TYPE`'s (4097 `OCD_BAD_POISON` to 4127 `OCD_BAD_ITEM_SEAL`). *(enumerators; the groups from the values)* |
| 0xc | `mImmuneRate` | `f32` |  | How much harder the condition takes each time: 1 to 7.5, 1.1 the most common after 1. *(inferred: the field name)* |
| 0x10 | `mImmuneNum` | `u32` |  | How many times the rate builds up: 5 or 0. *(inferred: the field name and values)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cOcdBase::setImuuneParamRes` (`shared/cOcdBase.cpp`)
- `cOcdImmuneParamRes::MyDTI::newInstance` (`shared/cOcdParamRes.cpp`)
- `cOcdInfo::setImuuneParamRes` (`shared/cOcdInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rOcdParam.cpp`)
- `getDataNum` (`shared/rOcdParam.cpp`)
- `load` (`shared/rOcdParam.cpp`)
- `loadCore` (`shared/rOcdParam.cpp`)
- `rOcdImmuneParamRes::loadData` (`shared/rOcdParam.cpp`)
- `save` (`derived/rOcdImmuneParamRes.save.cpp`)
- `~rTbl2` (`shared/rOcdParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOcdImmuneParamRes`](../../resource-classes/game-data-tables/rOcdImmuneParamRes.md)

<!-- data-model:generated end -->
