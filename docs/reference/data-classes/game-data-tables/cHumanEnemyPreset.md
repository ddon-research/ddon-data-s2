# `cHumanEnemyPreset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHumanEnemyPreset : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyPreset.h` |
| Reached from | [`rHumanEnemyPreset`](../../resource-classes/game-data-tables/rHumanEnemyPreset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The preset's id, 45 to 101. *(inferred: the field name)* |
| 0xc | `mCustomSkillListId` | `u32` |  | The custom-skill list, a [`cHumanEnemyCustomSkill`](cHumanEnemyCustomSkill.md)`::mId`. *(inferred: the field name)* |
| 0x10 | `mEquipListId` | `u32` |  | The equipment list, a [`cHumanEnemyEquip`](cHumanEnemyEquip.md)`::mId`. *(inferred: the field name)* |
| 0x14 | `mEditType` | `u32` |  | The character-edit type of the body, 1 to 7. *(inferred: the field name)* |
| 0x18 | `mIsDisableMontageRandam` | `bool` |  | Turns off the random montage (the random face and body parts): true in 12 of 57. *(inferred: the field name; `Randam` is DWARF's spelling)* |
| 0x19 | `mIsDisableBeginBattleVoice` | `bool` |  | Turns off the voice line at the start of a battle: true in 10. *(inferred: the field name)* |
| 0x1a | `mIsOriginalCustomSkillArc` | `bool` |  | Loads its own custom-skill archive: true in one preset. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cHumanEnemyPreset` records: 57 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 57 | 57 | `45` | `101` | `100` (1), `101` (1), `45` (1) |
| `mCustomSkillListId` | 0xc | 57 | 49 | `1` | `57` | `1` (2), `2` (2), `31` (2) |
| `mEquipListId` | 0x10 | 57 | 44 | `2` | `68` | `13` (2), `14` (2), `15` (2) |
| `mEditType` | 0x14 | 57 | 7 | `1` | `7` | `1` (29), `2` (9), `7` (8) |
| `mIsDisableMontageRandam` | 0x18 | 57 | 2 |  |  | `false` (45), `true` (12) |
| `mIsDisableBeginBattleVoice` | 0x19 | 57 | 2 |  |  | `false` (47), `true` (10) |
| `mIsOriginalCustomSkillArc` | 0x1a | 57 | 2 |  |  | `false` (56), `true` (1) |

## Where the code reads it

- `rHumanEnemyPreset::loadData` (`recompilation/src/DD_ONLINE/prog/rHumanEnemyPreset.cpp`)
- `sEnemyManager::getHumanEnemyCustomSkill` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyEditType` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyEquipData` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::isHumanEnemyBeginBattleVoice` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::isHumanEnemyMontageRandom` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::isHumanEnemyOriginalCsArc` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyPreset`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rHumanEnemyPreset`](../../resource-classes/game-data-tables/rHumanEnemyPreset.md)

<!-- data-model:generated end -->

## Sample

A file of [`rHumanEnemyPreset`](../../resource-classes/game-data-tables/rHumanEnemyPreset.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/hmem/preset.hmpre.json`](/client/02030004-v2/game_common/param/hmem/preset.hmpre.json).
