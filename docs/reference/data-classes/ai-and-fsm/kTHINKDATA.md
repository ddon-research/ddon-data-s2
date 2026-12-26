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
| 0x8 | `tbltype` | `u32` |  | The table type of the row. *(inferred: the name)* |
| 0x10 | `flg` | `u64` |  | Condition flags of the row. *(inferred: the name)* |
| 0x18 | `userflg` | `u64` |  | User flags. *(inferred: the name)* |
| 0x20 | `lengA` | `f32` |  | The lower bound of the target distance. *(inferred: the name; A and B read as a range)* |
| 0x24 | `lengB` | `f32` |  | The upper bound of the target distance. *(inferred)* |
| 0x28 | `angleA` | `f32` |  | The lower bound of the target angle. *(inferred)* |
| 0x2c | `angleB` | `f32` |  | The upper bound of the target angle. *(inferred)* |
| 0x30 | `heightA` | `f32` |  | The lower bound of the height difference. *(inferred)* |
| 0x34 | `heightB` | `f32` |  | The upper bound of the height difference. *(inferred)* |
| 0x38 | `actionNo` | `s32` |  | The action the row picks when its conditions hold. *(inferred: the name)* |
| 0x3c | `thintblListIdx` | `s32` |  | An index into the think table list (the spelling `thin` is the game's). *(inferred: the name)* |
| 0x40 | `functype` | `u32` |  | The type of the first condition function. *(inferred: the name)* |
| 0x44 | `funcno` | `u32` |  | The first condition function's number. *(inferred: the name)* |
| 0x48 | `value` | `u32` |  | The first condition's value. *(inferred: the name)* |
| 0x4c | `exectype` | `u32` |  | The type of the function run when the row is picked. *(inferred: the name)* |
| 0x50 | `execfuncno` | `u32` |  | That function's number. *(inferred: the name)* |
| 0x54 | `exevalue` | `u32` |  | That function's value. *(inferred: the name)* |
| 0x58 | `functype2` | `u32` |  | The second condition's function type. *(inferred: the name)* |
| 0x5c | `funcno2` | `u32` |  | The second condition's function number. *(inferred: the name)* |
| 0x60 | `value2` | `u32` |  | The second condition's value. *(inferred: the name)* |
| 0x64 | `functype3` | `u32` |  | The third condition's function type. *(inferred: the name)* |
| 0x68 | `funcno3` | `u32` |  | The third condition's function number. *(inferred: the name)* |
| 0x6c | `value3` | `u32` |  | The third condition's value. *(inferred: the name)* |
| 0x70 | `bitOnce` | `u64` |  | Bits for conditions that fire once. *(inferred: the name)* |
| 0x78 | `bit` | `u64` |  | Condition bits. *(inferred: the name)* |
| 0x80 | `freework` | `u64` |  | Free work bits for the think code. *(inferred: the name)* |
| 0x88 | `fsys_param` | `f32[3]` |  | Three system float parameters. *(inferred: the name)* |
| 0x94 | `fusr_param` | `f32[5]` |  | Five user float parameters. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 381 files of the resource classes that hold `kTHINKDATA`; no value of `kTHINKDATA` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cEnemyThinkName::cEnemyThink::castUserFunc` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::castUserFuncExec` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cThinkMgrName::cThinkMgr::rndIdxCnt` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::setMainThinkTbl` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::setResetThinkTbl` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::setThinkTbl` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkCheck` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkScriptFlgCheck_Sub` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkScriptSet` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::usrThinkCheck` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cpEnemyThink::setTargetThinkMgr` (`recompilation/src/DD_ONLINE/prog/cpEnemyThink.cpp`)
- `cpPawnThink::setTargetThinkMgr` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `rkThinkData::getInfo` (`recompilation/src/DD_ONLINE/prog/rkThinkData.cpp`)
- `rkThinkData::load` (`recompilation/src/DD_ONLINE/prog/rkThinkData.cpp`)
- `rkThinkData::save` (`recompilation/src/DD_ONLINE/prog/rkThinkData.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rkThinkData`](../../resource-classes/ai-and-fsm/rkThinkData.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

A file of [`rkThinkData`](../../resource-classes/ai-and-fsm/rkThinkData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011006/obj/em/emParams/thinkhm_warrior.pen.json`](/client/02030004-v2/EM/EM011006/obj/em/emParams/thinkhm_warrior.pen.json).
