# `cAIFSMNodeProcess`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIFSMNodeProcess : cAIUserProcessReference : cAIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/XFramework/rAIFSM.h` |
| Held by | `cAIFSMNode::mpProcessList` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x18 | `mpParameter` | `cAICopiableParameter*` |  | The process's parameters: a `cAICopiableParameter` of the kind the container name selects (for example a `cFSMOrderParamSetEnemy` for `SetEnemy`), loaded by the XFS load. `cAIFSMNodeProcess::setup` opens its `nAI::EnumProp` members. |
| 0x20 | `mpUpdateProcess` | `cAIUserProcess*` |  | The container's `update` process, which `cAIFSMNodeProcess::setup` finds with `searchProcess("update")`; run each frame while the node is current *(inferred: the name)*. |
| 0x28 | `mpStateProcess` | `cAIUserProcess*` |  | The container's `state` process (`searchProcess("state")` in `setup`). |
| 0x30 | `mpExitProcess` | `cAIUserProcess*` |  | The container's `exit` process, run when the node is left *(inferred: the name)* (`searchProcess("exit")` in `setup`). |
| 0x38 | `mpStatusChangeProcess` | `cAIUserProcess*` |  | The container's `statuschange` process (`searchProcess("statuschange")` in `setup`). |
| 0x40 | `mpExportProcess` | `cAIUserProcess*` |  | The container's `export` process (`searchProcess("export")` in `setup`). |
| 0x48 | `mpImportProcess` | `cAIUserProcess*` |  | The container's `import` process (`searchProcess("import")` in `setup`). |

## Values

The reconstruction's own `load` ran over 1,826 files of the resource classes that hold `cAIFSMNodeProcess`; no value of `cAIFSMNodeProcess` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIFSM::Core::setStatus` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cAIFSMNode::copy` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMNode::createProcessList` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMNode::getProcess` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `cAIFSMNode::setProcess` (`recompilation/src/XFramework/rAIFSM.cpp`)
- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)

## Related

- Base: [`cAIUserProcessReference`](cAIUserProcessReference.md)
- The resource class: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).

## Sample

A file of [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json`](/client/02030004-v2/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm.json).
