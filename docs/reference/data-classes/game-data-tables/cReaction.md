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
| 0x8 | `mReactCondition` | `cReaction::cCondition[4]` | 160 | Up to four conditions ([`cCondition`](cReaction.cCondition.md)). *(DWARF)* |
| 0xa8 | `mAllCondition` | `bool` |  | Whether all the conditions must hold (true) or any one (false). *(inferred: the field name)* |
| 0xb0 | `mReactTrigger` | `cReaction::cTrigger` | 24 | The event that starts the check ([`cTrigger`](cReaction.cTrigger.md)). *(DWARF)* |
| 0xc8 | `mReactAction` | `cReaction::cAction[4]` | 96 | Up to four weighted actions ([`cAction`](cReaction.cAction.md)). *(DWARF)* |
| 0x128 | `mForceReaction` | `u32` |  | 0, 1, 2 or 4: how strongly the reaction overrides the current action. *(inferred: the field name)* |
| 0x12c | `mActPrio` | `u32` |  | The action's priority. *(inferred: the field name)* |
| 0x130 | `mOptionFlg` | `u32` |  | Option flags: 0, 3 or 4. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cReaction` records: 107 records in 24 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mAllCondition` | 0xa8 | 107 | 2 |  |  | `false` (57), `true` (50) |
| `mForceReaction` | 0x128 | 107 | 4 | `0` | `4` | `0` (50), `4` (28), `2` (27) |
| `mActPrio` | 0x12c | 107 | 1 | `1` | `1` | `1` (107) |
| `mOptionFlg` | 0x130 | 107 | 3 | `0` | `4` | `0` (96), `4` (8), `3` (3) |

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
