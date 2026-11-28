# `cEditParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEditParam : MtObject` |
| Size | 2128 bytes (0x850), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cEditParam.h` |
| Held by | `rCharacterEdit::mpEditParam` |
| Reached from | [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRandomRangeFace` | `f32` |  |  |
| 0xc | `mRandomRangeBody` | `f32` |  |  |
| 0x10 | `mVersion` | `u32` |  |  |
| 0x14 | `mUnitType` | `u32` |  |  |
| 0x18 | `mFlag` | `u32` |  |  |
| 0x1c | `mBodyType` | `u8` |  |  |
| 0x20 | `mHair` | `s32` |  |  |
| 0x24 | `mBeard` | `s32` |  |  |
| 0x28 | `mMakeup` | `s32` |  |  |
| 0x2c | `mScar` | `s32` |  |  |
| 0x30 | `mVoice` | `s32` |  |  |
| 0x34 | `mVoicePitch` | `s32` |  |  |
| 0x38 | `mRace` | `s32` |  |  |
| 0x3c | `mPersonality` | `s32` |  |  |
| 0x40 | `mSpeechFreq` | `s32` |  |  |
| 0x44 | `mEyePresetNo` | `s32` |  |  |
| 0x48 | `mNosePresetNo` | `s32` |  |  |
| 0x4c | `mMouthPresetNo` | `s32` |  |  |
| 0x50 | `mEyebrowTexNo` | `s32` |  |  |
| 0x54 | `mColorSkin` | `s32` |  |  |
| 0x58 | `mColorHair` | `s32` |  |  |
| 0x5c | `mColorBeard` | `s32` |  |  |
| 0x60 | `mColorEyebrow` | `s32` |  |  |
| 0x64 | `mColorREye` | `s32` |  |  |
| 0x68 | `mColorLEye` | `s32` |  |  |
| 0x6c | `mColorMakeup` | `s32` |  |  |
| 0x70 | `mSokutoubu` | `cEditValue` | 32 |  |
| 0x90 | `mHitai` | `cEditValue` | 32 |  |
| 0xb0 | `mMimijyouge` | `cEditValue` | 32 |  |
| 0xd0 | `mKannkaku` | `cEditValue` | 32 |  |
| 0xf0 | `mMabisasijyouge` | `cEditValue` | 32 |  |
| 0x110 | `mHanakuchijyouge` | `cEditValue` | 32 |  |
| 0x130 | `mAgosakihaba` | `cEditValue` | 32 |  |
| 0x150 | `mAgozengo` | `cEditValue` | 32 |  |
| 0x170 | `mAgosakijyouge` | `cEditValue` | 32 |  |
| 0x190 | `mHitomiookisa` | `cEditValue` | 32 |  |
| 0x1b0 | `mMeookisa` | `cEditValue` | 32 |  |
| 0x1d0 | `mMekaiten` | `cEditValue` | 32 |  |
| 0x1f0 | `mMayukaiten` | `cEditValue` | 32 |  |
| 0x210 | `mMimiookisa` | `cEditValue` | 32 |  |
| 0x230 | `mMimimuki` | `cEditValue` | 32 |  |
| 0x250 | `mElfmimi` | `cEditValue` | 32 |  |
| 0x270 | `mMikentakasa` | `cEditValue` | 32 |  |
| 0x290 | `mMikenhaba` | `cEditValue` | 32 |  |
| 0x2b0 | `mHohoboneryou` | `cEditValue` | 32 |  |
| 0x2d0 | `mHohobonejyouge` | `cEditValue` | 32 |  |
| 0x2f0 | `mHohoniku` | `cEditValue` | 32 |  |
| 0x310 | `mErahonejyouge` | `cEditValue` | 32 |  |
| 0x330 | `mErahonehaba` | `cEditValue` | 32 |  |
| 0x350 | `mHanajyouge` | `cEditValue` | 32 |  |
| 0x370 | `mHanahaba` | `cEditValue` | 32 |  |
| 0x390 | `mHanatakasa` | `cEditValue` | 32 |  |
| 0x3b0 | `mHanakakudo` | `cEditValue` | 32 |  |
| 0x3d0 | `mKuchihaba` | `cEditValue` | 32 |  |
| 0x3f0 | `mKuchiatsusa` | `cEditValue` | 32 |  |
| 0x410 | `mEyebrowUVOffsetX` | `cEditValue` | 32 |  |
| 0x430 | `mEyebrowUVOffsetY` | `cEditValue` | 32 |  |
| 0x450 | `mWrinkle` | `cEditValue` | 32 |  |
| 0x470 | `mWrinkleAlbedoBlendRate` | `cEditValue` | 32 |  |
| 0x490 | `mWrinkleDetailNormalPower` | `cEditValue` | 32 |  |
| 0x4b0 | `mMuscleAlbedoBlendRate` | `cEditValue` | 32 |  |
| 0x4d0 | `mMuscleDetailNormalPower` | `cEditValue` | 32 |  |
| 0x4f0 | `mHeight` | `cEditValue` | 32 |  |
| 0x510 | `mHeightScaleArmRateP` | `cEditValue` | 32 |  |
| 0x530 | `mHeightScaleArmRateM` | `cEditValue` | 32 |  |
| 0x550 | `mHeightScaleLegRateP` | `cEditValue` | 32 |  |
| 0x570 | `mHeightScaleLegRateM` | `cEditValue` | 32 |  |
| 0x590 | `mHeightScaleBodyRateP` | `cEditValue` | 32 |  |
| 0x5b0 | `mHeightScaleBodyRateM` | `cEditValue` | 32 |  |
| 0x5d0 | `mHeadSize` | `cEditValue` | 32 |  |
| 0x5f0 | `mHeadRateP` | `cEditValue` | 32 |  |
| 0x610 | `mHeadRateM` | `cEditValue` | 32 |  |
| 0x630 | `mNeckOffset` | `cEditValue` | 32 |  |
| 0x650 | `mNeckScale` | `cEditValue` | 32 |  |
| 0x670 | `mUpperBodyScaleX` | `cEditValue` | 32 |  |
| 0x690 | `mUpperBodyScaleZ` | `cEditValue` | 32 |  |
| 0x6b0 | `mBellySize` | `cEditValue` | 32 |  |
| 0x6d0 | `mTeatScale` | `cEditValue` | 32 |  |
| 0x6f0 | `mTekubiSize` | `cEditValue` | 32 |  |
| 0x710 | `mTekubiOffset` | `cEditValue` | 32 |  |
| 0x730 | `mArmScaleYZ` | `cEditValue` | 32 |  |
| 0x750 | `mKoshiOffset` | `cEditValue` | 32 |  |
| 0x770 | `mKoshiSize` | `cEditValue` | 32 |  |
| 0x790 | `mKoshiScale` | `cEditValue` | 32 |  |
| 0x7b0 | `mThighScale` | `cEditValue` | 32 |  |
| 0x7d0 | `mAnkleOffset` | `cEditValue` | 32 |  |
| 0x7f0 | `mFat` | `cEditValue` | 32 |  |
| 0x810 | `mMuscle` | `cEditValue` | 32 |  |
| 0x830 | `mMotionFilter` | `cEditValue` | 32 |  |

