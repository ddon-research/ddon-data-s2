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
| 0x8 | `mTime` | `u32` |  | The time of day the setting holds at, in milliseconds of the game clock: 14,400,000 (04:00), 43,200,000 (12:00) and 73,800,000 (20:30), three per file *(the values over 182 files; the unit inferred from them)*. |
| 0xc | `mStart` | `f32` |  | The distance the fog starts at: 0, 100, 500 or 1,000. |
| 0x10 | `mEnd` | `f32` |  | The distance it is full: 8,000 to 250,000 (70,000 and 100,000 most often). |
| 0x14 | `mExponentDensity` | `f32` |  | The exponent of the fog curve: 14, 15 or 16 *(inferred: the name)*. |
| 0x18 | `mChgMode` | `u32` |  | How the change to the next setting runs; always 0 *(inferred: the name)*. |
| 0x20 | `mColor` | `MtVector3` | 16 | The fog's colour. |

## Enums

### `cWeatherFogInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 | The version the load requires, 3. |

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
