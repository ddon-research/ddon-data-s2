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
| 0x10 | `mWeatherParam` | `cWeatherParam` | 96 | The sky and cloud parameters. |
| 0x70 | `mWeatherID` | `s32` |  | The weather: 1, 2 or 3; a table has one record per weather (182 over 64 files) *(ddon-extractor's names for the weathers are a lead: fair, cloudy, rain)*. |
| 0x74 | `mWeatherSoundVolume` | `f32` |  | The weather sound's volume: 1 (weather 1), 0.5 or 0 *(the values)*. |
| 0x78 | `mWeatherStarIntensity` | `f32` |  | The stars' brightness: 30 or 1 *(the values)*. |
| 0x7c | `mLightMainIntensityScale` | `f32` |  | A scale on the main light: 1.26 to 3.6. |
| 0x80 | `mLightMainSatuationScale` | `f32` |  | A scale on its saturation (the source's spelling); always 1. |
| 0x90 | `mLightSubDayColor` | `MtVector3` | 16 | The sub light's colour by day *(inferred: the name)*. |
| 0xa0 | `mLightHemiDayColor` | `MtVector3` | 16 | The hemisphere light's colour by day *(inferred: the name)*. |
| 0xb0 | `mLightHemiDayRevColor` | `MtVector3` | 16 | Its opposite colour by day *(inferred: the name)*. |
| 0xc0 | `mpFogParam` | `res_ptr<rWeatherFogInfo>` | 8 | The weather's fog (`rWeatherFogInfo`). |
| 0xc8 | `mpSoundReq` | `res_ptr<rSoundRequest>` | 8 | The weather's sound (`rSoundRequest`). |
| 0xd0 | `mClouds` | `MtTypedArray<cWeatherCloudModel>` | 32 | The cloud models. |

## Enums

### `cWeatherParamInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 12 | The version the load requires, 12. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWeatherParamInfo` records: 182 records in 64 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWeatherID` | 0x70 | 182 | 3 | `1` | `3` | `2` (64), `3` (64), `1` (54) |
| `mWeatherSoundVolume` | 0x74 | 182 | 3 | `0` | `1` | `0` (64), `0.5` (64), `1` (54) |
| `mWeatherStarIntensity` | 0x78 | 182 | 2 | `1` | `30` | `30` (118), `1` (64) |
| `mLightMainIntensityScale` | 0x7c | 182 | 4 | `1.26` | `3.6` | `1.26` (64), `3` (54), `3.6` (53) |
| `mLightMainSatuationScale` | 0x80 | 182 | 1 | `1` | `1` | `1` (182) |

## Where the code reads it

- `__asm__` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `calcWeatherFogInfoTime` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `rWeatherParamInfoTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sWeatherManager::initWeatherCloud` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::initWeatherCloudSub` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateSkyParamNextWeather` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateWeatherParamBlend` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `sWeatherManager::updateWeatherParamHemiLightBlend` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherParamInfoTbl`, which the export leaves out

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource class: [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_param_def.wtl.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_param_def.wtl.json).
