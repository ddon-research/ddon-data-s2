# `cWeatherFogInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherFogInfo : cWeatherObjectRes : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Reached from | [`rWeatherFogInfo`](../../resource-classes/stage-and-map/rWeatherFogInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTime` | `u32` |  |  |
| 0xc | `mStart` | `f32` |  |  |
| 0x10 | `mEnd` | `f32` |  |  |
| 0x14 | `mExponentDensity` | `f32` |  |  |
| 0x18 | `mChgMode` | `u32` |  |  |
| 0x20 | `mColor` | `MtVector3` | 16 |  |

## Enums

### `cWeatherFogInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCommonSkyFogData::initFromData` (`shared/uSkyFog.cpp`)
- `cWeatherFogInfo::MyDTI::newInstance` (`shared/rWeatherInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rWeatherInfo.cpp`)
- `getDataNum` (`shared/rWeatherInfo.cpp`)
- `load` (`shared/rWeatherInfo.cpp`)
- `loadCore` (`shared/rWeatherInfo.cpp`)
- `rWeatherFogInfo::loadData` (`shared/rWeatherInfo.cpp`)
- `save` (`derived/rWeatherFogInfo.save.cpp`)
- `~rTbl2` (`shared/rWeatherInfo.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherFogInfo`](../../resource-classes/stage-and-map/rWeatherFogInfo.md)

<!-- data-model:generated end -->
