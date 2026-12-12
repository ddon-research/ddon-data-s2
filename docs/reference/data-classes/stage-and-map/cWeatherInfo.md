# `cWeatherInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherInfo : cWeatherObjectRes : MtObject` |
| Size | 304 bytes (0x130), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Reached from | [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u16` |  | The weather's id, 0 to 3, four in the one file *(ddon-extractor names them; the client's GMD not resolved here)*. |
| 0xc | `mToFrame` | `f32` |  | The frames the change to it takes, 200 for all *(inferred: the name)*. |
| 0x10 | `mWaterLRate` | `f32` |  | A water level rate: 1, 1, 0.5 and 0.25 *(inferred: the name)*. |
| 0x18 | `mScriptsEfc` | `cWeatherScriptCmds` | 136 | The effect script commands. |
| 0xa0 | `mScriptsSound` | `cWeatherScriptCmds` | 136 | The sound script commands. |
| 0x128 | `mWeatherAttrFlag` | `cWeatherAttrFlag` | 4 | The weather's attribute flags *(inferred: the name)*. |

## Enums

### `cWeatherInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 16 | The version the load requires, 16. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWeatherInfo` records: 4 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 4 | 4 | `0` | `3` | `0` (1), `1` (1), `2` (1) |
| `mToFrame` | 0xc | 4 | 1 | `200` | `200` | `200` (4) |
| `mWaterLRate` | 0x10 | 4 | 3 | `0.25` | `1` | `1` (2), `0.25` (1), `0.5` (1) |

## Where the code reads it

- `rTbl2<cWeatherInfo>::allocData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `rWeatherInfoTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherInfoTbl`, which the export leaves out

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource class: [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/weather/scr/sky/weathertbl.wta.json`](/client/02030004-v2/weather/scr/sky/weathertbl.wta.json).
