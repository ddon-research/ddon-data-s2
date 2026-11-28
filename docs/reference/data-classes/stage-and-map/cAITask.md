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
| 0x8 | `mTaskResult` | `u32` |  |  |
| 0x10 | `mJobList` | `cAITaskJobPrimList` | 24 |  |
| 0x28 | `mpCurrentJobPrimitive` | `cAITaskJobPrim*` |  |  |
| 0x30 | `mTaskStatus` | `u32` |  |  |
| 0x34 | `mQuitTaskLoop` | `bool` |  |  |
| 0x35 | `mEnablePerformanceManage` | `bool` |  |  |
| 0x38 | `mOverloadManageType` | `u32` |  |  |
| 0x3c | `mPerformanceIndicator` | `f32` |  |  |
| 0x40 | `mTaskAllowTime` | `f32` |  |  |
| 0x48 | `mpBackgroundPrevTask` | `cAITask*` |  |  |
| 0x50 | `mpBackgroundNextTask` | `cAITask*` |  |  |
| 0x58 | `mIsBackgroundTask` | `bool` |  |  |
| 0x5c | `mBackgroundJobType` | `u32` |  |  |
| 0x60 | `mpDoneCallbackOwner` | `MtObject*` |  |  |
| 0x68 | `mpDoneCallback` | `MT_MFUNC` |  |  |
| 0x78 | `mLODLevel` | `s32` |  |  |
| 0x80 | `mpPerformanceInfo` | `nAI::TaskPerformanceInfo*` |  |  |

## Enums

### `cAITask::BG_JOB_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `BG_JOB_LOOP` | 0 |  |
| `BG_JOB_DELAY_JOB_WATCH` | 1 |  |

### `cAITask::TASK_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TASK_ST_IDLE` | 0 |  |
| `TASK_ST_LAUNCH` | 1 |  |
| `TASK_ST_WORKING` | 2 |  |
| `TASK_ST_DONE` | 3 |  |
| `TASK_ST_FAILED` | 4 |  |

## Where the code reads it

- `sAI::entryBackgroundTask` (`shared/sAI.cpp`)
- `sAI::removeBackgroundTask` (`shared/sAI.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
