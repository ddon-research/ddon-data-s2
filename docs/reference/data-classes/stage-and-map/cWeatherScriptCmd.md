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
| 0x8 | `mBeginFrame` | `f32` |  | The frame the command starts at *(inferred: the name)*. |
| 0xc | `mEndFrame` | `f32` |  | The frame it ends at *(inferred: the name)*. |
| 0x10 | `mEnableStageNo` | `nDDOUtility::cArray<unsigned int, 8>` |  | Up to eight stages it runs in. |
| 0x30 | `mDisableStageNo` | `nDDOUtility::cArray<unsigned int, 8>` |  | Up to eight stages it does not run in. |

## Values

No `cWeatherScriptCmd` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cWeatherScriptCmd::MyDTI::newInstance` (`shared/rWeatherScript.cpp`)
- `nDDOIO::readMtArrayEx` (`shared/rWeatherScript.cpp`)
- `save` (`derived/rWeatherInfoTbl.save.cpp`)
- `~MtTypedArray` (`shared/rWeatherScript.cpp`)

## Related

- Base: [`cWeatherObjectRes`](../shared/cWeatherObjectRes.md)
- The resource: [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->
