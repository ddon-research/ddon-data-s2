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
| 0x8 | `mpModel` | `res_ptr<rModel>` | 8 | The cloud model. |
| 0x10 | `mColorType` | `u32` |  | How it is coloured *(inferred: the name)*. |
| 0x14 | `mSunColorScale` | `f32` |  | A scale on the sun's colour on it. |
| 0x18 | `mSaturationScale` | `f32` |  | A scale on its saturation. |
| 0x1c | `mIntensityScale` | `f32` |  | A scale on its intensity. |
| 0x20 | `mFogMulRate` | `f32` |  | How much fog multiplies it. |
| 0x24 | `mFogAddRate` | `f32` |  | How much fog adds to it. |
| 0x28 | `mViewType` | `u32` |  | How it is drawn relative to the camera *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 64 files of the resource classes that hold `cWeatherCloudModel`; no value of `cWeatherCloudModel` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `sWeatherManager::initWeatherCloudSub` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherParamInfoTbl`, which the export leaves out

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource class: [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_param_def.wtl.json`](/client/02030004-v2/stage/edit/character_edit_000/scr/sky/w_param_def.wtl.json).
