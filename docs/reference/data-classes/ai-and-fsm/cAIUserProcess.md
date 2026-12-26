# `cAIUserProcess`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIUserProcess : cAIObject : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/XFramework/cAIUserProcess.h` |
| Held by | `cAIFSMNodeProcess::mpExitProcess`, `cAIFSMNodeProcess::mpExportProcess`, `cAIFSMNodeProcess::mpImportProcess`, `cAIFSMNodeProcess::mpStateProcess`, `cAIFSMNodeProcess::mpStatusChangeProcess`, `cAIFSMNodeProcess::mpUpdateProcess`, `cAIUserProcess::mpNext`, `cAIUserProcess::mpPrev` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mName` | `MtString` | 8 | The process's name inside its container, which `searchProcess` matches: `update`, `state`, `exit`, `statuschange`, `export` or `import` for an FSM node (`cAIFSMNodeProcess::setup`). |
| 0x10 | `mpOwnerDTI` | `const MtDTI*` |  | The class that owns the process, the class whose method it calls. *(inferred: the name)* |
| 0x18 | `mpParamDTI` | `const MtDTI*` |  | The class of the parameter the process takes, a `cAICopiableParameter` kind. *(inferred: the name)* |
| 0x20 | `mpPrev` | `cAIUserProcess*` |  | The previous process in the container's list (`cAIUserProcessContainer::addProcess`). |
| 0x28 | `mpNext` | `cAIUserProcess*` |  | The next process in the container's list (`cAIUserProcessContainer::addProcess`, `searchProcess`). |

## Enums

### `cAIUserProcess::EXAMINE_RESULT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EXR_FAIL` | 0 |  |
| `EXR_PASS` | 1 |  |
| `EXR_PASS_CALLER` | 2 |  |

## Values

The reconstruction's own `load` ran over 1,826 files of the resource classes that hold `cAIUserProcess`; no value of `cAIUserProcess` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAISvUserProcess::addContainer` (`recompilation/src/XFramework/cAISvUserProcess.cpp`)
- `cAIUserProcessContainer::addProcess` (`recompilation/src/XFramework/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::eraseProcessAll` (`recompilation/src/XFramework/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::getProcess` (`recompilation/src/XFramework/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::getProcessNum` (`recompilation/src/XFramework/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::searchProcess` (`recompilation/src/XFramework/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::setProcess` (`recompilation/src/XFramework/cAIUserProcess.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource class: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json`](/client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json).
