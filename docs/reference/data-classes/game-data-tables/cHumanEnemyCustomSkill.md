# `cHumanEnemyCustomSkill`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHumanEnemyCustomSkill : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyCustomSkill.h` |
| Reached from | [`rHumanEnemyCustomSkill`](../../resource-classes/game-data-tables/rHumanEnemyCustomSkill.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The list's id, which a [`cHumanEnemyPreset`](cHumanEnemyPreset.md)`::mCustomSkillListId` names. *(inferred: the field names)* |
| 0xc | `mCustomSkill0` | `u32` |  | The first custom skill, a skill number of the job (0: none). *(inferred: the field name)* |
| 0x10 | `mCustomSkill1` | `u32` |  | The second custom skill. *(inferred: the field name)* |
| 0x14 | `mCustomSkill2` | `u32` |  | The third custom skill; 0 in 21 of 56. *(inferred: the field name)* |
| 0x18 | `mCustomSkill3` | `u32` |  | The fourth custom skill; 0 in 34 of 56. *(inferred: the field name)* |
| 0x1c | `mCustomLevel0` | `u32` |  | The first skill's level: 0, 3, 5, 7 or 10. *(inferred: the field name)* |
| 0x20 | `mCustomLevel1` | `u32` |  | The second skill's level. *(inferred: the field name)* |
| 0x24 | `mCustomLevel2` | `u32` |  | The third skill's level. *(inferred: the field name)* |
| 0x28 | `mCustomLevel3` | `u32` |  | The fourth skill's level. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cHumanEnemyCustomSkill::MyDTI::newInstance` (`rHumanEnemyCustomSkill/rHumanEnemyCustomSkill.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rHumanEnemyCustomSkill/rHumanEnemyCustomSkill.cpp`)
- `getDataNum` (`rHumanEnemyCustomSkill/rHumanEnemyCustomSkill.cpp`)
- `load` (`rHumanEnemyCustomSkill/rHumanEnemyCustomSkill.cpp`)
- `loadCore` (`rHumanEnemyCustomSkill/rHumanEnemyCustomSkill.cpp`)
- `rHumanEnemyCustomSkill::loadData` (`rHumanEnemyCustomSkill/rHumanEnemyCustomSkill.cpp`)
- `sEnemyManager::getHumanEnemyCustomSkill` (`shared/sEnemyManager.cpp`)
- `save` (`derived/rHumanEnemyCustomSkill.save.cpp`)
- `~rTbl2` (`rHumanEnemyCustomSkill/rHumanEnemyCustomSkill.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rHumanEnemyCustomSkill`](../../resource-classes/game-data-tables/rHumanEnemyCustomSkill.md)

<!-- data-model:generated end -->
