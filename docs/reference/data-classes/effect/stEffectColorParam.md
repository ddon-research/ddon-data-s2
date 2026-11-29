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
| 0x0 | `Color` | `MtColor` | 4 | The colour the effects are tinted towards. *(inferred: the name)* |
| 0x4 | `ColorBlend` | `f32` |  | How much of that colour is used, 0 to 1; 0 on most keys. *(inferred: the name)* |
| 0x8 | `Intensity` | `f32` |  | The effects' brightness. *(inferred: the name)* |
| 0xc | `IntensityBlend` | `f32` |  | How much of that brightness is used. *(inferred: the name)* |
| 0x10 | `EnvMapPowerScale` | `f32` |  | A scale of the environment map's strength. *(inferred: the name)* |
| 0x14 | `ShadowColor` | `MtColor` | 4 | The colour of the effects' shadowed side. *(inferred: the name)* |
| 0x18 | `ShadowColorBlend` | `f32` |  | How much of it is used. *(inferred: the name)* |
| 0x1c | `ShadowIntensity` | `f32` |  | The shadowed side's brightness. *(inferred: the name)* |
| 0x20 | `ShadowIntensityBlend` | `f32` |  | How much of it is used. *(inferred: the name)* |

## Values

No `stEffectColorParam` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cEffectCorrectParam::lerpEffectColorParam` (`shared/rWeatherEffectParam.cpp`)
- `rWeatherEffectParam::calcEffectColorParam` (`shared/rWeatherEffectParam.cpp`)

## Related

- The resource: [`rWeatherEffectParam`](../../resource-classes/effect/rWeatherEffectParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
