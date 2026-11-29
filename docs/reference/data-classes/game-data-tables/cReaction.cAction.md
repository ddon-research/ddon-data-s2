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

No `cReaction::cAction` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cReaction::cAction::MyDTI::newInstance` (`shared/rReaction.cpp`)
- `rReaction::loadData` (`shared/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->
