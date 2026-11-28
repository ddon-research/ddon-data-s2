# `cReaction`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cReaction : MtObject` |
| Size | 312 bytes (0x138), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rReaction.h` |
| Reached from | [`rReaction`](../../resource-classes/game-data-tables/rReaction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mReactCondition` | `cReaction::cCondition[4]` | 160 |  |
| 0xa8 | `mAllCondition` | `bool` |  |  |
| 0xb0 | `mReactTrigger` | `cReaction::cTrigger` | 24 |  |
| 0xc8 | `mReactAction` | `cReaction::cAction[4]` | 96 |  |
| 0x128 | `mForceReaction` | `u32` |  |  |
| 0x12c | `mActPrio` | `u32` |  |  |
| 0x130 | `mOptionFlg` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rReaction.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cReaction::MyDTI::newInstance` (`shared/rReaction.cpp`)
- `cpReaction::checkCondition` (`shared/cpReaction.cpp`)
- `cpReaction::isTriggerCheck` (`shared/cpReaction.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rReaction.cpp`)
- `getDataNum` (`shared/rReaction.cpp`)
- `load` (`shared/rReaction.cpp`)
- `loadCore` (`shared/rReaction.cpp`)
- `rReaction::loadData` (`shared/rReaction.cpp`)
- `save` (`derived/rReaction.save.cpp`)
- `~rTbl2` (`shared/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->
