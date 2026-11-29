# `nQuest::QUEST_ID`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nQuest::QUEST_ID : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nQuest.h` |
| Reached from | [`rJobTutorialQuestList`](../../resource-classes/game-data-other/rJobTutorialQuestList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mQuestId` | `u32` |  | A quest's id, as the quest lists name it. *(inferred: the name)* |

## Values

No `nQuest::QUEST_ID` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId` (`shared/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getMainTaskQuestId` (`shared/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getQuestId` (`shared/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getQuestTask` (`shared/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::registMainTask` (`shared/cCycleQuestManagerBase.cpp`)
- `cCycleQuestSubCategoryManager::getQuestId` (`shared/cCycleQuestSubCategoryManager.cpp`)
- `cCycleQuestSubCategoryManager::registMainTask` (`shared/cCycleQuestSubCategoryManager.cpp`)
- `cEndContentsManager::getDistEndContentsQuestId` (`shared/cEndContentsManager.cpp`)
- `cEndContentsManager::getMainTaskQuestId` (`shared/cEndContentsManager.cpp`)
- `cEndContentsManager::registMainTask` (`shared/cEndContentsManager.cpp`)
- `cEndContentsManager::setPlayStartQuestId` (`shared/cEndContentsManager.cpp`)
- `cFSMBase::stateUpdateMainQuestFlagOn` (`rAIFSM/cFSMBase.cpp`)
- `cGroupParam::isQuestLayoutFlag` (`shared/rLayoutGroupParam.cpp`)
- `cLightQuestManager::addLightQuestInfo` (`shared/cLightQuestManager.cpp`)
- `cLightQuestManager::getLightQuestInfo` (`shared/cLightQuestManager.cpp`)
- `cQuestManagerBase::getQuestTask` (`shared/cQuestManagerBase.cpp`)
- `cQuestManagerBase::newInstanceTask` (`shared/cQuestManagerBase.cpp`)
- `cQuestManagerBase::registTask` (`shared/cQuestManagerBase.cpp`)
- `cQuestMarkerManager::cMarkerTask::getTargetQuestId` (`shared/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::hasMarkerNpc` (`shared/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::loadQuestSetMarker` (`shared/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::releaseQuestSetMarker` (`shared/cQuestMarkerManager.cpp`)
- `cQuestResourceLoadManager::addQuestId` (`rCharacterEditCameraParam/cQuestResourceLoadManager.cpp`)
- `cQuestResourceLoadManager::cLoadTask::addQuestId` (`rCharacterEditCameraParam/cQuestResourceLoadManager.cpp`)
- `cQuestResourceManager::cQuestResource::init` (`shared/cQuestResourceManager.cpp`)
- and 82 more

## Related

- Base: `MtObject`
- The resource: [`rJobTutorialQuestList`](../../resource-classes/game-data-other/rJobTutorialQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).