## Where the code reads it

- `cEditParam::MyDTI::newInstance` (`shared/cEditParam.cpp`)
- `cNetGameServer::copyEditInfo` (`shared/cNetGameServer.cpp`)
- `cNetGameServer::updateCharacterEditInfo` (`shared/cNetGameServer.cpp`)
- `cNetGameServer::updatePawnEditInfo` (`shared/cNetGameServer.cpp`)
- `rCharacterEdit::rCharacterEdit` (`rCharacterEdit/rCharacterEdit.cpp`)
- `sSavedataExt::saveEditData` (`shared/sSavedataExt.cpp`)
- `uCharacterEdit::applyRedoUndo` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::checkDiffEditParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::checkGoldStoneSaveMove` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParameter` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValue` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValueParameter` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::getPropertyEditParameter` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::randamFace` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::searchDiffEditParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterEdit::setParlorEditParam` (`shared/uCharacterEdit.cpp`)
- `uEditSaveLoadFlow::setEditParam` (`rCharacterEditCameraParam/uEditSaveLoadFlow.cpp`)
- `uGUICharaEditPartsWrap::cPartsColorEye::evInputPartsOpen` (`rCharacterEditCameraParam/uGUICharaEditPartsWrap.cpp`)
- `uGUICharacterEdit::evInputEditDefault` (`rCharacterEditCameraParam/uGUICharacterEdit.cpp`)
- `uGUICharacterEdit::moveSaveLoad` (`rCharacterEditCameraParam/uGUICharacterEdit.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md)

<!-- data-model:generated end -->
