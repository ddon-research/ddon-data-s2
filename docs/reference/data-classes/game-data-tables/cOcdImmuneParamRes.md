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
| 0x8 | `mOcdUID` | `u32` |  |  |
| 0xc | `mImmuneRate` | `f32` |  |  |
| 0x10 | `mImmuneNum` | `u32` |  |  |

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
