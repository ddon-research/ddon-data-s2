# `cEffectCorrectParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEffectCorrectParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.h` |
| Held by | `rWeatherEffectParam::mpParamList` |
| Reached from | [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTime` | `u32` |  | The time of day of the key, in milliseconds after midnight (as `cGameTime::mMSec`): 0 to 86,340,000 (23:59) over the 412 files, the commonest 43,200,000 (noon). |
| 0xc | `mEfcColorParam` | `stEffectColorParam` | 36 | The correction at that time, an `stEffectColorParam`. |

## Values

The reconstruction's own `load` ran over 412 files of the resource classes that hold `cEffectCorrectParam`; no value of `cEffectCorrectParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rWeatherEffectParam::calcEffectColorParam` (`recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.cpp`)
- `rWeatherEffectParam::getCorrectParam` (`recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.cpp`)
- `rWeatherEffectParam::save` (`recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).

## Sample

A file of [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201_c.wep.json`](/client/02030004-v2/stage/edit/character_edit_000/effect/wep/w_st0201_c.wep.json).
