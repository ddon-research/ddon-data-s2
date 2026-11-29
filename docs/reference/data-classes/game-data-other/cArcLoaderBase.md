# `cArcLoaderBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cArcLoaderBase : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cArcLoader.h` |
| Held by | `cpEquip::stRequestArc::mTicket` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mppArc` | `rArchive* *` |  | The loaded archives, `mMaxNum` slots. *(inferred: the name)* |
| 0x10 | `mMaxNum` | `u8` |  | The number of archive slots. *(inferred: the name)* |
| 0x18 | `mpTag` | `ARC_TAGID*` |  | The tags of the archives to load. *(inferred: the name)* |
| 0x20 | `mNum` | `u8` |  | The number of archives. *(inferred: the name)* |
| 0x21 | `mReqNum` | `u8` |  | The number requested. *(inferred: the name)* |
| 0x22 | `mPickedFlag` | `u8` |  | Picked by the archive manager. *(inferred: the name)* |
| 0x23 | `mTicketEnable` | `u8` |  | The ticket is valid. *(inferred: the name)* |
| 0x24 | `mPri` | `s16` |  | The load priority. *(inferred: the name)* |
| 0x26 | `mHandle` | `s16` |  | The loader's handle in `sArchiveManager`. *(inferred: the name)* |
| 0x28 | `mState` | `u8` |  | The load state. *(inferred: the name)* |
| 0x29 | `mRetFlag` | `u8` |  | The result flags. *(inferred: the name)* |

## Values

No `cArcLoaderBase` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aBase::final` (`shared/aBase.cpp`)
- `aInit::final` (`shared/aInit.cpp`)
- `aLobby::final` (`shared/aLobby.cpp`)
- `cAcquirement::cSkillDataBase::release` (`shared/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::updateLoad` (`shared/cAcquirementData.cpp`)
- `cArcLoaderBase::MyDTI::newInstance` (`shared/cArcLoader.cpp`)
- `cAsyncArc::cancelArc` (`shared/cArcLoader.cpp`)
- `cGUIClanExecutor::start` (`shared/cGUIClanExecutor.cpp`)
- `cGUIClanExecutor::~cGUIClanExecutor` (`shared/cGUIClanExecutor.cpp`)
- `cGUIContentsExecutor::release` (`shared/cGUIContentsExecutor.cpp`)
- `cMenuAreaMaster::exitMenu` (`shared/cMenuBase.cpp`)
- `cMenuAreaMaster::~cMenuAreaMaster` (`shared/cMenuBase.cpp`)
- `cQuestResourceManager::cQuestContentResource::~cQuestContentResource` (`shared/cQuestResourceManager.cpp`)
- `cQuestResourceManager::cQuestResource::~cQuestResource` (`shared/cQuestResourceManager.cpp`)
- `cpTalkPawn::~cpTalkPawn` (`shared/cpTalkPawn.cpp`)
- `sArchiveManager::addArcLoader` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::eraseArcLoader` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::moveArcLoaderErase` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::moveArcLoaderLoadFinish` (`shared/sArchiveManager.cpp`)
- `sArchiveManager::moveArcLoaderLoadReq` (`shared/sArchiveManager.cpp`)
- `sItemManager::releaseResource` (`shared/sItemManager.cpp`)
- `sMarker::finalGame` (`rCharacterEditCameraParam/sMarker.cpp`)
- `sNpcManager::loadFsmMotionArc` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::releaseCoFullMotionArc` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::releaseCoMotionArc` (`rLayout/sNpcManager.cpp`)
- and 17 more

## Related

- Base: `MtObject`
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
