# `stEffectColorParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `stEffectColorParam` |
| Size | 36 bytes (0x24), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.h` |
| Held by | `cEffectCorrectParam::mEfcColorParam` |
| Reached from | [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Color` | `MtColor` | 4 |  |
| 0x4 | `ColorBlend` | `f32` |  |  |
| 0x8 | `Intensity` | `f32` |  |  |
| 0xc | `IntensityBlend` | `f32` |  |  |
| 0x10 | `EnvMapPowerScale` | `f32` |  |  |
| 0x14 | `ShadowColor` | `MtColor` | 4 |  |
| 0x18 | `ShadowColorBlend` | `f32` |  |  |
| 0x1c | `ShadowIntensity` | `f32` |  |  |
| 0x20 | `ShadowIntensityBlend` | `f32` |  |  |

## Where the code reads it

- `cEffectCorrectParam::lerpEffectColorParam` (`shared/rWeatherEffectParam.cpp`)
- `rWeatherEffectParam::calcEffectColorParam` (`shared/rWeatherEffectParam.cpp`)

## Related

- The resource: [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md)

<!-- data-model:generated end -->
