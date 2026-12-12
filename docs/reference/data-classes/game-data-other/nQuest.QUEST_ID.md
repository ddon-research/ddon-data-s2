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

The reconstruction's own `load` ran over no file of the resource classes that hold `nQuest::QUEST_ID`, so no value of it is recorded. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getMainTaskQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::getQuestTask` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestManagerBase::registMainTask` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cCycleQuestSubCategoryManager::getQuestId` (`recompilation/src/DD_ONLINE/prog/cCycleQuestSubCategoryManager.cpp`)
- `cCycleQuestSubCategoryManager::registMainTask` (`recompilation/src/DD_ONLINE/prog/cCycleQuestSubCategoryManager.cpp`)
- `cEndContentsManager::getDistEndContentsQuestId` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cEndContentsManager::getMainTaskQuestId` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cEndContentsManager::registMainTask` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cEndContentsManager::setPlayStartQuestId` (`recompilation/src/DD_ONLINE/prog/cEndContentsManager.cpp`)
- `cFSMBase::stateUpdateMainQuestFlagOn` (`recompilation/src/DD_ONLINE/prog/cFSMBase.cpp`)
- `cGroupParam::isQuestLayoutFlag` (`recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.cpp`)
- `cLightQuestManager::addLightQuestInfo` (`recompilation/src/DD_ONLINE/prog/cLightQuestManager.cpp`)
- `cLightQuestManager::getLightQuestInfo` (`recompilation/src/DD_ONLINE/prog/cLightQuestManager.cpp`)
- `cQuestManagerBase::getQuestTask` (`recompilation/src/DD_ONLINE/prog/cQuestManagerBase.cpp`)
- `cQuestManagerBase::newInstanceTask` (`recompilation/src/DD_ONLINE/prog/cQuestManagerBase.cpp`)
- `cQuestManagerBase::registTask` (`recompilation/src/DD_ONLINE/prog/cQuestManagerBase.cpp`)
- `cQuestMarkerManager::cMarkerTask::getTargetQuestId` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::hasMarkerNpc` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::loadQuestSetMarker` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestMarkerManager::releaseQuestSetMarker` (`recompilation/src/DD_ONLINE/prog/cQuestMarkerManager.cpp`)
- `cQuestResourceLoadManager::addQuestId` (`recompilation/src/DD_ONLINE/prog/cQuestResourceLoadManager.cpp`)
- `cQuestResourceLoadManager::cLoadTask::addQuestId` (`recompilation/src/DD_ONLINE/prog/cQuestResourceLoadManager.cpp`)
- `cQuestResourceManager::cQuestResource::init` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- and 81 more

## Related

- Base: `MtObject`
- The resource class: [`rJobTutorialQuestList`](../../resource-classes/game-data-other/rJobTutorialQuestList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).

## Sample

A file of [`rJobTutorialQuestList`](../../resource-classes/game-data-other/rJobTutorialQuestList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/quest/jobTutorialQuestList.jtq.json`](/client/02030004-v2/game_common/quest/jobTutorialQuestList.jtq.json).
