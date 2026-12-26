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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyGroup` records: 292 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEnemyGroupId` | 0x8 | 292 | 292 | `1` (Goblin) | `313` (Black Knight Phantom) | `1` (Goblin) (1), `10` (Gigant Machina) (1), `100` (Witch) (1) |
| `mMsgIndex` | 0xc | 292 | 292 | `0` | `291` | `0` (1), `1` (1), `10` (1) |

The names come from the game's message files (`enemy_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rEnemyGroup::loadData` (`recompilation/src/DD_ONLINE/prog/rEnemyGroup.cpp`)
- `rTbl2<cEnemyGroup>::deleteData` (`recompilation/src/DD_ONLINE/prog/rEnemyGroup.cpp`)
- `sEnemyManager::getEnemyGroupId` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getMsgIndexFromEnemyGroup` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getMsgIndexFromEnemyId` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyGroup`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEnemyGroup`](../../resource-classes/game-data-tables/rEnemyGroup.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/enemy_group.emg.json`](/client/02030004-v2/game_common/param/enemy_group.emg.json).
