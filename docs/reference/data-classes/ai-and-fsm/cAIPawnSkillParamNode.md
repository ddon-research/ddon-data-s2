# `cAIPawnSkillParamNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnSkillParamNode : cAIResource : MtObject` |
| Size | 112 bytes (0x70), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.h` |
| Reached from | [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJob` | `s32` |  |  |
| 0xc | `mActNo` | `s32` |  |  |
| 0x10 | `mNormalSkillId` | `s32` |  |  |
| 0x14 | `mSkillRange` | `stSkillRangeXZY` | 16 |  |
| 0x24 | `mInputInfo` | `u32` |  |  |
| 0x28 | `mInputInfoReady` | `u32` |  |  |
| 0x2c | `mAIPawnSkillParamFlag` | `cAIPawnSkillParamFlag` | 4 |  |
| 0x30 | `mSkillOcd` | `cAIPawnOcdArray` |  |  |

## Where the code reads it

- `allocData` (`shared/rAIPawnSkillParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIPawnSkillParamNode::MyDTI::newInstance` (`shared/rAIPawnSkillParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnSkillParam.cpp`)
- `getDataNum` (`shared/rAIPawnSkillParam.cpp`)
- `load` (`shared/rAIPawnSkillParam.cpp`)
- `loadCore` (`shared/rAIPawnSkillParam.cpp`)
- `rAIPawnSkillParamTbl::loadCore` (`shared/rAIPawnSkillParam.cpp`)
- `rAIPawnSkillParamTbl::loadData` (`shared/rAIPawnSkillParam.cpp`)
- `sAIPawnSys::findAIPawnSkillParamNode` (`shared/sAIPawnSys.cpp`)
- `table_rAIPawnSkillParamTbl` (`derived/rAIPawnSkillParamTbl.save.cpp`)
- `~rTbl2` (`shared/rAIPawnSkillParam.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIPawnSkillParamTbl`](../../resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md)

<!-- data-model:generated end -->
