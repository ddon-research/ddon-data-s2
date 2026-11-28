# `cDayNightColorFogParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDayNightColorFogParam : cWeatherObjectRes : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/DD_ONLINE/prog/uSkyFog.h` |
| Held by | `rStageCustomPartsEx::ColorFog::mBase`, `rStageCustomPartsEx::ColorFog::mNight` |
| Reached from | [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mHeightStart` | `f32` |  |  |
| 0xc | `mHeightEnd` | `f32` |  |  |
| 0x10 | `mHeightDensity` | `f32` |  |  |
| 0x20 | `mHeightColor` | `MtVector3` | 16 |  |
| 0x30 | `mStart` | `f32` |  |  |
| 0x34 | `mEnd` | `f32` |  |  |
| 0x38 | `mDensity` | `f32` |  |  |
| 0x40 | `mColor` | `MtVector3` | 16 |  |
| 0x50 | `mDiffuseBlendFactor` | `f32` |  |  |
| 0x54 | `mIsEnable` | `bool` |  |  |
| 0x58 | `mSupplementFrame` | `f32` |  |  |
| 0x5c | `mId` | `s32` |  |  |
| 0x60 | `mKind` | `u32` |  |  |

## Enums

### `cDayNightColorFogParam::DAY_NIGHT_FOG_KIND`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DNFK_NONE` | 0 |  |
| `DNFK_RESOURCE` | 1 |  |
| `DNFK_WEATHER` | 2 |  |
| `DNFK_PARTS` | 3 |  |
| `DNFK_NUM` | 4 |  |

## Where the code reads it

- `aStage::getColorFogPD` (`shared/aStage.cpp`)
- `cDayNightColorFogParam::MyDTI::newInstance` (`shared/uSkyFog.cpp`)
- `sWeatherManager::getCustomDayNightColorFog` (`rLayout/sWeatherManager.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md)

<!-- data-model:generated end -->
