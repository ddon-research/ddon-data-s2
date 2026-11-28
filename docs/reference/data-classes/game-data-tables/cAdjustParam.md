# `cAdjustParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAdjustParam : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAdjustParam.h` |
| Reached from | [`rAdjustParam`](../../resource-classes/game-data-tables/rAdjustParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mParam` | `f32` |  | One tuning value; the file is a list of them and the code reads entry `i` by an enum: `sEnemyManager::getEmAdjustParam(nEnemy::EM_ADJUST_PARAM)`, `sGame::getBaseParam(index)`, `sPlayerManager::getWeightMax` (entry 23 of the human adjust file). Units differ per entry; -200 to 90,000 over the 98 files. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cAdjustParam::MyDTI::newInstance` (`rAdjustParam/rAdjustParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rAdjustParam/rAdjustParam.cpp`)
- `getDataNum` (`rAdjustParam/rAdjustParam.cpp`)
- `load` (`rAdjustParam/rAdjustParam.cpp`)
- `loadCore` (`rAdjustParam/rAdjustParam.cpp`)
- `rAdjustParam::loadData` (`rAdjustParam/rAdjustParam.cpp`)
- `sEnemyManager::getEmAdjustParam` (`shared/sEnemyManager.cpp`)
- `sEnemyManager::getShakeChanceAdjust` (`shared/sEnemyManager.cpp`)
- `sGame::getBaseParam` (`shared/sGame.cpp`)
- `sObjCollision::getPawnConstantParam` (`shared/sObjCollision.cpp`)
- `sObjCollision::getSystemParam` (`shared/sObjCollision.cpp`)
- `sPlayerManager::getHpAbilityHighBorder` (`shared/sPlayerManager.cpp`)
- `sPlayerManager::getHumanAdjustParam` (`shared/sPlayerManager.cpp`)
- `sPlayerManager::getStaminaAbilityHighBorder` (`shared/sPlayerManager.cpp`)
- `sPlayerManager::getWeightMax` (`shared/sPlayerManager.cpp`)
- `save` (`derived/rAdjustParam.save.cpp`)
- `uHuman::callbackDamageAfter` (`shared/uHuman.cpp`)
- `uHuman::getComAdjustParam` (`shared/uHuman.cpp`)
- `uHuman::getJobAdjustParam` (`shared/uHuman.cpp`)
- `~rTbl2` (`rAdjustParam/rAdjustParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAdjustParam`](../../resource-classes/game-data-tables/rAdjustParam.md)

<!-- data-model:generated end -->
