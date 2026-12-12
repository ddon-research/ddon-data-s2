# `cWeatherScriptCmd`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherScriptCmd : cWeatherObjectRes : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherScript.h` |
| Held by | `cWeatherScriptCmds::mScripts` |
| Reached from | [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBeginFrame` | `f32` |  | The frame the command starts at *(inferred: the name)*. |
| 0xc | `mEndFrame` | `f32` |  | The frame it ends at *(inferred: the name)*. |
| 0x10 | `mEnableStageNo` | `nDDOUtility::cArray<unsigned int, 8>` |  | Up to eight stages it runs in. |
| 0x30 | `mDisableStageNo` | `nDDOUtility::cArray<unsigned int, 8>` |  | Up to eight stages it does not run in. |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cWeatherScriptCmd`; no value of `cWeatherScriptCmd` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherInfoTbl`, which the export leaves out

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource class: [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/weather/scr/sky/weathertbl.wta.json`](/client/02030004-v2/weather/scr/sky/weathertbl.wta.json).
