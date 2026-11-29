# `cPrioThkCode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPrioThkCode : cAIResource : MtObject` |
| Size | 88 bytes (0x58), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPriorityThink.h` |
| Reached from | [`rPriorityThink`](../../resource-classes/ai-and-fsm/rPriorityThink.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCommands` | `MtTypedArray<cPrioThkCmd>` | 32 | The commands the entry runs (`cPrioThkCmd`), in order. *(inferred: the name)* |
| 0x28 | `mPrio` | `s32` |  | The entry's priority: the thinking picks the highest entry whose conditions hold. *(inferred: the name, priority think)* |
| 0x2c | `mID` | `u32` |  | The entry's id. *(inferred: the name)* |
| 0x30 | `mDisableOrder` | `cAIPawnOrderFlag` | 32 | The pawn orders that turn the entry off (`cAIPawnOrderFlag`, 256 bits). *(inferred: the name)* |
| 0x50 | `mDisableTypeFlag` | `cAIPawnOrderTypeFlag` | 4 | The order types that turn it off (`cAIPawnOrderTypeFlag`). *(inferred: the name)* |
| 0x54 | `mCodeFlag` | `u32` |  | Flags of the entry. *(inferred: the name)* |

## Values

No `cPrioThkCode` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `allocData` (`shared/rPriorityThink.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cPrioThkCmd::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddAnimalCoop::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddAnimalProtect::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddBase::addResultAllEnemy` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddBase::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddBreakTarget::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddCoreNearTarget::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemy::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyClimb::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyHp::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyRange::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddErosionRequest::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddEvaluation::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddHiPrioEnemy::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::check` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::checkEx` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::checkSub` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyAction::checkEx` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyHp::checkEx` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyHpForShift::checkEx` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyOcd::checkEx` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyStamina::checkEx` (`shared/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyStatus::checkEx` (`shared/rPriorityThink.cpp`)
- and 81 more

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rPriorityThink`](../../resource-classes/ai-and-fsm/rPriorityThink.md)

<!-- data-model:generated end -->
