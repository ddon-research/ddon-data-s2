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
| 0x12c | `mActPrio` | `u32` |  | *Not in the file:* `rReaction::loadData` does not read it; 1 in every record. The action's priority. *(inferred: the field name)* |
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

- `cpReaction::checkCondition` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::isTriggerCheck` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::move` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::selectReaction` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::setTriggerFlag` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `rReaction::loadData` (`recompilation/src/DD_ONLINE/prog/rReaction.cpp`)
- `rTbl2<cReaction>::allocData` (`recompilation/src/DD_ONLINE/prog/rReaction.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rReaction`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rReaction`](../../resource-classes/game-data-tables/rReaction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json`](/client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json).
