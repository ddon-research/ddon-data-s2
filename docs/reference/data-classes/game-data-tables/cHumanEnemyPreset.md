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

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cHumanEnemyPreset::MyDTI::newInstance` (`rHumanEnemyPreset/rHumanEnemyPreset.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rHumanEnemyPreset/rHumanEnemyPreset.cpp`)
- `getDataNum` (`rHumanEnemyPreset/rHumanEnemyPreset.cpp`)
- `load` (`rHumanEnemyPreset/rHumanEnemyPreset.cpp`)
- `loadCore` (`rHumanEnemyPreset/rHumanEnemyPreset.cpp`)
- `rHumanEnemyPreset::loadData` (`rHumanEnemyPreset/rHumanEnemyPreset.cpp`)
- `sEnemyManager::getHumanEnemyCustomSkill` (`shared/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyEquipData` (`shared/sEnemyManager.cpp`)
- `save` (`derived/rHumanEnemyPreset.save.cpp`)
- `~rTbl2` (`rHumanEnemyPreset/rHumanEnemyPreset.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rHumanEnemyPreset`](../../resource-classes/game-data-tables/rHumanEnemyPreset.md)

<!-- data-model:generated end -->
