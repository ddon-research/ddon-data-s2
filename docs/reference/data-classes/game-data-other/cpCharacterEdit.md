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
| 0x50 | `mUpdateBodyReq` | `bool` |  |  |
| 0x51 | `mUpdateHairReq` | `bool` |  |  |
| 0x52 | `mUpdateBeardReq` | `bool` |  |  |
| 0x53 | `mUpdateEyePresetReq` | `bool` |  |  |
| 0x54 | `mUpdateNosePresetReq` | `bool` |  |  |
| 0x55 | `mUpdateMouthPresetReq` | `bool` |  |  |
| 0x56 | `mUpdateEyebrowReq` | `bool` |  |  |
| 0x57 | `mUpdateMakeupReq` | `bool` |  |  |
| 0x58 | `mUpdateScarReq` | `bool` |  |  |
| 0x59 | `mUpdateVoiceReq` | `bool` |  |  |
| 0x5a | `mUpdateAllReq` | `bool` |  |  |
| 0x60 | `callbackSetupVoice` | `cDelegate_0<void>` | 24 |  |
| 0x78 | `mpBodyModel` | `uModel*` |  |  |
| 0x80 | `mpMakeupModel` | `uModel*` |  |  |
| 0x88 | `mpHairModel` | `uModel*` |  |  |
| 0x90 | `mpBeardModel` | `uModel*` |  |  |
| 0x98 | `mpResource` | `rCharacterEdit*` |  |  |
| 0xa0 | `mpMuscleConstRes` | `rCharacterEditMuscle*` |  |  |
| 0xa8 | `mpOrgJointPresetRes` | `rFacialEditJointPreset*` |  |  |
| 0xb0 | `mpFacialEditJointPreset` | `rFacialEditJointPreset* [3]` |  |  |
| 0xc8 | `mpColorDef` | `rCharacterEditColorDef* [3]` |  |  |
| 0xe0 | `mpEquip` | `cpEquip*` |  |  |
| 0xe8 | `mpCnsEdit` | `uCnsEdit* [134]` |  |  |
| 0x518 | `mpCnsScaleFix` | `uCnsScaleFix* [12]` |  |  |
| 0x578 | `mpEyebrowTex` | `rTexture*` |  |  |
| 0x580 | `mpMakeupTex` | `rTexture*` |  |  |
| 0x588 | `mpScarTex` | `rTexture*` |  |  |
| 0x590 | `mpVoice` | `rSoundRequest*` |  |  |
| 0x598 | `mpVoiceStream` | `rSoundStreamRequest*` |  |  |
| 0x5a0 | `mArcTicket` | `TICKET[9]` | 432 |  |
| 0x5e8 | `mArcLoadReq` | `bool[9]` |  |  |
| 0x5f1 | `mIsArcReady` | `bool[9]` |  |  |
| 0x5fc | `mRequestedNo` | `u32[9]` |  |  |
| 0x620 | `mLoadMode` | `u32` |  |  |
| 0x624 | `mIsBaking` | `bool` |  |  |
| 0x625 | `mSleep` | `bool` |  |  |
| 0x628 | `mSleepRno` | `u32` |  |  |
| 0x62c | `mSleepTimer` | `u32` |  |  |
| 0x630 | `mpJobFatAdjust` | `rFatAdjust*` |  |  |
| 0x638 | `mpCustomFatAdjust` | `rFatAdjust*` |  |  |
| 0x640 | `mpEventFatAdjust` | `rFatAdjust*` |  |  |
| 0x650 | `mFatAdjust` | `MtVector3` | 16 |  |
| 0x660 | `mFatAdjustTrans` | `MtVector3` | 16 |  |
| 0x670 | `mFatAdjustBlend` | `f32` |  |  |
| 0x674 | `mThreshold` | `f32` |  |  |
| 0x678 | `mHeightScale` | `f32` |  |  |
| 0x67c | `mHeadScale` | `f32` |  |  |
| 0x680 | `mFlag` | `u32` |  |  |
| 0x684 | `mIsmNeedUpdateMatrixRetry` | `bool` |  |  |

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
