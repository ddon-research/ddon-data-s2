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
| 0x8 | `mContainerName` | `MtString` | 8 | The process container the node runs, by name: 58 names in the season-2 files, the most common `SetMotion` (10,941), `SetNeck` (3,065), `SetHeadCtrl` (2,797), `CallMessage` (2,379) and `EventFlagOn` (1,528) (over the 1,826 `.fsm` files; the property in `cAIFSMNodeProcess::createProperty`). |
| 0x10 | `mCategoryName` | `MtString` | 8 | The container's category; `cAIFSMProcessContainer` on all 30,186 processes (over the 1,826 `.fsm` files). |

## Values

The reconstruction's own `load` ran over 1,826 files of the resource classes that hold `cAIUserProcessReference`; no value of `cAIUserProcessReference` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource class: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->
