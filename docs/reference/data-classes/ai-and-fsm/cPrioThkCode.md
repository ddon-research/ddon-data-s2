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

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cPrioThkCode` records: 192 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mPrio` | 0x28 | 192 | 146 | `4600` | `19100` | `10800` (12), `6000` (8), `13300` (6) |
| `mID` | 0x2c | 192 | 9 | `184288121` | `4294967295` | `4294967295` (179), `763396170` (5), `607571041` (2) |
| `mCodeFlag` | 0x54 | 192 | 3 | `0` | `3` | `0` (103), `1` (88), `3` (1) |

## Where the code reads it

- `cPrioThkCmd::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddAnimalCoop::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddAnimalProtect::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddBase::addResultAllEnemy` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddBase::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddBreakTarget::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddCoreNearTarget::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemy::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyClimb::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyHp::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyRange::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddErosionRequest::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEvaluation::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddHiPrioEnemy::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::checkSub` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyAction::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyHp::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyHpForShift::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyOcd::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyStamina::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyStatus::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdConCureSpot::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdConEventOmElf::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- and 74 more

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rPriorityThink`](../../resource-classes/ai-and-fsm/rPriorityThink.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPriorityThink`](../../resource-classes/ai-and-fsm/rPriorityThink.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/priothk.ptk.json`](/client/02030004-v2/pawn/pw/priothk.ptk.json).
