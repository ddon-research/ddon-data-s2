# `cOutlineParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOutlineParam : MtObject` |
| Size | 928 bytes (0x3a0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOutlineParamList.h` |
| Reached from | [`rOutlineParamList`](../../resource-classes/game-data-other/rOutlineParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPriority` | `u32` |  | Which effect wins when several apply. *(inferred: the name)* |
| 0xc | `mFrame` | `f32` |  | The effect's length in frames. *(inferred: the name)* |
| 0x10 | `mIsLoop` | `bool` |  | It loops. *(inferred: the name)* |
| 0x11 | `mIsOWAgain` | `bool` |  | It may overwrite itself again. *(inferred: the name)* |
| 0x14 | `mEndFrame` | `u32` |  | The frame it ends. *(inferred: the name)* |
| 0x18 | `mWeatherRate` | `f32` |  | How much the weather scales it. *(inferred: the name)* |
| 0x1c | `mOutlineBlendType` | `u32` |  | How the outline blends. *(inferred: the name)* |
| 0x20 | `mOutlineColorType` | `u32` |  | The kind of outline colour. *(inferred: the name)* |
| 0x30 | `mOutlineOColor` | `nDDOUtility::cKeyFrameValueColor` |  | The outer colour over time. *(inferred: the name)* |
| 0x140 | `mOutlineIColor` | `nDDOUtility::cKeyFrameValueColor` |  | The inner colour over time. *(inferred: the name)* |
| 0x250 | `mOutlineBalanceOffset` | `nDDOUtility::cKeyFrameValueF32` |  | The balance offset over time. *(inferred: the name)* |
| 0x2a0 | `mOutlineBalanceScale` | `nDDOUtility::cKeyFrameValueF32` |  | The balance scale over time. *(inferred: the name)* |
| 0x2f0 | `mOutlineBalance` | `nDDOUtility::cKeyFrameValueF32` |  | The inner-outer balance over time. *(inferred: the name)* |
| 0x340 | `mIsUseShaderParam` | `bool` |  | It also drives a shader mode. *(inferred: the name)* |
| 0x344 | `mShaderMode` | `u32` |  | That shader mode. *(inferred: the name)* |
| 0x348 | `mShaderBlendRate` | `f32` |  | The shader's blend rate. *(inferred: the name)* |
| 0x350 | `mShaderBasePower` | `nDDOUtility::cKeyFrameValueF32` |  | The shader's base power over time. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cOutlineParam`; no value of `cOutlineParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cOutlineCtrl::request` (`recompilation/src/DD_ONLINE/prog/rOutlineParamList.cpp`)
- `cpOcdCtrl::setupOcdCycleEffect` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `rOutlineParamList::getParam` (`recompilation/src/DD_ONLINE/prog/rOutlineParamList.cpp`)
- `sEffectExt::getOutlineParam` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rOutlineParamList`](../../resource-classes/game-data-other/rOutlineParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOutlineParamList`](../../resource-classes/game-data-other/rOutlineParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/effect_common/param/outline.olp.json`](/client/02030004-v2/effect_common/param/outline.olp.json).
