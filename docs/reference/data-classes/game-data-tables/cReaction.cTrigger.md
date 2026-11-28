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
| 0x8 | `mTrigger` | `u32` |  |  |
| 0xc | `mParam` | `u32` |  |  |
| 0x10 | `mParam1` | `u32` |  |  |
| 0x14 | `mCount` | `u32` |  |  |

## Where the code reads it

- `cReaction::cTrigger::MyDTI::newInstance` (`shared/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->
