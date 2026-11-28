---
status: reconstructed
---

# rAIFSM

A finite-state machine: clusters of nodes, the links between them and the processes each node runs, with an optional condition tree; events, quests and set objects (levers) use it to script behaviour *(inferred from the members and the folders the files sit in)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fsm` |
| Version | XFS 15, minor version 2 (`DATA_VERSION = 2`, passed to `deserializeBinary`); `u16` at 0x6 is 2 in 64 of 64 sampled files |
| DTI id | `0x66b45610` |
| Base chain | `rAIFSM : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/XFramework/rAIFSM.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1,826 loose; 1,826 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1,826 of 1,826 |
| Save | own 0; derived 1,826 of 1,826 |
| Status | whole |

## Inner workings

`rAIFSM::load` (0x11e6a40) is an [XFS](../../formats/xfs.md) object load: it builds an `MtSerializer` with a 64 KiB buffer and calls `deserializeBinary(in, 2, this, MODE_STATE)`, which fills the object's properties in place; on success it calls `setup()`. The properties land in:

- `mOwnerObjectName` (0x70, `MtString`);
- `mpRootCluster` (0x78, `cAIFSMCluster*`): a cluster holds `mInitialStateId` and `mNodeNum` nodes (`mpNodeList`);
- each `cAIFSMNode` has its links (`mLinkNum`, `mpLinkList` of `cAIFSMLink`: destination node and condition id), an optional sub-cluster, and processes (`mProcessNum`, `mpProcessList` of `cAIFSMNodeProcess`, each a parameter and update, state, exit, status-change, export and import processes);
- `mpConditionTree` (0x80, [`rAIConditionTree*`](rAIConditionTree.md)), embedded in the file;
- `mFSMAttribute` (0x88).

The class has no `save` of its own; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/event/st0100/st0100ev010/event/st0100/ev010/fsm/n0008.fsm` (8,566 bytes): one record. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `ConditionTree` | {TreeList: [8 entries]} |
| `Fsmattribute` | 3 |
| `LastEditType` | 0 |
| `OwnerObjectName` | "cFSMUnit" |
| `RootCluster` | {Id: 0, InitialStateId: 0, NodeList: [9 entries], OwnerNodeUniqueId: 0, …} |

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
