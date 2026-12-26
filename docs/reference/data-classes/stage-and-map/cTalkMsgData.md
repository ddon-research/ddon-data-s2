# `cTalkMsgData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cTalkMsgData : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cTalkMsgData.h` |
| Held by | `aStage::mpFSMEventMsgData`, `aStage::mpStageMsgData` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpMsgData` | `rGUIMessage*` |  |  |
| 0x10 | `mpMsgSetData` | `rMsgSet*` |  |  |
| 0x18 | `mpSituation` | `rSituationMsgCtrl*` |  |  |
| 0x20 | `mVoiceReqData` | `MtTypedArray<cVoiceReqTbl>` | 32 |  |
| 0x40 | `mDispGrpNo` | `u32` |  |  |
| 0x44 | `mDispPageNo` | `u32` |  |  |
| 0x48 | `mpDispedMsgNo` | `s32*` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cTalkMsgData`; no value of `cTalkMsgData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cFSMBase::stateUpdateCallAnnounce` (`recompilation/src/DD_ONLINE/prog/cFSMBase.cpp`)
- `cQuestResourceManager::cQuestResource::loadExmineData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::cQuestResource::loadMessageData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getExmineData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::getMessageData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestTask::cQuestProcess::resultCallGeneralAnnounce` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cQuestTask::cQuestProcess::resultPlayMessage` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cTalkStateAppraise::routineFirstTalkInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateAppraise.cpp`)
- `cTalkStateAreaMaster::routineFirstTalkInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateAreaMaster.cpp`)
- `cTalkStateBase::routineCreate` (`recompilation/src/DD_ONLINE/prog/cTalkStateBase.cpp`)
- `cTalkStateClanBaseRelease::routineCreate` (`recompilation/src/DD_ONLINE/prog/cTalkStateClanBaseRelease.cpp`)
- `cTalkStateCreateMyPawn::routineMessage` (`recompilation/src/DD_ONLINE/prog/cTalkStateCreateMyPawn.cpp`)
- `cTalkStateEndQuest::routineDisableInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateEndQuest.cpp`)
- `cTalkStateGrandMission::routineDisableInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateGrandMission.cpp`)
- `cTalkStateInn::routineCreate` (`recompilation/src/DD_ONLINE/prog/cTalkStateInn.cpp`)
- `cTalkStateJobMaster::routineFirstTalkInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateJobMaster.cpp`)
- `cTalkStateJobMaster::routineJobLevelOverInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateJobMaster.cpp`)
- `cTalkStateJobMaster::routineJobReleaseTalkInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateJobMaster.cpp`)
- `cTalkStateJobMaster::routineMainStartInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateJobMaster.cpp`)
- `cTalkStateJobMaster::routineTraningInit` (`recompilation/src/DD_ONLINE/prog/cTalkStateJobMaster.cpp`)
- `cTalkStatePartnerPawn::requestMessageStage` (`recompilation/src/DD_ONLINE/prog/cTalkStatePartnerPawn.cpp`)
- `cTalkStatePawn::routineCreate` (`recompilation/src/DD_ONLINE/prog/cTalkStatePawn.cpp`)
- `cTalkStatePawnQuest::setNpcWindow` (`recompilation/src/DD_ONLINE/prog/cTalkStatePawnQuest.cpp`)
- `cTalkStatePawnQuest::setTalkMsg` (`recompilation/src/DD_ONLINE/prog/cTalkStatePawnQuest.cpp`)
- `cTalkStatePawnRevive::routineCreate` (`recompilation/src/DD_ONLINE/prog/cTalkStatePawnRevive.cpp`)
- and 26 more

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
