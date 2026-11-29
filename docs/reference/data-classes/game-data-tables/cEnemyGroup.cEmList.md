# `cEnemyGroup::cEmList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyGroup::cEmList : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyGroup.h` |
| Held by | `cEnemyGroup::mEmList` |
| Reached from | [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmId` | `u32` |  | One enemy id of the group: `sEnemyManager::getEnemyGroupId(em_id)` and `getMsgIndexFromEnemyId` compare it (offset 8). The ids resolve through emBaseInfo's names (65793 "Goblin Fighter"). |

## Values

No `cEnemyGroup::cEmList` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cEnemyGroup::cEmList::MyDTI::newInstance` (`rEnemyGroup/rEnemyGroup.cpp`)
- `rEnemyGroup::loadData` (`rEnemyGroup/rEnemyGroup.cpp`)
- `save` (`derived/rEnemyGroup.save.cpp`)
- `~MtTypedArray` (`rEnemyGroup/rEnemyGroup.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md)

<!-- data-model:generated end -->
