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

The reconstruction's own `load` ran over no file of the resource classes that hold `cEffectCorrectParam`, so no value of it is recorded. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rWeatherEffectParam::getCorrectParam` (`recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.cpp`)
- `rWeatherEffectParam::save` (`recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
