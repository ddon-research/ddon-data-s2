# `cAITaskJobPrimList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAITaskJobPrimList : cAIObject : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/XFramework/cAITask.h` |
| Held by | `cAITask::mJobList` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpList` | `cAITaskJobPrim*` |  | The first job. |
| 0x10 | `mpListBottom` | `cAITaskJobPrim*` |  | The last job. |

## Values

No `cAITaskJobPrimList` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIAStar::createJobList` (`shared/cAI.cpp`)
- `cAINavPathTrace::createJobList` (`rPawnAIAction/cAIPathTrace.cpp`)
- `cAITaskJobPrimList::MyDTI::newInstance` (`shared/cAITask.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
