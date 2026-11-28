# `cStageMap`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStageMap : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStageMap.h` |
| Reached from | [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u16` |  |  |
| 0xa | `mPartsNum` | `u16` |  |  |
| 0xc | `mOffsetY` | `f32` |  |  |
| 0x10 | `mStageFlag` | `u32` |  |  |
| 0x18 | `mParamList` | `MtTypedArray<cStageMap::cParam>` | 32 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cStageMap::MyDTI::newInstance` (`rStageMap/rStageMap.cpp`)
- `deleteData` (`rStageMap/rStageMap.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStageMap/rStageMap.cpp`)
- `getDataNum` (`rStageMap/rStageMap.cpp`)
- `load` (`rStageMap/rStageMap.cpp`)
- `loadCore` (`rStageMap/rStageMap.cpp`)
- `rStageMap::isField` (`rStageMap/rStageMap.cpp`)
- `rStageMap::isPartsStage` (`rStageMap/rStageMap.cpp`)
- `rStageMap::loadData` (`rStageMap/rStageMap.cpp`)
- `save` (`derived/rStageMap.save.cpp`)
- `~rTbl2` (`rStageMap/rStageMap.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md)

<!-- data-model:generated end -->
