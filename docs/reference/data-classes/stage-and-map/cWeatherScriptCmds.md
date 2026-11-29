# `cWeatherScriptCmds`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherScriptCmds : cWeatherObjectRes : MtObject` |
| Size | 136 bytes (0x88), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherScript.h` |
| Held by | `cWeatherInfo::mScriptsEfc`, `cWeatherInfo::mScriptsSound` |
| Reached from | [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mScripts` | `nDDOUtility::cArray<MtTypedArray<cWeatherScriptCmd>, 4>` |  | Four lists of script commands *(inferred: one per time of day, from the count)*. |

## Values

No `cWeatherScriptCmds` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `save` (`derived/rWeatherInfoTbl.save.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->
