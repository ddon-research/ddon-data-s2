# `cAIPawnEmNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIPawnEmNode : cAIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.h` |
| Reached from | [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmStatusNo` | `u32` |  |  |
| 0xc | `mWeakAttrFlag` | `cAIPawnActionGroupFlag` | 16 |  |
| 0x1c | `mDisableAttrFlag` | `cAIPawnActionGroupFlag` | 16 |  |
| 0x2c | `mTargetPosFlag` | `cAIPawnTargetPosFlag` | 8 |  |
| 0x34 | `mActiveCoreRegionNo` | `s32` |  |  |
| 0x38 | `mAddPrio` | `s32` |  |  |
| 0x3c | `mAIPawnEmParamFlag` | `cAIPawnEmParamFlag` | 4 |  |
| 0x40 | `mFlgDefaultAttr` | `bool` |  |  |
| 0x41 | `mAttackNoInterval` | `bool` |  |  |
| 0x44 | `mLayer` | `s32` |  |  |
| 0x48 | `mActiveMaskEffectResionNo` | `s32` |  |  |
| 0x4c | `mEmSpStatus` | `s32` |  |  |

## Where the code reads it

- `allocData` (`shared/rAIPawnEmParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cAIPawnEmNode::MyDTI::newInstance` (`shared/rAIPawnEmParam.cpp`)
- `cpAIPawnEmChecker::getActiveAIPawnEmPrmNode` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `cpAIPawnEmChecker::getActivePrmNode` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAIPawnEmParam.cpp`)
- `getDataNum` (`shared/rAIPawnEmParam.cpp`)
- `load` (`shared/rAIPawnEmParam.cpp`)
- `loadCore` (`shared/rAIPawnEmParam.cpp`)
- `rAIPawnEmParam::loadCore` (`shared/rAIPawnEmParam.cpp`)
- `rAIPawnEmParam::loadData` (`shared/rAIPawnEmParam.cpp`)
- `save` (`derived/rAIPawnEmParam.save.cpp`)
- `~MtTypedArray` (`rPriorityThink/cpAIPawnEmChecker.cpp`)
- `~rTbl2` (`shared/rAIPawnEmParam.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIPawnEmParam`](../../resource-classes/ai-and-fsm/rAIPawnEmParam.md)

<!-- data-model:generated end -->
