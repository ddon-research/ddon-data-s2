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
| 0x8 | `mEnemyGroupId` | `u32` |  | The group's id, 1 to 313 (292 groups), that `getEnemyGroupId(em_id)` returns for any enemy in `mEmList`. |
| 0xc | `mMsgIndex` | `u32` |  | The group's name, a message index (0 to 291) into the enemy name text: group 1 is "Goblin", 2 "Goblin Fighter" (`getMsgIndexFromEnemyId`; ddon-extractor's name lookup). |
| 0x10 | `mEmList` | `MtTypedArray<cEnemyGroup::cEmList>` | 32 | The enemies that share the group's name, an array of `cEnemyGroup::cEmList`: group 2 "Goblin Fighter" holds 65793 and its variants 544784 to 544793. |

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
