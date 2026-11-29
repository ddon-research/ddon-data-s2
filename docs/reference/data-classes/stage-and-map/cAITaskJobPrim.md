# `cAITaskJobPrim`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAITaskJobPrim : cAIObject : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/XFramework/cAITask.h` |
| Held by | `cAITask::mpCurrentJobPrimitive`, `cAITaskJobPrim::mpNext`, `cAITaskJobPrimList::mpList`, `cAITaskJobPrimList::mpListBottom` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  | A `TYPE`: a job or a stop. |
| 0xc | `mJobId` | `u32` |  | The job's id. |
| 0x10 | `mpOwner` | `cAITask*` |  | The task it belongs to. |
| 0x18 | `mJobFunc` | `cAITaskJobPrim::JOB_FUNC` |  | The member function that does the job. |
| 0x28 | `mpNext` | `cAITaskJobPrim*` |  | The next job in the list. |

## Enums

### `cAITaskJobPrim::TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_JOB` | 0 | A job to run. |
| `TYPE_STOP_JOB` | 1 | A stop: the loop waits here *(inferred: the name)*. |

## Values

No `cAITaskJobPrim` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAITaskJobPrimList::add` (`shared/cAITask.cpp`)
- `cAITaskJobPrimList::~cAITaskJobPrimList` (`shared/cAITask.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
