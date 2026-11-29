# `cReaction::cTrigger`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cReaction::cTrigger : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rReaction.h` |
| Held by | `cReaction::mReactTrigger` |
| Reached from | [`rReaction`](../../resource-classes/game-data-tables/rReaction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTrigger` | `u32` |  | The kind of trigger: 8, 16 and 34 the most common. *(inferred: the field name)* |
| 0xc | `mParam` | `u32` |  | Its parameter. *(inferred: the field name)* |
| 0x10 | `mParam1` | `u32` |  | Its second parameter. *(inferred: the field name)* |
| 0x14 | `mCount` | `u32` |  | How many times the trigger must fire: 0, 2, 8 or 12. *(inferred: the field name)* |

## Values

No `cReaction::cTrigger` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cReaction::cTrigger::MyDTI::newInstance` (`shared/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->
