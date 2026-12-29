# `cpCharacterEdit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpCharacterEdit : cpComponent : MtObject` |
| Size | 1680 bytes (0x690), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cpCharacterEdit.h` |
| Reached from | [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50 | `mUpdateBodyReq` | `bool` |  | A request to update the body *(inferred: the name)*. |
| 0x51 | `mUpdateHairReq` | `bool` |  | A request to update the hair *(inferred: the name)*. |
| 0x52 | `mUpdateBeardReq` | `bool` |  | A request to update the beard *(inferred: the name)*. |
| 0x53 | `mUpdateEyePresetReq` | `bool` |  | A request to update the eyes' preset *(inferred: the name)*. |
| 0x54 | `mUpdateNosePresetReq` | `bool` |  | A request to update the nose's preset *(inferred: the name)*. |
| 0x55 | `mUpdateMouthPresetReq` | `bool` |  | A request to update the mouth's preset *(inferred: the name)*. |
| 0x56 | `mUpdateEyebrowReq` | `bool` |  | A request to update the eyebrows *(inferred: the name)*. |
| 0x57 | `mUpdateMakeupReq` | `bool` |  | A request to update the make-up *(inferred: the name)*. |
| 0x58 | `mUpdateScarReq` | `bool` |  | A request to update the scar *(inferred: the name)*. |
| 0x59 | `mUpdateVoiceReq` | `bool` |  | A request to update the voice *(inferred: the name)*. |
| 0x5a | `mUpdateAllReq` | `bool` |  | A request to update everything *(inferred: the name)*. |
| 0x60 | `callbackSetupVoice` | `cDelegate_0<void>` | 24 | Called once the voice's files are in place (`cpCharacterEdit::setupVoice`). |
| 0x78 | `mpBodyModel` | `uModel*` |  | The body that is edited; `cpCharacterEdit::updateBody` gives it the man's or the woman's model. |
| 0x80 | `mpMakeupModel` | `uModel*` |  | The model that carries the make-up *(inferred: the name)*. |
| 0x88 | `mpHairModel` | `uModel*` |  | The hair's model (`cpCharacterEdit::setupHair`). |
| 0x90 | `mpBeardModel` | `uModel*` |  | The beard's model (`cpCharacterEdit::setupBeard`). |
| 0x98 | `mpResource` | `rCharacterEdit*` |  | The character's choices, which the component applies (`cpCharacterEdit::setResource`). |
| 0xa0 | `mpMuscleConstRes` | `rCharacterEditMuscle*` |  | The muscle table of the body type: how fat and muscle scale each joint (`cpCharacterEdit::getMuscle`). |
| 0xa8 | `mpOrgJointPresetRes` | `rFacialEditJointPreset*` |  | The face as modelled, with which each preset is compared (`cpCharacterEdit::calcFacialEdit`). |
| 0xb0 | `mpFacialEditJointPreset` | `rFacialEditJointPreset* [3]` |  | The presets chosen for the eyes, the nose and the mouth (`cpCharacterEdit::calcFacialEdit`). |
| 0xc8 | `mpColorDef` | `rCharacterEditColorDef* [3]` |  | The colour tables of the skin, the hair and the make-up (`cpCharacterEdit::updateBody`). |
| 0xe0 | `mpEquip` | `cpEquip*` |  | The equipment component, which takes over the hair's model (`cpCharacterEdit::setupHair`). |
| 0xe8 | `mpCnsEdit` | `uCnsEdit* [134]` |  | One constraint per edited joint: the body's first, the face's from index 69. |
| 0x518 | `mpCnsScaleFix` | `uCnsScaleFix* [12]` |  | Twelve constraints that correct a joint's scale *(inferred: the class's name)*. |
| 0x578 | `mpEyebrowTex` | `rTexture*` |  | The eyebrows' texture (`cpCharacterEdit::setupEyebrow`). |
| 0x580 | `mpMakeupTex` | `rTexture*` |  | The make-up's texture (`cpCharacterEdit::setupMakeup`). |
| 0x588 | `mpScarTex` | `rTexture*` |  | The scar's texture (`cpCharacterEdit::setupScar`). |
| 0x590 | `mpVoice` | `rSoundRequest*` |  | The voice's sound requests (`cpCharacterEdit::setupVoice`). |
| 0x598 | `mpVoiceStream` | `rSoundStreamRequest*` |  | The voice's streamed lines; for a pawn only (`cpCharacterEdit::setupVoice`). |
| 0x5a0 | `mArcTicket` | `TICKET[9]` | 432 | The load tickets of nine archives, in the order hair, beard, eyebrows, make-up, scar, eyes, nose, mouth and voice (`cpCharacterEdit::waitArcLoad`). |
| 0x5e8 | `mArcLoadReq` | `bool[9]` |  | Per archive: a load is under way (`cpCharacterEdit::isLoading`). |
| 0x5f1 | `mIsArcReady` | `bool[9]` |  | Per archive: the load has ended (`cpCharacterEdit::waitArcLoad`). |
| 0x5fc | `mRequestedNo` | `u32[9]` |  | Per archive: the number of the hair, beard and so on that was asked for. |
| 0x620 | `mLoadMode` | `u32` |  | The mode in which the archive manager creates the resources; 0x80 at the start. |
| 0x624 | `mIsBaking` | `bool` |  | Whether the model is made for baking *(inferred: the name)*; `cpCharacterEdit::updateBody` then leaves out the woman's body chain. |
| 0x625 | `mSleep` | `bool` |  | Whether the component rests *(inferred: the name)*; a new body model clears it. |
| 0x628 | `mSleepRno` | `u32` |  | The step of resting *(inferred: the name)*. |
| 0x62c | `mSleepTimer` | `u32` |  | A timer for resting *(inferred: the name)*. |
| 0x630 | `mpJobFatAdjust` | `rFatAdjust*` |  | The fat correction for the jobs' equipment, from `character_edit_common` *(the use is inferred from the name)*. |
| 0x638 | `mpCustomFatAdjust` | `rFatAdjust*` |  | The fat correction for custom equipment, from the same archive *(the use is inferred from the name)*. |
| 0x640 | `mpEventFatAdjust` | `rFatAdjust*` |  | The fat correction for events, from the same archive *(the use is inferred from the name)*. |
| 0x650 | `mFatAdjust` | `MtVector3` | 16 | The fat correction's rotation *(inferred: its table, [`cFatAdjust`](../game-data-tables/cFatAdjust.md), holds a rotation and a translation, and the member starts at 0)*. |
| 0x660 | `mFatAdjustTrans` | `MtVector3` | 16 | The fat correction's shift *(inferred: the name)*. |
| 0x670 | `mFatAdjustBlend` | `f32` |  | How much of the correction applies *(inferred: the name)*. |
| 0x674 | `mThreshold` | `f32` |  | A threshold, 0 at the start; what it limits is not read. |
| 0x678 | `mHeightScale` | `f32` |  | A scale for the body's height, 1 at the start *(inferred: the name)*. |
| 0x67c | `mHeadScale` | `f32` |  | Multiplies the scale of every face joint (`cpCharacterEdit::adjustFacial`); 1 at the start. |
| 0x680 | `mFlag` | `u32` |  | Flags; bit 0 is `FLAG_SET_RESOURCE_IGNORE_NULL`. |
| 0x684 | `mIsmNeedUpdateMatrixRetry` | `bool` |  | Whether the matrices need another update *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 2 files of the resource classes that hold `cpCharacterEdit`; no value of `cpCharacterEdit` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCamImpLock::moveSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameLock.cpp`)
- `cCamImpTps::moveSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameTps.cpp`)
- `cpBakeJointHuman::initBake` (`recompilation/src/DD_ONLINE/prog/cpBakeJointHuman.cpp`)
- `cpBakeJointHuman::setRenewalEnvelope` (`recompilation/src/DD_ONLINE/prog/cpBakeJointHuman.cpp`)
- `rPlPartsInfo::setScar` (`recompilation/src/DD_ONLINE/prog/rPlPartsInfo.cpp`)
- `sAIPawnSys::createPawnWarpEpv` (`recompilation/src/DD_ONLINE/prog/sAIPawnSys.cpp`)
- `sBakingJointOrder::execBakeQueue` (`recompilation/src/DD_ONLINE/prog/sBakingJointOrder.cpp`)
- `sSoundExt::requestPresetChatVoice` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- `uCharacterEdit::loadEditData` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uDDOActorModelPl::createComponent` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::isOkMrlCtrl` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::uDDOActorModelPl` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uHuman::createComponent` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::reqBaphometWarpEffect` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::setupComponentPtr` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uMockUpModel::createComponent` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uMockUpModel::setupComponentPtr` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)

## Related

- Base: [`cpComponent`](cpComponent.md)
- The resource class: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
