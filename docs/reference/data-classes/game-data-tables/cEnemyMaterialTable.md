# `cEnemyMaterialTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyMaterialTable : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyMaterialTable.h` |
| Reached from | [`rEnemyMaterialTable`](../../resource-classes/game-data-tables/rEnemyMaterialTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  |  |
| 0xc | `mMaterialType` | `u32` |  |  |
| 0x10 | `mMaterialNo` | `s32` |  |  |
| 0x14 | `mMaterialWeakPointNo` | `u32` |  |  |
| 0x18 | `mMaterialAnimationType` | `u32` |  |  |
| 0x1c | `mDieIsNoCall` | `bool` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyMaterialTable::MyDTI::newInstance` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `getDataNum` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `load` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `loadCore` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `rEnemyMaterialTable::loadData` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)
- `save` (`derived/rEnemyMaterialTable.save.cpp`)
- `~rTbl2` (`rEnemyMaterialTable/rEnemyMaterialTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyMaterialTable`](../../resource-classes/game-data-tables/rEnemyMaterialTable.md)

<!-- data-model:generated end -->
