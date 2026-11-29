# `cWeatherParamEfcInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherParamEfcInfo : cWeatherObjectRes : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Reached from | [`rWeatherParamEfcInfo`](../../resource-classes/effect/rWeatherParamEfcInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWeatherID` | `s32` |  | The weather id, 1, 2 and 3 in every file: fine, cloudy and rainy, as [Weather and time](../../../explanation/features/weather.md) reads them. *(the names are inferred there)* |
| 0x10 | `mpEfcParam` | `res_ptr<rWeatherEffectParam>` | 8 | The weather's effect corrections, an [rWeatherEffectParam](../../resource-classes/effect/rWeatherEffectParam.md) created from a class name and a path. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWeatherParamEfcInfo` records: 195 records in 65 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWeatherID` | 0x8 | 195 | 3 | `1` | `3` | `1` (65), `2` (65), `3` (65) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `allocData` (`shared/rWeatherInfo.cpp`)
- `cWeatherParamEfcInfo::MyDTI::newInstance` (`shared/rWeatherInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rWeatherInfo.cpp`)
- `getDataNum` (`shared/rWeatherInfo.cpp`)
- `load` (`shared/rWeatherInfo.cpp`)
- `loadCore` (`shared/rWeatherInfo.cpp`)
- `rWeatherParamEfcInfo::loadData` (`shared/rWeatherInfo.cpp`)
- `save` (`derived/rWeatherParamEfcInfo.save.cpp`)
- `~rTbl2` (`shared/rWeatherInfo.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherParamEfcInfo`](../../resource-classes/effect/rWeatherParamEfcInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
