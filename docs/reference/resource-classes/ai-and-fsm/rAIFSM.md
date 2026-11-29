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
| Header | [`recompilation/src/XFramework/rAIFSM.h`](/recompilation/src/XFramework/rAIFSM.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1,826 loose; 1,826 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1,826 of 1,826 files |
| Save | own 0; derived 1,826 of 1,826 [round trips](../../glossary.md#round-trip) |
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
The classes `rAIFSM` holds its data in, from the DWARF layout records: 10 types with 41 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (the reconstruction's own `load`, run over the client's files, stored no record of these files): 1826 records in 1826 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1826 | 1826 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/event/st#/st#ev#/event/st#/ev#/fsm/*.fsm` | 1520 | 1520 |
| `nativePC/rom/quest/q#/quest/#/npc/*.fsm` | 231 | 231 |
| `nativePC/rom/stage/st#/st#/scr/st#/fsm/*.fsm` | 57 | 57 |
| `nativePC/rom/quest/q#/quest/#/*.fsm` | 18 | 18 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ConditionTree.TreeList[].Name.Id` |  | 19313 | 84 | `0` | `83` | `0` (1748), `1` (1617), `2` (1490) |
| `ConditionTree.TreeList[].RootNode.ChildList[].ChildList` |  | 23405 | 1 |  |  | `[]` (23405) |
| `ConditionTree.TreeList[].RootNode.ChildList[].Index` |  | 17915 | 31 | `0` | `1512` | `0` (15070), `2` (386), `1` (363) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IndexEnum.EnumName` |  | 17915 | 1 |  |  | `""` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IndexEnum.Name` |  | 17915 | 1 |  |  | `""` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IndexVariable.IsSingletonOwner` |  | 17915 | 1 |  |  | `false` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IndexVariable.OwnerName` |  | 17915 | 1 |  |  | `""` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IndexVariable.PropertyName` |  | 17915 | 1 |  |  | `""` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IsArray` |  | 17915 | 2 |  |  | `false` (14328), `true` (3587) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IsBitNo` |  | 17915 | 2 |  |  | `false` (17911), `true` (4) |
| `ConditionTree.TreeList[].RootNode.ChildList[].IsDynamicIndex` |  | 17915 | 1 |  |  | `false` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].UseEnumIndex` |  | 17915 | 1 |  |  | `false` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].Variable.IsSingletonOwner` |  | 17915 | 1 |  |  | `false` (17915) |
| `ConditionTree.TreeList[].RootNode.ChildList[].Variable.OwnerName` |  | 17915 | 5 |  |  | `"cFSMUnit"` (12573), `"cFSMEvent"` (5264), `"cFSMCamEv"` (57) |
| `ConditionTree.TreeList[].RootNode.ChildList[].Variable.PropertyName` |  | 17915 | 31 |  |  | `"IsEndSetMotion"` (5716), `"CountState"` (4257), `"EventFlag"` (2758) |
| `ConditionTree.TreeList[].RootNode.Operator` |  | 19313 | 8 | `0` | `17` | `1` (13365), `8` (4224), `0` (1038) |
| `Fsmattribute` |  | 1826 | 2 | `0` | `3` | `3` (1819), `0` (7) |
| `LastEditType` |  | 1826 | 1 | `0` | `0` | `0` (1826) |
| `OwnerObjectName` |  | 1826 | 5 |  |  | `"cFSMUnit"` (1579), `"cFSMEvent"` (190), `"cFSMOrder"` (34) |
| `RootCluster.Id` |  | 1826 | 1 | `0` | `0` | `0` (1826) |
| `RootCluster.InitialStateId` |  | 1826 | 23 | `0` | `31` | `0` (1280), `1` (149), `4` (146) |
| `RootCluster.NodeList[].ColorType` |  | 14686 | 8 | `0` | `7` | `0` (13023), `1` (354), `2` (273) |
| `RootCluster.NodeList[].ConditionTrainsitionFromAllId` |  | 14686 | 38 | `0` | `71` | `0` (14448), `4` (76), `7` (23) |
| `RootCluster.NodeList[].ExistConditionTrainsitionFromAll` |  | 14686 | 2 |  |  | `false` (14426), `true` (260) |
| `RootCluster.NodeList[].Id` |  | 14686 | 46 | `0` | `45` | `0` (1826), `1` (1742), `2` (1587) |
| `RootCluster.NodeList[].LinkList[].ConditionId` |  | 12905 | 55 | `0` | `66` | `0` (1667), `1` (1519), `2` (1338) |
| `RootCluster.NodeList[].LinkList[].DestinationNodeId` |  | 12905 | 47 | `0` | `4294967295` | `1` (1615), `2` (1562), `3` (1319) |
| `RootCluster.NodeList[].LinkList[].ExistCondition` |  | 12905 | 1 |  |  | `true` (12905) |
| `RootCluster.NodeList[].LinkList[].Name` |  | 12905 | 104 |  |  | `"s0000_t0000"` (2383), `"s0002_t0000"` (1740), `"s0001_t0000"` (1688) |
| `RootCluster.NodeList[].LinkListNum` |  | 14686 | 4 | `0` | `3` | `1` (12094), `0` (2246), `2` (227) |
| `RootCluster.NodeList[].Name` |  | 14686 | 149 |  |  | `"s0000"` (2653), `"s0002"` (2096), `"s0001"` (2058) |
| `RootCluster.NodeList[].OwnerId` |  | 14686 | 1 | `0` | `0` | `0` (14686) |
| `RootCluster.NodeList[].ProcessList[].CategoryName` |  | 23313 | 1 |  |  | `"cAIFSMProcessContainer"` (23313) |
| `RootCluster.NodeList[].ProcessList[].ContainerName` |  | 23313 | 57 |  |  | `"SetMotion"` (9824), `"SetNeck"` (2657), `"SetHeadCtrl"` (2570) |
| `RootCluster.NodeList[].ProcessList[].Parameter.BankNo` |  | 10732 | 15 | `0` | `20` | `8` (4319), `19` (1668), `0` (1081) |
| `RootCluster.NodeList[].ProcessList[].Parameter.Dir.X` |  | 11263 | 671 | `-0.99996` | `1.0` | `1.0` (9227), `-0.591494` (238), `0.552735` (173) |
| `RootCluster.NodeList[].ProcessList[].Parameter.Dir.Y` |  | 11263 | 641 | `-0.974188` | `1.0` | `0.0` (9274), `0.007867` (238), `0.014456` (173) |
| `RootCluster.NodeList[].ProcessList[].Parameter.Dir.Z` |  | 11263 | 654 | `-0.999952` | `0.999962` | `0.0` (9264), `-0.806271` (238), `0.833232` (173) |
| `RootCluster.NodeList[].ProcessList[].Parameter.EndFrame` |  | 10732 | 187 | `0.0` | `3000.0` | `0.0` (8636), `50.0` (252), `20.0` (218) |
| `RootCluster.NodeList[].ProcessList[].Parameter.FingerHokan` |  | 10732 | 20 | `0.0` | `120.0` | `5.0` (9729), `20.0` (563), `30.0` (213) |
| `RootCluster.NodeList[].ProcessList[].Parameter.FingerMotionNo` |  | 10732 | 24 | `0` | `100` | `0` (9517), `1` (236), `2` (219) |
| `RootCluster.NodeList[].ProcessList[].Parameter.FingerSpeed` |  | 10732 | 15 | `0.0` | `120.0` | `1.0` (10551), `0.3` (82), `0.4` (27) |
| `RootCluster.NodeList[].ProcessList[].Parameter.Hokan` |  | 10732 | 25 | `0.0` | `600.0` | `5.0` (5136), `30.0` (2276), `20.0` (1318) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsCallVoice` |  | 10732 | 2 |  |  | `true` (10425), `false` (307) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsDisableFall` |  | 10727 | 2 |  |  | `false` (10650), `true` (77) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsDispItem` |  | 10732 | 2 |  |  | `false` (10727), `true` (5) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsLoop` |  | 10732 | 2 |  |  | `false` (5689), `true` (5043) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsNullAngleFix` |  | 10732 | 2 |  |  | `false` (10688), `true` (44) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsNullTransFix` |  | 10732 | 1 |  |  | `false` (10732) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsNullTransOff` |  | 10732 | 2 |  |  | `false` (10670), `true` (62) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsSetDir` |  | 11263 | 2 |  |  | `false` (10360), `true` (903) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsSetEndFrame` |  | 10732 | 2 |  |  | `false` (9463), `true` (1269) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsUseFingerMotion` |  | 10732 | 2 |  |  | `false` (9347), `true` (1385) |
| `RootCluster.NodeList[].ProcessList[].Parameter.MotNo` |  | 10732 | 209 | `0` | `253` | `0` (3677), `1` (906), `230` (591) |
| `RootCluster.NodeList[].ProcessList[].Parameter.MotSpeed` |  | 10732 | 55 | `0.0` | `162.0` | `1.0` (7091), `0.8` (815), `0.7` (790) |
| `RootCluster.NodeList[].ProcessList[].Parameter.MotionSeOffBank` |  | 10727 | 5 | `-1` | `12` | `-1` (10700), `1` (12), `0` (9) |
| `RootCluster.NodeList[].ProcessList[].Parameter.Speed` |  | 11263 | 33 | `0.001` | `1.0` | `0.087266` (10952), `0.08726647` (51), `0.03` (38) |
| `RootCluster.NodeList[].ProcessList[].Parameter.StartFrame` |  | 10732 | 155 | `0.0` | `1450.0` | `0.0` (9825), `5.0` (91), `20.0` (68) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsDispWepMain` |  | 222 | 2 |  |  | `true` (164), `false` (58) |
| `RootCluster.NodeList[].ProcessList[].Parameter.IsDispWepSub` |  | 222 | 2 |  |  | `false` (188), `true` (34) |

And 355 fields more.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AIConditionTree` | 1811 |
| `AIConditionTreeConstF32Node` | 5885 |
| `AIConditionTreeOperationNode` | 20063 |
| `AIConditionTreeTreeInfo` | 19313 |
| `AIConditionTreeVariableNode` | 18667 |
| `AIConditionTreeVariableNodeVariableInfo` | 37334 |
| `AIDEnum` | 19313 |
| `AIEnumProp` | 18667 |
| `AIFSM` | 1826 |
| `AIFSMCluster` | 2430 |
| `AIFSMLink` | 19053 |
| `AIFSMNode` | 21115 |
| `AIFSMNodeProcess` | 30186 |
| `AIFSMNodeUIPos` | 21115 |
| `FSMBaseParamCallMessage` | 2379 |
| `FSMBaseParamCallMessageFortDefBattleStart` | 32 |
| `FSMBaseParamCallMessageFortDefCommon` | 88 |
| `FSMOrderParamAreaHit` | 7 |
| `FSMOrderParamBGMRequest` | 192 |
| `FSMOrderParamBGMStop` | 165 |
| `FSMOrderParamCallAnnounce` | 4 |
| `FSMOrderParamCallEvent` | 31 |
| `FSMOrderParamCallEventNpcId` | 217 |
| `FSMOrderParamCamera` | 419 |
| `FSMOrderParamFlagCommon` | 1528 |
| `FSMOrderParamFlagQuest` | 29 |
| `FSMOrderParamIsMyQuestFlag` | 506 |
| `FSMOrderParamJumpPos` | 3 |
| `FSMOrderParamQuestInfo` | 5 |
| `FSMOrderParamSetCallSe` | 82 |

And 38 classes more.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm`.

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

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md), [NPCs and dialogue](../../../explanation/features/npcs.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).
