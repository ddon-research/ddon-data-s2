# `cEnemyGroup`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyGroup : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyGroup.h` |
| Reached from | [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnemyGroupId` | `u32` |  |  |
| 0xc | `mMsgIndex` | `u32` |  |  |
| 0x10 | `mEmList` | `MtTypedArray<cEnemyGroup::cEmList>` | 32 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyGroup::MyDTI::newInstance` (`rEnemyGroup/rEnemyGroup.cpp`)
- `deleteData` (`rEnemyGroup/rEnemyGroup.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyGroup/rEnemyGroup.cpp`)
- `getDataNum` (`rEnemyGroup/rEnemyGroup.cpp`)
- `load` (`rEnemyGroup/rEnemyGroup.cpp`)
- `loadCore` (`rEnemyGroup/rEnemyGroup.cpp`)
- `rEnemyGroup::loadData` (`rEnemyGroup/rEnemyGroup.cpp`)
- `sEnemyManager::getEnemyGroupId` (`shared/sEnemyManager.cpp`)
- `sEnemyManager::getMsgIndexFromEnemyId` (`shared/sEnemyManager.cpp`)
- `save` (`derived/rEnemyGroup.save.cpp`)
- `~rTbl2` (`rEnemyGroup/rEnemyGroup.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md)

<!-- data-model:generated end -->
