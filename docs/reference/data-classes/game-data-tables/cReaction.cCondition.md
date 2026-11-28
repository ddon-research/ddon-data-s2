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
| 0x8 | `mCondition` | `u32` |  |  |
| 0x10 | `mParam0` | `u64` |  |  |
| 0x18 | `mParam1` | `u64` |  |  |
| 0x20 | `mCkAndOR` | `u32` |  |  |
| 0x24 | `mReverse` | `bool` |  |  |

## Where the code reads it

- `cReaction::cCondition::MyDTI::newInstance` (`shared/rReaction.cpp`)
- `cpReaction::checkCondDamageAng` (`shared/cpReaction.cpp`)
- `rReaction::loadData` (`shared/rReaction.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rReaction`](../../resource-classes/game-data-tables/rReaction.md)

<!-- data-model:generated end -->
