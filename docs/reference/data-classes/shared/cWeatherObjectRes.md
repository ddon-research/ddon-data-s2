# `cWeatherObjectRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherObjectRes : MtObject` |
| Size | 8 bytes (0x8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nWeather.h` |
| Reached from | [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), [`rWeatherFogInfo`](../../resource-classes/stage-and-map/rWeatherFogInfo.md), [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md), [`rWeatherParamEfcInfo`](../../resource-classes/effect/rWeatherParamEfcInfo.md), [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md) |

## Fields

No data members.

## Values

No `cWeatherObjectRes` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cWeatherObjectRes::MyDTI::newInstance` (`shared/nWeather.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md)
- The resource: [`rWeatherFogInfo`](../../resource-classes/stage-and-map/rWeatherFogInfo.md)
- The resource: [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)
- The resource: [`rWeatherParamEfcInfo`](../../resource-classes/effect/rWeatherParamEfcInfo.md)
- The resource: [`rWeatherParamInfoTbl`](../../resource-classes/stage-and-map/rWeatherParamInfoTbl.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md).
