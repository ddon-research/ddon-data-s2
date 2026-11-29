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
| 0x8 | `mIdx` | `u32` |  | The entry's number: `cpEnemyLocalShel::playResTableIdx(idx)` plays every row with it. |
| 0xc | `mShellNo` | `u32` |  | The shell (projectile) to fire; 22 in the one record *(inferred from the name)*. |
| 0x10 | `mSyncFlagMax32` | `u32` |  | Network sync flags *(inferred from the name)*; 0. |
| 0x14 | `mDieIsNoCall` | `bool` |  | The shell is not fired once the enemy is dead *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyLocalShelTable` records: 1 record in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 1 | 1 | `1` | `1` | `1` (1) |
| `mShellNo` | 0xc | 1 | 1 | `22` | `22` | `22` (1) |
| `mSyncFlagMax32` | 0x10 | 1 | 1 | `0` | `0` | `0` (1) |
| `mDieIsNoCall` | 0x14 | 1 | 1 |  |  | `true` (1) |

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
