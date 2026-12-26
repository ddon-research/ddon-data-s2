# `cReaction::cCondition`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cReaction::cCondition : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rReaction.h` |
| Held by | `cReaction::mReactCondition` |
| Reached from | [`rReaction`](../../resource-classes/game-data-tables/rReaction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCondition` | `u32` |  | The kind of condition, 0 to 10. *(inferred: the field name)* |
| 0x10 | `mParam0` | `u64` |  | Its first parameter. *(inferred: the field name)* |
| 0x18 | `mParam1` | `u64` |  | Its second parameter (120 to 360 in some). *(inferred: the field name)* |
| 0x20 | `mCkAndOR` | `u32` |  | How it joins the others: 0 or 1. *(inferred: the field name)* |
| 0x24 | `mReverse` | `bool` |  | Whether the condition is negated: true in 24 of 428. *(inferred: the field name)* |

## Values

The reconstruction's own `load` ran over 25 files of the resource classes that hold `cReaction::cCondition`; no value of `cReaction::cCondition` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpReaction::checkCondDamageAng` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::checkCondition` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `rReaction::loadData` (`recompilation/src/DD_ONLINE/prog/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rReaction`](../../resource-classes/game-data-tables/rReaction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json`](/client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json).
