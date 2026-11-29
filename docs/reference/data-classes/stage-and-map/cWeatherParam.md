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
| 0x10 | `mSunColor` | `MtVector3` | 16 | The sun's colour. |
| 0x20 | `mMieScattering` | `MtVector3` | 16 | Mie scattering per colour, the haze around the sun. |
| 0x30 | `mMieDensity` | `f32` |  | Its density. |
| 0x34 | `mCloudHeight` | `f32` |  | The clouds' height. |
| 0x38 | `mCloudiness` | `f32` |  | How much of the sky is cloud. |
| 0x3c | `mCloudThickness` | `f32` |  | The clouds' thickness. |
| 0x40 | `mCloudScattering` | `f32` |  | The light the clouds scatter. |
| 0x44 | `mCloudEccentricity` | `f32` |  | The phase function's eccentricity for the clouds *(inferred: the scattering term)*. |
| 0x48 | `mMoonLRate` | `f32` |  | A rate on the moon's light *(inferred: the name)*. |
| 0x4c | `mSunIntensityRate` | `f32` |  | A rate on the sun's intensity. |
| 0x50 | `mEnvMapBaseScale` | `f32` |  | A scale on the environment map. |
| 0x54 | `mFogDensity` | `f32` |  | The fog's density. |

## Values

No `cWeatherParam` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cWeatherParam::MyDTI::newInstance` (`shared/rWeatherInfo.cpp`)
- `save` (`derived/rWeatherParamInfoTbl.save.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
