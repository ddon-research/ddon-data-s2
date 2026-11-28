# `cWeatherScriptCmd`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeatherScriptCmd : cWeatherObjectRes : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherScript.h` |
| Held by | `cWeatherScriptCmds::mScripts` |
| Reached from | [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBeginFrame` | `f32` |  |  |
| 0xc | `mEndFrame` | `f32` |  |  |
| 0x10 | `mEnableStageNo` | `nDDOUtility::cArray<unsigned int, 8>` |  |  |
| 0x30 | `mDisableStageNo` | `nDDOUtility::cArray<unsigned int, 8>` |  |  |

## Where the code reads it

- `cWeatherScriptCmd::MyDTI::newInstance` (`shared/rWeatherScript.cpp`)
- `nDDOIO::readMtArrayEx` (`shared/rWeatherScript.cpp`)
- `save` (`derived/rWeatherInfoTbl.save.cpp`)
- `~MtTypedArray` (`shared/rWeatherScript.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->
