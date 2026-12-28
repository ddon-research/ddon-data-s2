# `nLayout::stLayoutID`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nLayout::stLayoutID` |
| Size | 4 bytes (0x4), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/nLayout.h` |
| Held by | `cGroupParam::cID::mLayoutID`, `cQuestSet::mLayoutId`, `rLayout::mLayoutID`, `rLayout::SetInfo::mLayoutID` |
| Reached from | [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nLayout::stLayoutID::anonymous_type` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0, bit 0 | `mArea` | `u32 : 10` | 10 bits |  |
| 0x0, bit 10 | `mGroup` | `u32 : 22` | 22 bits |  |
| 0x0 | `mLayoutID` | `u32` |  |  |

## Values

The reconstruction's own `load` ran over 16,181 files of the resource classes that hold `nLayout::stLayoutID`; no value of `nLayout::stLayoutID` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCamImpBase::calcTargetPos` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamImpBase::getCameraTarget` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `cCamImpLock::calcTargetPos` (`recompilation/src/DD_ONLINE/prog/cCameraGameLock.cpp`)
- `cEnemyThinkName::cEnemyThink::checkActiveEnemyCountL` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::checkActiveEnemyCountS` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::checkReminderCount` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cFSMCamEv::stateUpdateStartQuake` (`recompilation/src/DD_ONLINE/prog/cFSMCamEv.cpp`)
- `cFSMOrder::stateUpdateChangeBattleThink` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMOrder::stateUpdateSetEffect` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cFSMOrder::stateUpdateStartQuake` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cGroupParam::searchLayoutID` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cOmControl::InputLot::InputLot` (`recompilation/src/DD_ONLINE/prog/cOmControl.cpp`)
- `cQuestTask::cQuestProcess::checkEmHpLess` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cQuestTask::cQuestProcess::checkEmHpNotLess` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cQuestUnitGroup::createNpc` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cQuestUnitGroup::createOm` (`recompilation/src/DD_ONLINE/prog/cQuestUnitManager.cpp`)
- `cpLayout::cpLayout` (`recompilation/src/DD_ONLINE/prog/cpLayout.cpp`)
- `cpOmGather::setGatherStatus` (`recompilation/src/DD_ONLINE/prog/cpOmGather.cpp`)
- `nCameraGame::cTemplateParam::getTempTarget` (`recompilation/src/DD_ONLINE/prog/uCameraGame.cpp`)
- `rLayout::filePath2LayoutID` (`recompilation/src/DD_ONLINE/prog/rLayout.cpp`)
- `sContextManager::getContextEnemyAlive` (`recompilation/src/DD_ONLINE/prog/sContextManager.cpp`)
- `sControlManager::applyHumanEnemyInfo` (`recompilation/src/DD_ONLINE/prog/sControlManager.cpp`)
- `sQuestManagerExt::cTouchOmInfo::getLayoutId` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sQuestManagerExt::notifySetTouchOm` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sSetManager::addEnemyDie` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- and 10 more

## Related

- The resource classes: [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), [`rQuestList`](../../resource-classes/game-data-other/rQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Stages, travel and the area master](../../../explanation/features/world.md).

## Sample

A file of [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json).
