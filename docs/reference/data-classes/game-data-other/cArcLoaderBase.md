# `cArcLoaderBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cArcLoaderBase : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cArcLoader.h` |
| Held by | `aStage::mArcTicket`, `aStage::mEvArcTicket`, `aStage::mLotArcTicket`, `aStage::mTelopArcTicket`, `cpCharacterEdit::mArcTicket`, `cpEquip::stRequestArc::mTicket` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md), [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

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

The reconstruction's own `load` ran over 2,087 files of the resource classes that hold `cArcLoaderBase`; no value of `cArcLoaderBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aBase::final` (`recompilation/src/DD_ONLINE/prog/aBase.cpp`)
- `aInit::final` (`recompilation/src/DD_ONLINE/prog/aInit.cpp`)
- `aInit::load` (`recompilation/src/DD_ONLINE/prog/aInit.cpp`)
- `aLobby::final` (`recompilation/src/DD_ONLINE/prog/aLobby.cpp`)
- `aLogo::final` (`recompilation/src/DD_ONLINE/prog/aLogo.cpp`)
- `aLogo::load` (`recompilation/src/DD_ONLINE/prog/aLogo.cpp`)
- `aMenu::load` (`recompilation/src/DD_ONLINE/prog/aMenu.cpp`)
- `aTitle::final` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `aTitle::load` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `cAcquirement::cSkillDataBase::load` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::release` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAcquirement::cSkillDataBase::updateLoad` (`recompilation/src/DD_ONLINE/prog/cAcquirementData.cpp`)
- `cAsyncArc::cancelArc` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cAsyncArc::releaseArc` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cGUIClanExecutor::start` (`recompilation/src/DD_ONLINE/prog/cGUIClanExecutor.cpp`)
- `cGUIClanExecutor::~cGUIClanExecutor` (`recompilation/src/DD_ONLINE/prog/cGUIClanExecutor.cpp`)
- `cGUIContentsExecutor::release` (`recompilation/src/DD_ONLINE/prog/cGUIContentsExecutor.cpp`)
- `cMenuAreaMaster::exitMenu` (`recompilation/src/DD_ONLINE/prog/cMenuBase.cpp`)
- `cMenuAreaMaster::initAreaMaster` (`recompilation/src/DD_ONLINE/prog/cMenuBase.cpp`)
- `cMenuAreaMaster::~cMenuAreaMaster` (`recompilation/src/DD_ONLINE/prog/cMenuBase.cpp`)
- `cQuestResourceManager::cQuestContentResource::~cQuestContentResource` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::cQuestResource::~cQuestResource` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cTagArcLoad::setupArcLoad` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cTalkStateClanBaseManage::finalize` (`recompilation/src/DD_ONLINE/prog/cTalkStateClanBaseManage.cpp`)
- `cTalkStateJobMaster::~cTalkStateJobMaster` (`recompilation/src/DD_ONLINE/prog/cTalkStateJobMaster.cpp`)
- and 48 more

## Related

- Base: `MtObject`
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md), [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
