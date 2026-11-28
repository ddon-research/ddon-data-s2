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
| 0x8 | `mPriority` | `u32` |  |  |
| 0xc | `mFrame` | `f32` |  |  |
| 0x10 | `mIsLoop` | `bool` |  |  |
| 0x11 | `mIsOWAgain` | `bool` |  |  |
| 0x14 | `mEndFrame` | `u32` |  |  |
| 0x18 | `mWeatherRate` | `f32` |  |  |
| 0x1c | `mOutlineBlendType` | `u32` |  |  |
| 0x20 | `mOutlineColorType` | `u32` |  |  |
| 0x30 | `mOutlineOColor` | `nDDOUtility::cKeyFrameValueColor` |  |  |
| 0x140 | `mOutlineIColor` | `nDDOUtility::cKeyFrameValueColor` |  |  |
| 0x250 | `mOutlineBalanceOffset` | `nDDOUtility::cKeyFrameValueF32` |  |  |
| 0x2a0 | `mOutlineBalanceScale` | `nDDOUtility::cKeyFrameValueF32` |  |  |
| 0x2f0 | `mOutlineBalance` | `nDDOUtility::cKeyFrameValueF32` |  |  |
| 0x340 | `mIsUseShaderParam` | `bool` |  |  |
| 0x344 | `mShaderMode` | `u32` |  |  |
| 0x348 | `mShaderBlendRate` | `f32` |  |  |
| 0x350 | `mShaderBasePower` | `nDDOUtility::cKeyFrameValueF32` |  |  |

## Where the code reads it

- `cOutlineCtrl::request` (`shared/rOutlineParamList.cpp`)
- `cOutlineParam::MyDTI::newInstance` (`shared/rOutlineParamList.cpp`)
- `cpOcdCtrl::setupOcdCycleEffect` (`shared/cpOcdCtrl.cpp`)
- `rOutlineParamList::getParam` (`shared/rOutlineParamList.cpp`)
- `sEffectExt::getOutlineParam` (`shared/sEffectExt.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOutlineParamList`](../../resource-classes/game-data-other/rOutlineParamList.md)

<!-- data-model:generated end -->
