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

- `__asm__` (`recompilation/src/DD_ONLINE/prog/sWeatherManager.cpp`)
- `rTbl2<cWeatherParamEfcInfo>::allocData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `rWeatherParamEfcInfo::loadData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeatherParamEfcInfo`, which the export leaves out

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource class: [`rWeatherParamEfcInfo`](../../resource-classes/effect/rWeatherParamEfcInfo.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

## Sample

A file of [`rWeatherParamEfcInfo`](../../resource-classes/effect/rWeatherParamEfcInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201.wte.json`](/client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201.wte.json).
