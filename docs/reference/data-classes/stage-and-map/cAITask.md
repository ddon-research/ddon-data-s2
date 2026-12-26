# `cAITask`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAITask : cAIObject : MtObject` |
| Size | 136 bytes (0x88), a class |
| Header | `recompilation/src/XFramework/cAITask.h` |
| Held by | `cAITask::mpBackgroundNextTask`, `cAITask::mpBackgroundPrevTask`, `cAITaskJobPrim::mpOwner` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mTaskResult` | `u32` |  | The task's result *(inferred: the name)*. |
| 0x10 | `mJobList` | `cAITaskJobPrimList` | 24 | The task's jobs, a linked list. |
| 0x28 | `mpCurrentJobPrimitive` | `cAITaskJobPrim*` |  | The job running. |
| 0x30 | `mTaskStatus` | `u32` |  | A `TASK_STATUS`: idle, launch, working, done or failed. |
| 0x34 | `mQuitTaskLoop` | `bool` |  | Stop the job loop *(inferred: the name)*. |
| 0x35 | `mEnablePerformanceManage` | `bool` |  | The task's time is budgeted *(inferred: the name)*. |
| 0x38 | `mOverloadManageType` | `u32` |  | What to do when over budget *(inferred: the name)*. |
| 0x3c | `mPerformanceIndicator` | `f32` |  | The measured load *(inferred: the name)*. |
| 0x40 | `mTaskAllowTime` | `f32` |  | The time the task may take per frame *(inferred: the name)*. |
| 0x48 | `mpBackgroundPrevTask` | `cAITask*` |  | The previous background task, a linked list. |
| 0x50 | `mpBackgroundNextTask` | `cAITask*` |  | The next background task. |
| 0x58 | `mIsBackgroundTask` | `bool` |  | The task runs in the background. |
| 0x5c | `mBackgroundJobType` | `u32` |  | A `BG_JOB_TYPE`: loop, or watch a delayed job. |
| 0x60 | `mpDoneCallbackOwner` | `MtObject*` |  | The object called back when done. |
| 0x68 | `mpDoneCallback` | `MT_MFUNC` |  | The member function called back when done. |
| 0x78 | `mLODLevel` | `s32` |  | The level of detail it runs at *(inferred: the name)*. |
| 0x80 | `mpPerformanceInfo` | `nAI::TaskPerformanceInfo*` |  | The budget per level of detail. |

## Enums

### `cAITask::BG_JOB_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `BG_JOB_LOOP` | 0 | The background job loops *(inferred: the name)*. |
| `BG_JOB_DELAY_JOB_WATCH` | 1 | The background job watches a delayed job *(inferred: the name)*. |

### `cAITask::TASK_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TASK_ST_IDLE` | 0 | Not started. |
| `TASK_ST_LAUNCH` | 1 | Starting. |
| `TASK_ST_WORKING` | 2 | Running. |
| `TASK_ST_DONE` | 3 | Finished. |
| `TASK_ST_FAILED` | 4 | Failed. |

## Values

The reconstruction's own `load` ran over 438 files of the resource classes that hold `cAITask`; no value of `cAITask` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `sAI::entryBackgroundTask` (`recompilation/src/XFramework/sAI.cpp`)
- `sAI::move` (`recompilation/src/XFramework/sAI.cpp`)
- `sAI::removeBackgroundTask` (`recompilation/src/XFramework/sAI.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json).
