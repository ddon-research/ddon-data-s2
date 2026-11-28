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
| 0x8 | `mType` | `u32` |  |  |
| 0xc | `mJobId` | `u32` |  |  |
| 0x10 | `mpOwner` | `cAITask*` |  |  |
| 0x18 | `mJobFunc` | `cAITaskJobPrim::JOB_FUNC` |  |  |
| 0x28 | `mpNext` | `cAITaskJobPrim*` |  |  |

## Enums

### `cAITaskJobPrim::TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_JOB` | 0 |  |
| `TYPE_STOP_JOB` | 1 |  |

## Where the code reads it

- `cAITaskJobPrimList::add` (`shared/cAITask.cpp`)
- `cAITaskJobPrimList::~cAITaskJobPrimList` (`shared/cAITask.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
