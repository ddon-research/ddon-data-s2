# `kTHINKDATA`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `kTHINKDATA : MtObject` |
| Size | 168 bytes (0xa8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rkThinkData.h` |
| Held by | `rkThinkData::mpArray` |
| Reached from | [`rkThinkData`](../../resource-classes/ai-and-fsm/rkThinkData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `tbltype` | `u32` |  |  |
| 0x10 | `flg` | `u64` |  |  |
| 0x18 | `userflg` | `u64` |  |  |
| 0x20 | `lengA` | `f32` |  |  |
| 0x24 | `lengB` | `f32` |  |  |
| 0x28 | `angleA` | `f32` |  |  |
| 0x2c | `angleB` | `f32` |  |  |
| 0x30 | `heightA` | `f32` |  |  |
| 0x34 | `heightB` | `f32` |  |  |
| 0x38 | `actionNo` | `s32` |  |  |
| 0x3c | `thintblListIdx` | `s32` |  |  |
| 0x40 | `functype` | `u32` |  |  |
| 0x44 | `funcno` | `u32` |  |  |
| 0x48 | `value` | `u32` |  |  |
| 0x4c | `exectype` | `u32` |  |  |
| 0x50 | `execfuncno` | `u32` |  |  |
| 0x54 | `exevalue` | `u32` |  |  |
| 0x58 | `functype2` | `u32` |  |  |
| 0x5c | `funcno2` | `u32` |  |  |
| 0x60 | `value2` | `u32` |  |  |
| 0x64 | `functype3` | `u32` |  |  |
| 0x68 | `funcno3` | `u32` |  |  |
| 0x6c | `value3` | `u32` |  |  |
| 0x70 | `bitOnce` | `u64` |  |  |
| 0x78 | `bit` | `u64` |  |  |
| 0x80 | `freework` | `u64` |  |  |
| 0x88 | `fsys_param` | `f32[3]` |  |  |
| 0x94 | `fusr_param` | `f32[5]` |  |  |

## Where the code reads it

- `cThinkMgrName::cThinkMgr::thinkCheck` (`shared/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkScriptFlgCheck_Sub` (`shared/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkScriptSet` (`shared/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::usrThinkCheck` (`shared/cThinkMgr.cpp`)
- `cpEnemyThink::setTargetThinkMgr` (`shared/cpEnemyThink.cpp`)
- `cpPawnThink::setTargetThinkMgr` (`rPawnAIAction/cpPawnThink.cpp`)
- `kTHINKDATA::MyDTI::newInstance` (`rkThinkData/rkThinkData.cpp`)
- `rkThinkData::getInfo` (`rkThinkData/rkThinkData.cpp`)
- `rkThinkData::load` (`rkThinkData/rkThinkData.cpp`)
- `rkThinkData::save` (`rkThinkData/rkThinkData.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rkThinkData`](../../resource-classes/ai-and-fsm/rkThinkData.md)

<!-- data-model:generated end -->
