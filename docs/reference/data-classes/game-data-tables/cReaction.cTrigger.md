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

The reconstruction's own `load` ran over 25 files of the resource classes that hold `cReaction::cTrigger`; no value of `cReaction::cTrigger` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rReaction`](../../resource-classes/game-data-tables/rReaction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json`](/client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json).
