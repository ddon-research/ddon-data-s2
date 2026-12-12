# `cReaction::cAction`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cReaction::cAction : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rReaction.h` |
| Held by | `cReaction::mReactAction` |
| Reached from | [`rReaction`](../../resource-classes/game-data-tables/rReaction.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPercent` | `u32` |  | The chance of this action, in percent: 100 or 80 when used, 0 unused. *(inferred: the field name and values)* |
| 0xc | `mActNoLand` | `u32` |  | The action on the ground; 0xFFFFFFFF none. *(inferred: the field name)* |
| 0x10 | `mActNoAir` | `u32` |  | The action in the air. *(inferred: the field name)* |
| 0x14 | `mActNoDown` | `u32` |  | The action while down. *(inferred: the field name)* |

## Values

The reconstruction's own `load` ran over 25 files of the resource classes that hold `cReaction::cAction`; no value of `cReaction::cAction` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rReaction::loadData` (`recompilation/src/DD_ONLINE/prog/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->

## Sample

A file of [`rReaction`](../../resource-classes/game-data-tables/rReaction.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json`](/client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json).
