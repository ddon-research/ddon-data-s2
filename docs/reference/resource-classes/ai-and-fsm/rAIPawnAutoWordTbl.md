---
status: reconstructed
---

# rAIPawnAutoWordTbl

What a [pawn](../../glossary.md#pawn) says on its own: each row a situation, the message and sound numbers for each of nine personalities, and the automatic motion that goes with it *([inferred](../../glossary.md#inferred) from the members and the file name `talk_w`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.paw` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in the one file |
| [DTI](../../glossary.md#dti) id | `0x17cc6507` |
| [Base chain](../../glossary.md#base-chain) | `rAIPawnAutoWordTbl : rTbl2<cAIPawnAutoWordNode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h`](/recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (106 in the one file), then the records. `loadData` (0x63f740) reads each `cAIPawnAutoWordNode` as 21 `u32` values:

| Order | Member | Offset | Read |
| --- | --- | --- | --- |
| 1 | `mAutoWordSituationID` | 0x8 | `u32` |
| 2 | `mAutoCommonSituationID` | 0xc | `u32` |
| 3 | `mLinkAutoMotionType` | 0x10 | `u32` |
| 4 | `mPersonalityMsgNos.elems[0..8]` | 0x14 | 9 × `u32` |
| 5 | `mPersonalitySndNos.elems[0..8]` | 0x38 | 9 × `u32` |

The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/game_common/pw/talk_w.paw` (8,912 bytes): 106 records of `cAIPawnAutoWordNode` (96 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mAutoWordSituationID` | `mAutoCommonSituationID` | `mLinkAutoMotionType` | `mPersonalityMsgNos` † | `mPersonalitySndNos` † |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | [0, 1, 1, 1, …] (9) | [0, 1, 1, 1, …] (9) |
| 2 | 1 | 1 | [0, 2, 2, 2, …] (9) | [0, 2, 2, 2, …] (9) |
| 3 | 1 | 2 | [0, 3, 3, 3, …] (9) | [0, 3, 3, 3, …] (9) |
| 4 | 1 | 2 | [0, 4, 4, 4, …] (9) | [0, 4, 4, 4, …] (9) |
| 5 | 1 | 4 | [0, 5, 5, 5, …] (9) | [0, 5, 5, 5, …] (9) |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 318 values compared.

## Data model

The lines a pawn says without being asked, by situation: each entry names a situation, a gesture to play with the words, and one message and one voice number per pawn personality, so two pawns in the same situation can say different things. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rAIPawnAutoWordTbl` holds its data in: 3 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAIPawnAutoWordTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIPawnAutoWordNode`](../../data-classes/ai-and-fsm/cAIPawnAutoWordNode.md) | A line a pawn says on its own in a situation, one message per personality. *(inferred)* | `cAIResource` | 5 |
| `rAIPawnAutoWordTbl::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAIPawnAutoWordTbl`

No data members.

### Nested types

#### `rAIPawnAutoWordTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIPawnAutoWordNode` | 5 | 96 | [`cAIPawnAutoWordNode`](../../data-classes/ai-and-fsm/cAIPawnAutoWordNode.md) |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |

### Readers

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `rTbl2<cAIPawnAutoWordNode>::allocData` (`recompilation/src/DD_ONLINE/prog/rAIPawnAutoWordTbl.cpp`)
- `sAIPawnTalkMgr::initGame` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::lotAIPawnTalkWord` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sAIPawnTalkMgr::searchAIPawnTalkWordNode` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnAutoWordTbl`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 106 records of `cAIPawnAutoWordNode` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 318 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 106 | 106 | 106 | 106 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/*.paw` | 1 | 106 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mAutoWordSituationID` | 0x8 | 106 | 106 | `1` | `106` | `1` (1), `10` (1), `100` (1) |
| `mAutoCommonSituationID` | 0xc | 106 | 44 | `0` | `47` | `0` (34), `1` (6), `15` (3) |
| `mLinkAutoMotionType` | 0x10 | 106 | 5 | `0` | `4` | `0` (94), `2` (4), `4` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/pw/talk_w.paw`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

The motion table beside it is [rAIPawnAutoMotionTbl](rAIPawnAutoMotionTbl.md).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/talk_w.paw` | 8,912 | `game_common/pw` |
| `game_common.arc:pw\talk_w` | 744 packed, 8,912 unpacked | `.` |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/talk_w.paw.json`](/client/02030004-v2/game_common/pw/talk_w.paw.json).
