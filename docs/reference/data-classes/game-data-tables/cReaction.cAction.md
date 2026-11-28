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
| 0x8 | `mPercent` | `u32` |  |  |
| 0xc | `mActNoLand` | `u32` |  |  |
| 0x10 | `mActNoAir` | `u32` |  |  |
| 0x14 | `mActNoDown` | `u32` |  |  |

## Where the code reads it

- `cReaction::cAction::MyDTI::newInstance` (`shared/rReaction.cpp`)
- `rReaction::loadData` (`shared/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->
