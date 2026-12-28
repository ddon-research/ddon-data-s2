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

The reconstruction's own `load` ran over 438 files of the resource classes that hold `cAITaskJobPrim`; no value of `cAITaskJobPrim` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIAStar::createJobList` (`recompilation/src/XFramework/cAI.cpp`)
- `cAIFieldPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAINavMultiPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAINavPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAITask::moveTask` (`recompilation/src/XFramework/cAITask.cpp`)
- `cAITaskJobPrimList::add` (`recompilation/src/XFramework/cAITask.cpp`)
- `cAITaskJobPrimList::destroyList` (`recompilation/src/XFramework/cAITask.cpp`)
- `cAITaskJobPrimList::searchByType` (`recompilation/src/XFramework/cAITask.cpp`)
- `cAIWayGraphTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAIWayPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json).
