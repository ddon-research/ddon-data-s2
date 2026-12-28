# `cEditParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEditParam : MtObject` |
| Size | 2128 bytes (0x850), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cEditParam.h` |
| Held by | `rCharacterEdit::mpEditParam` |
| Reached from | [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRandomRangeFace` | `f32` |  | How far a random face may vary. *(inferred: the name)* |
| 0xc | `mRandomRangeBody` | `f32` |  | How far a random body may vary. *(inferred: the name)* |
| 0x10 | `mVersion` | `u32` |  | The parameter set's version. *(inferred: the name)* |
| 0x14 | `mUnitType` | `u32` |  | The kind of character (player, pawn). *(inferred: the name)* |
| 0x18 | `mFlag` | `u32` |  | Flags. *(inferred: the name)* |
| 0x1c | `mBodyType` | `u8` |  | The body type. *(inferred: the name)* |
| 0x20 | `mHair` | `s32` |  | The hair style number. *(inferred: the name)* |
| 0x24 | `mBeard` | `s32` |  | The beard number. *(inferred: the name)* |
| 0x28 | `mMakeup` | `s32` |  | The make-up number. *(inferred: the name)* |
| 0x2c | `mScar` | `s32` |  | The scar number (`rPlPartsInfo::setScar` reads the scar parts). *(inferred: the name)* |
| 0x30 | `mVoice` | `s32` |  | The voice number. *(inferred: the name)* |
| 0x34 | `mVoicePitch` | `s32` |  | The voice pitch. *(inferred: the name)* |
| 0x38 | `mRace` | `s32` |  | The race (human or elf). *(inferred: the name)* |
| 0x3c | `mPersonality` | `s32` |  | A pawn's personality. *(inferred: the name)* |
| 0x40 | `mSpeechFreq` | `s32` |  | How often a pawn speaks. *(inferred: the name)* |
| 0x44 | `mEyePresetNo` | `s32` |  | The eye preset. *(inferred: the name)* |
| 0x48 | `mNosePresetNo` | `s32` |  | The nose preset. *(inferred: the name)* |
| 0x4c | `mMouthPresetNo` | `s32` |  | The mouth preset. *(inferred: the name)* |
| 0x50 | `mEyebrowTexNo` | `s32` |  | The eyebrow texture. *(inferred: the name)* |
| 0x54 | `mColorSkin` | `s32` |  | The skin colour. *(inferred: the name)* |
| 0x58 | `mColorHair` | `s32` |  | The hair colour. *(inferred: the name)* |
| 0x5c | `mColorBeard` | `s32` |  | The beard colour. *(inferred: the name)* |
| 0x60 | `mColorEyebrow` | `s32` |  | The eyebrow colour. *(inferred: the name)* |
| 0x64 | `mColorREye` | `s32` |  | The right eye's colour. *(inferred: the name)* |
| 0x68 | `mColorLEye` | `s32` |  | The left eye's colour. *(inferred: the name)* |
| 0x6c | `mColorMakeup` | `s32` |  | The make-up colour. *(inferred: the name)* |
| 0x70 | `mSokutoubu` | `cEditValue` | 32 | The side of the head (sokutōbu). *(inferred: the name)* |
| 0x90 | `mHitai` | `cEditValue` | 32 | The forehead (hitai). *(inferred: the name)* |
| 0xb0 | `mMimijyouge` | `cEditValue` | 32 | The ears, up and down (mimi jōge). *(inferred: the name)* |
| 0xd0 | `mKannkaku` | `cEditValue` | 32 | The spacing of the eyes (kankaku). *(inferred: the name)* |
| 0xf0 | `mMabisasijyouge` | `cEditValue` | 32 | The brow ridge, up and down (mabisashi jōge). *(inferred: the name)* |
| 0x110 | `mHanakuchijyouge` | `cEditValue` | 32 | The nose and mouth, up and down (hana kuchi jōge). *(inferred: the name)* |
| 0x130 | `mAgosakihaba` | `cEditValue` | 32 | The width of the chin (ago-saki haba). *(inferred: the name)* |
| 0x150 | `mAgozengo` | `cEditValue` | 32 | The jaw, forward and back (ago zengo). *(inferred: the name)* |
| 0x170 | `mAgosakijyouge` | `cEditValue` | 32 | The chin, up and down (ago-saki jōge). *(inferred: the name)* |
| 0x190 | `mHitomiookisa` | `cEditValue` | 32 | The size of the pupils (hitomi ōkisa). *(inferred: the name)* |
| 0x1b0 | `mMeookisa` | `cEditValue` | 32 | The size of the eyes (me ōkisa). *(inferred: the name)* |
| 0x1d0 | `mMekaiten` | `cEditValue` | 32 | The tilt of the eyes (me kaiten). *(inferred: the name)* |
| 0x1f0 | `mMayukaiten` | `cEditValue` | 32 | The tilt of the eyebrows (mayu kaiten). *(inferred: the name)* |
| 0x210 | `mMimiookisa` | `cEditValue` | 32 | The size of the ears (mimi ōkisa). *(inferred: the name)* |
| 0x230 | `mMimimuki` | `cEditValue` | 32 | The angle of the ears (mimi muki). *(inferred: the name)* |
| 0x250 | `mElfmimi` | `cEditValue` | 32 | Elf ears. *(inferred: the name)* |
| 0x270 | `mMikentakasa` | `cEditValue` | 32 | The height of the brow between the eyes (miken takasa). *(inferred: the name)* |
| 0x290 | `mMikenhaba` | `cEditValue` | 32 | The width between the eyes (miken haba). *(inferred: the name)* |
| 0x2b0 | `mHohoboneryou` | `cEditValue` | 32 | The size of the cheekbones (hohobone ryō). *(inferred: the name)* |
| 0x2d0 | `mHohobonejyouge` | `cEditValue` | 32 | The cheekbones, up and down (hohobone jōge). *(inferred: the name)* |
| 0x2f0 | `mHohoniku` | `cEditValue` | 32 | The flesh of the cheeks (hoho niku). *(inferred: the name)* |
| 0x310 | `mErahonejyouge` | `cEditValue` | 32 | The jaw's corners, up and down (erabone jōge). *(inferred: the name)* |
| 0x330 | `mErahonehaba` | `cEditValue` | 32 | The width of the jaw's corners (erabone haba). *(inferred: the name)* |
| 0x350 | `mHanajyouge` | `cEditValue` | 32 | The nose, up and down (hana jōge). *(inferred: the name)* |
| 0x370 | `mHanahaba` | `cEditValue` | 32 | The width of the nose (hana haba). *(inferred: the name)* |
| 0x390 | `mHanatakasa` | `cEditValue` | 32 | The height of the nose (hana takasa). *(inferred: the name)* |
| 0x3b0 | `mHanakakudo` | `cEditValue` | 32 | The angle of the nose (hana kakudo). *(inferred: the name)* |
| 0x3d0 | `mKuchihaba` | `cEditValue` | 32 | The width of the mouth (kuchi haba). *(inferred: the name)* |
| 0x3f0 | `mKuchiatsusa` | `cEditValue` | 32 | The thickness of the lips (kuchi atsusa). *(inferred: the name)* |
| 0x410 | `mEyebrowUVOffsetX` | `cEditValue` | 32 | The eyebrows' horizontal offset on the texture. *(inferred: the name)* |
| 0x430 | `mEyebrowUVOffsetY` | `cEditValue` | 32 | Their vertical offset. *(inferred: the name)* |
| 0x450 | `mWrinkle` | `cEditValue` | 32 | Wrinkles. *(inferred: the name)* |
| 0x470 | `mWrinkleAlbedoBlendRate` | `cEditValue` | 32 | How much the wrinkles colour the skin. *(inferred: the name)* |
| 0x490 | `mWrinkleDetailNormalPower` | `cEditValue` | 32 | How deep the wrinkles look. *(inferred: the name)* |
| 0x4b0 | `mMuscleAlbedoBlendRate` | `cEditValue` | 32 | How much the muscle shading colours the skin. *(inferred: the name)* |
| 0x4d0 | `mMuscleDetailNormalPower` | `cEditValue` | 32 | How deep the muscle shading looks. *(inferred: the name)* |
| 0x4f0 | `mHeight` | `cEditValue` | 32 | The height. *(inferred: the name)* |
| 0x510 | `mHeightScaleArmRateP` | `cEditValue` | 32 | The arms' scale as the height grows. *(inferred: the name)* |
| 0x530 | `mHeightScaleArmRateM` | `cEditValue` | 32 | The arms' scale as the height shrinks. *(inferred: the name)* |
| 0x550 | `mHeightScaleLegRateP` | `cEditValue` | 32 | The legs' scale as the height grows. *(inferred: the name)* |
| 0x570 | `mHeightScaleLegRateM` | `cEditValue` | 32 | The legs' scale as the height shrinks. *(inferred: the name)* |
| 0x590 | `mHeightScaleBodyRateP` | `cEditValue` | 32 | The body's scale as the height grows. *(inferred: the name)* |
| 0x5b0 | `mHeightScaleBodyRateM` | `cEditValue` | 32 | The body's scale as the height shrinks. *(inferred: the name)* |
| 0x5d0 | `mHeadSize` | `cEditValue` | 32 | The size of the head. *(inferred: the name)* |
| 0x5f0 | `mHeadRateP` | `cEditValue` | 32 | The head's scale as the height grows. *(inferred: the name)* |
| 0x610 | `mHeadRateM` | `cEditValue` | 32 | The head's scale as the height shrinks. *(inferred: the name)* |
| 0x630 | `mNeckOffset` | `cEditValue` | 32 | The neck's position. *(inferred: the name)* |
| 0x650 | `mNeckScale` | `cEditValue` | 32 | The neck's thickness. *(inferred: the name)* |
| 0x670 | `mUpperBodyScaleX` | `cEditValue` | 32 | The upper body's width. *(inferred: the name)* |
| 0x690 | `mUpperBodyScaleZ` | `cEditValue` | 32 | The upper body's depth. *(inferred: the name)* |
| 0x6b0 | `mBellySize` | `cEditValue` | 32 | The belly. *(inferred: the name)* |
| 0x6d0 | `mTeatScale` | `cEditValue` | 32 | The bust. *(inferred: the name)* |
| 0x6f0 | `mTekubiSize` | `cEditValue` | 32 | The size of the wrists (tekubi). *(inferred: the name)* |
| 0x710 | `mTekubiOffset` | `cEditValue` | 32 | The position of the wrists. *(inferred: the name)* |
| 0x730 | `mArmScaleYZ` | `cEditValue` | 32 | The arms' thickness. *(inferred: the name)* |
| 0x750 | `mKoshiOffset` | `cEditValue` | 32 | The position of the hips (koshi). *(inferred: the name)* |
| 0x770 | `mKoshiSize` | `cEditValue` | 32 | The size of the hips. *(inferred: the name)* |
| 0x790 | `mKoshiScale` | `cEditValue` | 32 | The scale of the hips. *(inferred: the name)* |
| 0x7b0 | `mThighScale` | `cEditValue` | 32 | The thighs. *(inferred: the name)* |
| 0x7d0 | `mAnkleOffset` | `cEditValue` | 32 | The position of the ankles. *(inferred: the name)* |
| 0x7f0 | `mFat` | `cEditValue` | 32 | Body fat. *(inferred: the name)* |
| 0x810 | `mMuscle` | `cEditValue` | 32 | Muscle. *(inferred: the name)* |
| 0x830 | `mMotionFilter` | `cEditValue` | 32 | A filter on the motions for the body shape. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 612 files of the resource classes that hold `cEditParam`; no value of `cEditParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cNetGameServer::copyEditInfo` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cNetGameServer::updateCharacterEditInfo` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cNetGameServer::updatePawnEditInfo` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cpCharacterEdit::calcMe` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::calcMimi` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::calcShitahoho` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::calcUehoho` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::getMuscle` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::updateAll` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rCharacterEdit::rCharacterEdit` (`recompilation/src/DD_ONLINE/prog/rCharacterEdit.cpp`)
- `rPlPartsInfo::setScar` (`recompilation/src/DD_ONLINE/prog/rPlPartsInfo.cpp`)
- `sGame::setContextPawn` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sSavedataExt::saveEditData` (`recompilation/src/DD_ONLINE/prog/sSavedataExt.cpp`)
- `uCharacterEdit::applyRedoUndo` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::changeTypeSex` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::charaRegistPlayer` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::checkDiffEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::checkGoldStoneSaveMove` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditParameter` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValue` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValueParameter` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getPropertyEditParameter` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- and 19 more

## Related

- Base: `MtObject`
- The resource classes: [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt.json).
