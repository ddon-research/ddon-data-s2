---
status: reconstructed
---

# rAIPawnOrder

The orders a player can give [pawns](../../glossary.md#pawn): each row an order id, type, group and category, the frames it stays enabled, and the action it triggers or cancels *([inferred](../../glossary.md#inferred) from the members and the file name `pw_odr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pao` |
| Version | 15: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 15 in the one file |
| [DTI](../../glossary.md#dti) id | `0x3edae6e3` |
| [Base chain](../../glossary.md#base-chain) | `rAIPawnOrder : rTbl2<cAIPawnOrderParam> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAIPawnOrder.h`](/recompilation/src/DD_ONLINE/prog/rAIPawnOrder.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table; `loadCore` (0x6402a0) hands over to the default `rTbl2<T>::loadCore` (count 43 in the one file). `loadData` (0x640350) reads each `cAIPawnOrderParam` in this order: `mID`, `mOrderType`, `mOrderGroup`, `mOrderCategory` (`u32`), `mEnableFrame` (`f32`), `mOrderAttrFlag`, then `mOrderSpID` (the file order swaps these two against the member order), `mOrderAttrActID`, `mOrderAttrActGroup` (a word count and the words of a `cAIPawnActionGroupFlag`) and `mActionCancelFlag`. The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/game_common/pw/pw_odr.pao` (2,416 bytes): 43 records of `cAIPawnOrderParam` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mID` | 0 | 1 | 2 | 3 | 4 |
| `mOrderType` | 0 | 1 | 1 | 1 | 1 |
| `mOrderGroup` | 1 | 1 | 1 | 1 | 1 |
| `mOrderCategory` | 5 | 1 | 1 | 1 | 1 |
| `mEnableFrame` | 600 | 9000 | 27000 | 27000 | 27000 |
| `mOrderSpID` | 0 | 0 | 0 | 0 | 0 |
| `mOrderAttrFlag` | 0 | 35840 | 49160 | 163976 | 36864 |
| `mOrderAttrActID` | 3452816845 | 3452816845 | 3452816845 | 3452816845 | 3452816845 |

The first 8 of 10 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 387 values compared.

## Data model

The orders a player gives a pawn and what each one does to the pawn's actions: how long it holds, which action groups it allows and which running actions it cancels. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rAIPawnOrder` holds its data in: 4 types with 11 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAIPawnOrder.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIPawnOrderParam`](../../data-classes/ai-and-fsm/cAIPawnOrderParam.md) | One pawn order and what it allows or cancels. *(inferred)* | `cAIResource` | 10 |
| `rAIPawnOrder::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAIPawnOrder`

No data members.

### Nested types

#### `rAIPawnOrder::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIPawnOrderParam` | 10 | 64 | [`cAIPawnOrderParam`](../../data-classes/ai-and-fsm/cAIPawnOrderParam.md) |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `nDDOUtility::cBitSet<128>` | 1 | 16 | [`nDDOUtility::cBitSet<128>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-128.md) |

### Readers

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cPawnAIAction::findActInterfaceFromGroup` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::isActInterGroup` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::load` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnActInterActNo::checkEndCheckSpAttract` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::endWaitSpCatapultJump` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPrioThkCmd::addEnableActID` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportSameElemWithOrder` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetActInter::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetOrder::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetOrder::findPawnAIAction` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `convAIPawnElementGroupFlagToEnum` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `convertAIPawnActGroupOCDToOcd` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `convertAIPawnActGroupToOcd` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `cpPawnThink::isPawnOrderEnd` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderFailed` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderResetAction` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetOn` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerDn` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerDnOcd` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::isPawnOrderTargetPowerUp` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::movePawnOrder` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::movePrioThinkErosionRescue` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::updateEnableActInterface` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `execPrioThinkCore` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- and 11 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 43 records of `cAIPawnOrderParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 387 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 43 | 43 | 43 | 43 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/*.pao` | 1 | 43 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 43 | 43 | `0` | `44` | `0` (1), `1` (1), `10` (1) |
| `mOrderType` | 0xc | 43 | 4 | `0` | `3` | `1` (36), `2` (5), `0` (1) |
| `mOrderGroup` | 0x10 | 43 | 2 | `1` | `2` | `1` (38), `2` (5) |
| `mOrderCategory` | 0x14 | 43 | 5 | `1` | `5` | `2` (17), `1` (12), `3` (8) |
| `mEnableFrame` | 0x18 | 43 | 5 | `600` | `27000` | `27000` (18), `1800` (10), `9000` (8) |
| `mOrderSpID` | 0x1c | 43 | 3 | `0` | `2` | `0` (41), `1` (1), `2` (1) |
| `mOrderAttrFlag` | 0x20 | 43 | 29 | `0` | `75497608` | `164360` (8), `50463112` (4), `147530` (3) |
| `mOrderAttrActID` | 0x24 | 43 | 7 | `0` | `3562771128` | `3452816845` (34), `0` (3), `3562771128` (2) |
| `mActionCancelFlag` | 0x38 | 43 | 3 | `2` | `8` | `2` (38), `4` (4), `8` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/pw/pw_odr.pao`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/pw_odr.pao` | 2,416 | `game_common/pw` |
| `game_common.arc:pw\pw_odr` | 456 packed, 2,416 unpacked | `.` |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/pw_odr.pao.json`](/client/02030004-v2/game_common/pw/pw_odr.pao.json).
