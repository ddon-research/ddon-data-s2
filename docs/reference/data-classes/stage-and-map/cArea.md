# `cArea`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cArea : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/XFramework/cArea.h` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `(anonymous)` | `cArea::anonymous_type` |  |  |
| 0x8 | `mRno` | `u32` |  |  |
| 0x8 | `(anonymous)` | `anonymous_type` |  |  |
| 0x8, bit 0 | `mRno0` | `u32 : 8` | 8 bits |  |
| 0x8, bit 8 | `mRno1` | `u32 : 8` | 8 bits |  |
| 0x8, bit 16 | `mRno2` | `u32 : 8` | 8 bits |  |
| 0x8, bit 24 | `mRno3` | `u32 : 8` | 8 bits |  |
| 0x10 | `mCs` | `MtCriticalSection` | 8 |  |
| 0x18 | `mInit` | `bool` |  |  |
| 0x1c | `mAreaPt` | `s32` |  |  |
| 0x20 | `mSegmentName` | `MtString` | 8 |  |
| 0x28 | `mpShaderArchive` | `rArchive*` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cArea`; no value of `cArea` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCycleQuestManagerBase::routineResult` (`recompilation/src/DD_ONLINE/prog/cCycleQuestManagerBase.cpp`)
- `cQuestTask::cQuestProcess::checkSceHitIn` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `cUnitTestSAreaExt::move` (`recompilation/src/DD_ONLINE/prog/cUnitTestSAreaExt.cpp`)
- `cpStatusChange::setChangeStatusBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `nSessionManager::cNetSessionManager::requestJumpLobbyNoParty` (`recompilation/src/DD_ONLINE/prog/cNetSessionManager.cpp`)
- `sArea::createAreaInfo` (`recompilation/src/XFramework/sArea.cpp`)
- `sArea::move` (`recompilation/src/XFramework/sArea.cpp`)
- `sArea::reload` (`recompilation/src/XFramework/sArea.cpp`)
- `sArea::setupArea` (`recompilation/src/XFramework/sArea.cpp`)
- `sAreaExt::getCurrentArea` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::getCurrentStage` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::isField` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::isInBase` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::isInBaseArea` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::isLobby` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::isSafeArea` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::isStage` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::reload` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sAreaExt::reloadViaMenu` (`recompilation/src/DD_ONLINE/prog/sAreaExt.cpp`)
- `sBenchmark::isAreaInitialized` (`recompilation/src/XFramework/sBenchmark.cpp`)
- `sEffectExt::updateZoneEffectUnit` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sGUIExt::requestSE` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sNpcManager::isUseLiteMotionStage` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sQuestManagerExt::initStage` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sQuestManagerExt::requestGetQuestCompleteList` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- and 2 more

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
