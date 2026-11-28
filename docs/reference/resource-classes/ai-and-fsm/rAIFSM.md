---
status: reconstructed
---

# rAIFSM

A finite-state machine: clusters of nodes, the links between them and the processes each node runs, with an optional condition tree; events, [quests](../../glossary.md#quest) and set objects (levers) use it to script behaviour *([inferred](../../glossary.md#inferred) from the members and the folders the files sit in)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fsm` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 2 (`DATA_VERSION = 2`, passed to `deserializeBinary`); `u16` at 0x6 is 2 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x66b45610` |
| [Base chain](../../glossary.md#base-chain) | `rAIFSM : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/XFramework/rAIFSM.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1,826 loose; 1,826 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1,826 of 1,826 |
| Save | own 0; derived 1,826 of 1,826 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rAIFSM::load` (0x11e6a40) is an [XFS](../../formats/xfs.md) object load: it builds an `MtSerializer` with a 64 KiB buffer and calls `deserializeBinary(in, 2, this, MODE_STATE)`, which fills the object's properties in place; on success it calls `setup()`. The properties land in:

- `mOwnerObjectName` (0x70, `MtString`);
- `mpRootCluster` (0x78, `cAIFSMCluster*`): a cluster holds `mInitialStateId` and `mNodeNum` nodes (`mpNodeList`);
- each `cAIFSMNode` has its links (`mLinkNum`, `mpLinkList` of `cAIFSMLink`: destination node and condition id), an optional sub-cluster, and processes (`mProcessNum`, `mpProcessList` of `cAIFSMNodeProcess`, each a parameter and update, state, exit, status-change, export and import processes);
- `mpConditionTree` (0x80, [`rAIConditionTree*`](rAIConditionTree.md)), embedded in the file;
- `mFSMAttribute` (0x88).

The class has no `save` of its own; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm` (8,566 bytes): one record. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `ConditionTree` | {TreeList: [8 entries]} |
| `Fsmattribute` | 3 |
| `LastEditType` | 0 |
| `OwnerObjectName` | "cFSMUnit" |
| `RootCluster` | {Id: 0, InitialStateId: 0, NodeList: [9 entries], OwnerNodeUniqueId: 0, …} |

## Data model

An `rAIFSM` is a small state machine that scripts how something behaves over time: an NPC who walks to a spot, turns to the player and speaks; an event that fades out, moves the camera and starts a quest; a lever that plays a camera cut. Most of the 1,826 files belong to events (1,520), the rest to quests (249) and [stages](../../glossary.md#stage) (57), and the class whose variables the machine reads (`mOwnerObjectName`) is nearly always `cFSMUnit`, a unit in the world, or `cFSMEvent`.

The data nests in three levels. A *cluster* holds the states (nodes) and names the one it starts in. A *node* lists what it does while it is the current state, its processes, and where it may go next, its links. A *process* names a process container such as `SetMotion`, `SetNeck` or `CallMessage` and carries that container's parameters, an object of one of the `cFSMOrderParam` kinds (27 of them have a [DWARF](../../glossary.md#dwarf) layout, such as `cFSMOrderParamSetEnemy` or `cFSMOrderParamCallEvent`). A link waits on a condition from the embedded [rAIConditionTree](rAIConditionTree.md), for example "the motion has ended" (`cFSMUnit::IsEndSetMotion`) or "the message has been read" (`cFSMEvent::IsEndMessage`). A node can hold a whole sub-cluster, so a machine can run a smaller machine inside one of its states. [AI state machines](../../../explanation/resources/ai-state-machines.md) walks through a file.

<!-- data-model:generated begin -->
The classes `rAIFSM` holds its data in, from the DWARF layout records: 10 types with 41 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rAIFSM.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIFSMCluster`](../../data-classes/ai-and-fsm/cAIFSMCluster.md) | A state machine: its states (nodes), the transitions between them and what each state does; one root cluster per file, sub-clusters inside nodes. | `cAIResource` | 5 |
| `rAIFSM::MyDTI` | The class's run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAIFSM`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mOwnerObjectName` | `MtString` | 8 | The class whose variables the machine's conditions read and whose processes it runs: `cFSMUnit` (1,579 files), `cFSMEvent` (190), `cFSMOrder` (34), `cFSMCamEv` (22), `cFSMBase` (1) (over the 1,826 `.fsm` files). *(inferred: the name and the matching condition owners)* |
| 0x78 | `mpRootCluster` | `cAIFSMCluster*` |  | The top-level state machine. |
| 0x80 | `mpConditionTree` | `rAIConditionTree*` |  | The transition conditions: an embedded `rAIConditionTree` whose trees `cAIFSMLink::mConditionId` names. |
| 0x88 | `mFSMAttribute` | `u32` |  | The machine's attribute word: 3 in 1,819 files, 0 in 7 (over the 1,826 `.fsm` files). *(inferred: the name)* |

### Nested types

#### `rAIFSM::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAICopiableParameter` | 0 | 8 | [`cAICopiableParameter`](../../data-classes/ai-and-fsm/cAICopiableParameter.md) |
| `cAIFSMCluster` | 5 | 32 | [`cAIFSMCluster`](../../data-classes/ai-and-fsm/cAIFSMCluster.md) |
| `cAIFSMLink` | 3 | 24 | [`cAIFSMLink`](../../data-classes/ai-and-fsm/cAIFSMLink.md) |
| `cAIFSMNode` | 19 | 80 | [`cAIFSMNode`](../../data-classes/ai-and-fsm/cAIFSMNode.md) |
| `cAIFSMNodeProcess` | 7 | 80 | [`cAIFSMNodeProcess`](../../data-classes/ai-and-fsm/cAIFSMNodeProcess.md) |
| `cAIObject` | 0 | 8 | [`cAIObject`](../../data-classes/shared/cAIObject.md) |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `cAIUserProcess` | 5 | 48 | [`cAIUserProcess`](../../data-classes/ai-and-fsm/cAIUserProcess.md) |
| `cAIUserProcessReference` | 2 | 24 | [`cAIUserProcessReference`](../../data-classes/ai-and-fsm/cAIUserProcessReference.md) |

### Other resources it names

- [`rAIConditionTree`](rAIConditionTree.md)

### Readers

- `cAICopiableParameter::MyDTI::newInstance` (`shared/cAIUserProcess.cpp`)
- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::Core::ClearTransitionFromAllOnceParam::copy` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::Core::ClusterWork::setCluster` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::Core::createInfoFromResource` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::Core::pushCluster` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::Core::setStatus` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::getResource` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSM::setResource` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSMCluster::MyDTI::newInstance` (`shared/rAIFSM.cpp`)
- `cAIFSMLink::MyDTI::newInstance` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::MyDTI::newInstance` (`shared/rAIFSM.cpp`)
- `cAIFSMNodeProcess::MyDTI::newInstance` (`shared/rAIFSM.cpp`)
- `cAIObject::MyDTI::newInstance` (`shared/cAIObject.cpp`)
- `cAIResource::MyDTI::newInstance` (`shared/cAIObject.cpp`)
- `cAIUserProcessContainer::addProcess` (`shared/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::eraseProcessAll` (`shared/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::getProcess` (`shared/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::getProcessNum` (`shared/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::searchProcess` (`shared/cAIUserProcess.cpp`)
- `cAIUserProcessContainer::setProcess` (`shared/cAIUserProcess.cpp`)
- `cAIUserProcessReference::MyDTI::newInstance` (`shared/cAIUserProcess.cpp`)
- `cFSMCore::setupFSM` (`rAIFSM/cFSMCore.cpp`)
- `cFSMOrderParamCallEvent::copy` (`rAIFSM/cFSMOrderParam.cpp`)
- `cFSMOrderParamSetEnemy::copy` (`rAIFSM/cFSMOrderParam.cpp`)
- and 3 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-aifsm.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| holds | [rAIConditionTree](rAIConditionTree.md) | member `mpConditionTree` @0x80; its DTI `0x785e6622` is in 23 of 24 sampled files |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 1,826 loaded by the harness |
| loaded or held by | [rLayout](../stage-and-map/rLayout.md) | member `cSetInfoOmLever::mFSMCamEv` @0x78 (`cResPath<rAIFSM>`) |
| loaded or held by | [rEventParam](../event-and-camera/rEventParam.md) | path: 187 references in `base/event/event_list.evp` |
| loaded or held by | [rQuestList](../game-data-other/rQuestList.md) | path: 12 references in 7 of 24 sampled `.qst` |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 201 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 830 in `lng_jpn.lrc` |

## Algorithms

The XFS family: an `MtSerializer` binary database (header with magic `XFS\0`, major version 15 and the class's `DATA_VERSION` as minor version, an object table, class, object and property records). See [XFS](../../formats/xfs.md).

## Layout differences

The PC files are 32-bit XFS (pointer-sized fields of 4 bytes). The host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm` | 8,566 | `event/st0100/st0100ev010/event/st0100/ev010/fsm` |
| `nativePC/rom/event/st0511/st0511ev005/event/st0511/ev005/fsm/em015505.fsm` | 8,057 | `event/st0511/st0511ev005/event/st0511/ev005/fsm` |
| `quest/q00000001.arc:quest\00000001\npc\n0005_st417` | 1,952 packed, 7,056 unpacked | `quest` |
