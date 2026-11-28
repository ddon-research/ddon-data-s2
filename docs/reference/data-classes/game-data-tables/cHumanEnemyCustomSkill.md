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
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mCustomSkill0` | `u32` |  |  |
| 0x10 | `mCustomSkill1` | `u32` |  |  |
| 0x14 | `mCustomSkill2` | `u32` |  |  |
| 0x18 | `mCustomSkill3` | `u32` |  |  |
| 0x1c | `mCustomLevel0` | `u32` |  |  |
| 0x20 | `mCustomLevel1` | `u32` |  |  |
| 0x24 | `mCustomLevel2` | `u32` |  |  |
| 0x28 | `mCustomLevel3` | `u32` |  |  |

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
