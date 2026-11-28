# `cAnimalData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAnimalData : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAnimalData.h` |
| Reached from | [`rAnimalData`](../../resource-classes/game-data-tables/rAnimalData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mPos` | `MtVector3` | 16 |  |
| 0x20 | `mAngle` | `MtVector3` | 16 |  |

## Where the code reads it

- `allocData` (`rAnimalData/rAnimalData.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAnimalData::MyDTI::newInstance` (`rAnimalData/rAnimalData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rAnimalData/rAnimalData.cpp`)
- `getDataNum` (`rAnimalData/rAnimalData.cpp`)
- `load` (`rAnimalData/rAnimalData.cpp`)
- `loadCore` (`rAnimalData/rAnimalData.cpp`)
- `rAnimalData::loadData` (`rAnimalData/rAnimalData.cpp`)
- `save` (`derived/rAnimalData.save.cpp`)
- `~rTbl2` (`rAnimalData/rAnimalData.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAnimalData`](../../resource-classes/game-data-tables/rAnimalData.md)

<!-- data-model:generated end -->
