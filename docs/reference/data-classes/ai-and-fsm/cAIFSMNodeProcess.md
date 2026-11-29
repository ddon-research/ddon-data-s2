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

No `cAIFSMNodeProcess` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIFSM::Core::setStatus` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSMNode::createProcessList` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::getProcess` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::setProcess` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::~cAIFSMNode` (`shared/rAIFSM.cpp`)
- `cAIFSMNodeProcess::MyDTI::newInstance` (`shared/rAIFSM.cpp`)

## Related

- Base: [`cAIUserProcessReference`](cAIUserProcessReference.md)
- The resource: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).
