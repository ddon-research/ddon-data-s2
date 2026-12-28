# `cEditValue`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEditValue : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cEditParam.h` |
| Held by | `cEditParam::mAgosakihaba`, `cEditParam::mAgosakijyouge`, `cEditParam::mAgozengo`, `cEditParam::mAnkleOffset`, `cEditParam::mArmScaleYZ`, `cEditParam::mBellySize`, `cEditParam::mElfmimi`, `cEditParam::mErahonehaba`, `cEditParam::mErahonejyouge`, `cEditParam::mEyebrowUVOffsetX`, `cEditParam::mEyebrowUVOffsetY`, `cEditParam::mFat`, `cEditParam::mHanahaba`, `cEditParam::mHanajyouge`, `cEditParam::mHanakakudo`, `cEditParam::mHanakuchijyouge`, `cEditParam::mHanatakasa`, `cEditParam::mHeadRateM`, `cEditParam::mHeadRateP`, `cEditParam::mHeadSize`, `cEditParam::mHeight`, `cEditParam::mHeightScaleArmRateM`, `cEditParam::mHeightScaleArmRateP`, `cEditParam::mHeightScaleBodyRateM`, `cEditParam::mHeightScaleBodyRateP`, `cEditParam::mHeightScaleLegRateM`, `cEditParam::mHeightScaleLegRateP`, `cEditParam::mHitai`, `cEditParam::mHitomiookisa`, `cEditParam::mHohobonejyouge`, `cEditParam::mHohoboneryou`, `cEditParam::mHohoniku`, `cEditParam::mKannkaku`, `cEditParam::mKoshiOffset`, `cEditParam::mKoshiScale`, `cEditParam::mKoshiSize`, `cEditParam::mKuchiatsusa`, `cEditParam::mKuchihaba`, `cEditParam::mMabisasijyouge`, `cEditParam::mMayukaiten`, `cEditParam::mMekaiten`, `cEditParam::mMeookisa`, `cEditParam::mMikenhaba`, `cEditParam::mMikentakasa`, `cEditParam::mMimijyouge`, `cEditParam::mMimimuki`, `cEditParam::mMimiookisa`, `cEditParam::mMotionFilter`, `cEditParam::mMuscle`, `cEditParam::mMuscleAlbedoBlendRate`, `cEditParam::mMuscleDetailNormalPower`, `cEditParam::mNeckOffset`, `cEditParam::mNeckScale`, `cEditParam::mSokutoubu`, `cEditParam::mTeatScale`, `cEditParam::mTekubiOffset`, `cEditParam::mTekubiSize`, `cEditParam::mThighScale`, `cEditParam::mUpperBodyScaleX`, `cEditParam::mUpperBodyScaleZ`, `cEditParam::mWrinkle`, `cEditParam::mWrinkleAlbedoBlendRate`, `cEditParam::mWrinkleDetailNormalPower` |
| Reached from | [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDefault` | `f32` |  | The slider's default. *(inferred: the name)* |
| 0xc | `mMin` | `f32` |  | Its lowest value. *(inferred: the name)* |
| 0x10 | `mMax` | `f32` |  | Its highest value. *(inferred: the name)* |
| 0x14 | `mFlag` | `u32` |  | Its flags. *(inferred: the name)* |
| 0x18 | `mDiv` | `s16` |  | The steps between `mMin` and `mMax`. *(inferred: the name)* |
| 0x1c | `mValue` | `f32` |  | The value set. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 612 files of the resource classes that hold `cEditValue`; no value of `cEditValue` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `uCharacterEdit::checkDiffEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValue` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::getEditValueParameter` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEdit::searchDiffEditParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setMsgNumStr` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharacterEdit::getSliderPosFromVal` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)

## Related

- Base: `MtObject`
- The resource classes: [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEdit`](../../resource-classes/game-data-other/rCharacterEdit.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/body/body_0000_00.edt.json).
