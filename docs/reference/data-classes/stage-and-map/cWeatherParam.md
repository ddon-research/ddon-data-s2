# `cWeatherParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherParam : cWeatherObjectRes : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Held by | `cWeatherParamInfo::mWeatherParam` |
| Reached from | [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mSunColor` | `MtVector3` | 16 |  |
| 0x20 | `mMieScattering` | `MtVector3` | 16 |  |
| 0x30 | `mMieDensity` | `f32` |  |  |
| 0x34 | `mCloudHeight` | `f32` |  |  |
| 0x38 | `mCloudiness` | `f32` |  |  |
| 0x3c | `mCloudThickness` | `f32` |  |  |
| 0x40 | `mCloudScattering` | `f32` |  |  |
| 0x44 | `mCloudEccentricity` | `f32` |  |  |
| 0x48 | `mMoonLRate` | `f32` |  |  |
| 0x4c | `mSunIntensityRate` | `f32` |  |  |
| 0x50 | `mEnvMapBaseScale` | `f32` |  |  |
| 0x54 | `mFogDensity` | `f32` |  |  |

## Where the code reads it

- `cWeatherParam::MyDTI::newInstance` (`shared/rWeatherInfo.cpp`)
- `save` (`derived/rWeatherParamInfoTbl.save.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md)

<!-- data-model:generated end -->
