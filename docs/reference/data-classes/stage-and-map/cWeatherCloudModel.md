# `cWeatherCloudModel`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherCloudModel : cWeatherObjectRes : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Held by | `cWeatherParamInfo::mClouds` |
| Reached from | [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpModel` | `res_ptr<rModel>` | 8 |  |
| 0x10 | `mColorType` | `u32` |  |  |
| 0x14 | `mSunColorScale` | `f32` |  |  |
| 0x18 | `mSaturationScale` | `f32` |  |  |
| 0x1c | `mIntensityScale` | `f32` |  |  |
| 0x20 | `mFogMulRate` | `f32` |  |  |
| 0x24 | `mFogAddRate` | `f32` |  |  |
| 0x28 | `mViewType` | `u32` |  |  |

## Where the code reads it

- `cWeatherCloudModel::MyDTI::newInstance` (`shared/rWeatherInfo.cpp`)
- `nDDOIO::readMtArray` (`shared/rWeatherInfo.cpp`)
- `save` (`derived/rWeatherParamInfoTbl.save.cpp`)
- `~MtTypedArray` (`shared/rWeatherInfo.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md)

<!-- data-model:generated end -->
