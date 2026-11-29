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

No `cEffectCorrectParam` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cEffectCorrectParam::MyDTI::newInstance` (`shared/rWeatherEffectParam.cpp`)
- `nDDOIO::readMtArray` (`shared/rWeatherEffectParam.cpp`)
- `rWeatherEffectParam::getCorrectParam` (`shared/rWeatherEffectParam.cpp`)
- `rWeatherEffectParam::save` (`shared/rWeatherEffectParam.cpp`)
- `~MtTypedArray` (`shared/rWeatherEffectParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
