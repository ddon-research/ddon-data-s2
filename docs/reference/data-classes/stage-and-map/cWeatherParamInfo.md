# `cWeatherParamInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherParamInfo : cWeatherObjectRes : MtObject` |
| Size | 240 bytes (0xf0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Reached from | [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mWeatherParam` | `cWeatherParam` | 96 |  |
| 0x70 | `mWeatherID` | `s32` |  |  |
| 0x74 | `mWeatherSoundVolume` | `f32` |  |  |
| 0x78 | `mWeatherStarIntensity` | `f32` |  |  |
| 0x7c | `mLightMainIntensityScale` | `f32` |  |  |
| 0x80 | `mLightMainSatuationScale` | `f32` |  |  |
| 0x90 | `mLightSubDayColor` | `MtVector3` | 16 |  |
| 0xa0 | `mLightHemiDayColor` | `MtVector3` | 16 |  |
| 0xb0 | `mLightHemiDayRevColor` | `MtVector3` | 16 |  |
| 0xc0 | `mpFogParam` | `res_ptr<rWeatherFogInfo>` | 8 |  |
| 0xc8 | `mpSoundReq` | `res_ptr<rSoundRequest>` | 8 |  |
| 0xd0 | `mClouds` | `MtTypedArray<cWeatherCloudModel>` | 32 |  |

## Enums

### `cWeatherParamInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 12 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cWeatherParamInfo::MyDTI::newInstance` (`shared/rWeatherInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rWeatherInfo.cpp`)
- `getDataNum` (`shared/rWeatherInfo.cpp`)
- `load` (`shared/rWeatherInfo.cpp`)
- `loadCore` (`shared/rWeatherInfo.cpp`)
- `rWeatherParamInfoTbl::loadData` (`shared/rWeatherInfo.cpp`)
- `sWeatherManager::initWeatherCloudSub` (`rLayout/sWeatherManager.cpp`)
- `sWeatherManager::setWeatherID` (`rLayout/sWeatherManager.cpp`)
- `save` (`derived/rWeatherParamInfoTbl.save.cpp`)
- `~rTbl2` (`shared/rWeatherInfo.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md)

<!-- data-model:generated end -->
