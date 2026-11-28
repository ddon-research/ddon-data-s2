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
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mCustomSkillListId` | `u32` |  |  |
| 0x10 | `mEquipListId` | `u32` |  |  |
| 0x14 | `mEditType` | `u32` |  |  |
| 0x18 | `mIsDisableMontageRandam` | `bool` |  |  |
| 0x19 | `mIsDisableBeginBattleVoice` | `bool` |  |  |
| 0x1a | `mIsOriginalCustomSkillArc` | `bool` |  |  |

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
