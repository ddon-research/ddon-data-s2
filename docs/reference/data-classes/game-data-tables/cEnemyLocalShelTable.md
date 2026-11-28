# `cEnemyLocalShelTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyLocalShelTable : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyLocalShelTable.h` |
| Reached from | [`rEnemyLocalShelTable`](../../resource-classes/game-data-tables/rEnemyLocalShelTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIdx` | `u32` |  |  |
| 0xc | `mShellNo` | `u32` |  |  |
| 0x10 | `mSyncFlagMax32` | `u32` |  |  |
| 0x14 | `mDieIsNoCall` | `bool` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyLocalShelTable::MyDTI::newInstance` (`rEnemyLocalShelTable/rEnemyLocalShelTable.cpp`)
- `cpEnemyLocalShel::play` (`shared/cpEnemyLocalShel.cpp`)
- `cpEnemyLocalShel::playResTableIdx` (`shared/cpEnemyLocalShel.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyLocalShelTable/rEnemyLocalShelTable.cpp`)
- `getDataNum` (`rEnemyLocalShelTable/rEnemyLocalShelTable.cpp`)
- `load` (`rEnemyLocalShelTable/rEnemyLocalShelTable.cpp`)
- `loadCore` (`rEnemyLocalShelTable/rEnemyLocalShelTable.cpp`)
- `rEnemyLocalShelTable::loadData` (`rEnemyLocalShelTable/rEnemyLocalShelTable.cpp`)
- `save` (`derived/rEnemyLocalShelTable.save.cpp`)
- `~rTbl2` (`rEnemyLocalShelTable/rEnemyLocalShelTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyLocalShelTable`](../../resource-classes/game-data-tables/rEnemyLocalShelTable.md)

<!-- data-model:generated end -->
