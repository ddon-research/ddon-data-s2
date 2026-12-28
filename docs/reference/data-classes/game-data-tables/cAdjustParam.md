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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAdjustParam` records: 1,437 records in 98 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mParam` | 0x8 | 1,437 | 251 | `-200` | `90000` | `1` (156), `5` (50), `2` (43) |

## Where the code reads it

- `rAdjustParam::loadData` (`recompilation/src/DD_ONLINE/prog/rAdjustParam.cpp`)
- `sEnemyManager::getEmAdjustParam` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getShakeChanceAdjust` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sGame::getBaseParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sObjCollision::getPawnConstantParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getSystemParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sPlayerManager::getHpAbilityHighBorder` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::getHumanAdjustParam` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::getStaminaAbilityHighBorder` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::getWeightMax` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAdjustParam`, which the export leaves out
- `uHuman::callbackDamageAfter` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::callbackDamageAfter_calcEnd` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::getComAdjustParam` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::getJobAdjustParam` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::isCanCsChangeAction` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uOfsMotionCamera::cAdjustParam::~cAdjustParam` (`recompilation/src/DD_ONLINE/prog/uOfsMotionCamera.cpp`)
- `uOfsMotionCamera::calcAdjustVector` (`recompilation/src/DD_ONLINE/prog/uOfsMotionCamera.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rAdjustParam`](../../resource-classes/game-data-tables/rAdjustParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAdjustParam`](../../resource-classes/game-data-tables/rAdjustParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp.json).
