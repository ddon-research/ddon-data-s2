# `cFurnitureData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFurnitureData : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFurnitureData.h` |
| Reached from | [`rFurnitureData`](../../resource-classes/game-data-tables/rFurnitureData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOmId` | `u32` |  |  |
| 0x10 | `mPos` | `MtVector3` | 16 |  |
| 0x20 | `mAngle` | `MtVector3` | 16 |  |

## Where the code reads it

- `allocData` (`rFurnitureData/rFurnitureData.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cFurnitureData::MyDTI::newInstance` (`rFurnitureData/rFurnitureData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rFurnitureData/rFurnitureData.cpp`)
- `getDataNum` (`rFurnitureData/rFurnitureData.cpp`)
- `load` (`rFurnitureData/rFurnitureData.cpp`)
- `loadCore` (`rFurnitureData/rFurnitureData.cpp`)
- `rFurnitureData::load` (`rFurnitureData/rFurnitureData.cpp`)
- `rFurnitureData::loadData` (`rFurnitureData/rFurnitureData.cpp`)
- `rFurnitureData::searchOmId` (`rFurnitureData/rFurnitureData.cpp`)
- `save` (`derived/rFurnitureData.save.cpp`)
- `~rTbl2` (`rFurnitureData/rFurnitureData.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rFurnitureData`](../../resource-classes/game-data-tables/rFurnitureData.md)

<!-- data-model:generated end -->
