# `cWeatherInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherInfo : cWeatherObjectRes : MtObject` |
| Size | 304 bytes (0x130), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherInfo.h` |
| Reached from | [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u16` |  |  |
| 0xc | `mToFrame` | `f32` |  |  |
| 0x10 | `mWaterLRate` | `f32` |  |  |
| 0x18 | `mScriptsEfc` | `cWeatherScriptCmds` | 136 |  |
| 0xa0 | `mScriptsSound` | `cWeatherScriptCmds` | 136 |  |
| 0x128 | `mWeatherAttrFlag` | `cWeatherAttrFlag` | 4 |  |

## Enums

### `cWeatherInfo::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 16 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `allocData` (`shared/rWeatherInfo.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rWeatherInfo.cpp`)
- `getDataNum` (`shared/rWeatherInfo.cpp`)
- `load` (`shared/rWeatherInfo.cpp`)
- `loadCore` (`shared/rWeatherInfo.cpp`)
- `rWeatherInfoTbl::loadData` (`shared/rWeatherInfo.cpp`)
- `save` (`derived/rWeatherInfoTbl.save.cpp`)
- `~rTbl2` (`shared/rWeatherInfo.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->
