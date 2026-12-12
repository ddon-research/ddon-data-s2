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

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cEnemyGroup::cEmList`; no value of `cEnemyGroup::cEmList` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rEnemyGroup::loadData` (`recompilation/src/DD_ONLINE/prog/rEnemyGroup.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyGroup`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/enemy_group.emg.json`](/client/02030004-v2/game_common/param/enemy_group.emg.json).
