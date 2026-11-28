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
| 0x8 | `mTime` | `u32` |  |  |
| 0xc | `mEfcColorParam` | `stEffectColorParam` | 36 |  |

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
