# `cAIUserProcessReference`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIUserProcessReference : cAIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/XFramework/cAIUserProcess.h` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mContainerName` | `MtString` | 8 |  |
| 0x10 | `mCategoryName` | `MtString` | 8 |  |

## Where the code reads it

- `cAIUserProcessReference::MyDTI::newInstance` (`shared/cAIUserProcess.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->
