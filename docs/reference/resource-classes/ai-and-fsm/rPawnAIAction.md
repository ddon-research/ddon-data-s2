---
status: partial
---

# rPawnAIAction

The [pawns](../../glossary.md#pawn)' action catalogue: per action, its group, life and stand-off frames, the action interfaces it runs, the jobs that may use it, the use rate and range, and the stamina window it needs *([inferred](../../glossary.md#inferred) from the members and the file name `pwact_tbl`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.paa` |
| Version | 68 (`DATA_VERSION`): `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 68 in the one file |
| [DTI](../../glossary.md#dti) id | `0x42307d4f` |
| [Base chain](../../glossary.md#base-chain) | `rPawnAIAction : rTbl2<cPawnAIAction> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPawnAI.h`](/recompilation/src/DD_ONLINE/prog/rPawnAI.h) |

## Status

!!! warning "Partial"
    Its one file does not load on the reconstruction's host: the load reaches the record constructor `cPawnAIAction::cPawnAIAction()`, which the reconstruction has no body for yet (a trap). With no load, there is no [round trip](../../glossary.md#round-trip) either.

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 0 of 1 (trap in load: `cPawnAIAction::cPawnAIAction()`) |
| Save | own 0; derived 0 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | partial: load 0 of 1; round trip 0 of 1 (no own or derived save) |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with its own `loadCore` (0x6caec0): after the version it reads two `u32` words ([DWARF](../../glossary.md#dwarf) names them `magic_act` and `magic_other`), the record count with `readDataValue`, allocates the records with `allocData` (which constructs each `cPawnAIAction`), and reads each by `loadData` (0x6caeb0), which calls the record's own `cPawnAIAction::load`. A record holds, among 30 members, `mPawnActID` (0x8), `mGroup` (0xc), `mLifeFrame` and `mStandOffFrame` (0x1c, 0x20), `mpActInters` (0x28, `MtTypedArray<cPawnAIActInter>`: a name id and an owned command interface each), the command control, cancel and check flags, `mEnableJobFlag` (0x54), `mUseRate` and `mUseRangeMin`/`Max` (0x60 to 0x68), and the stamina limits (0x74 onwards).

## Data model

The actions a pawn may choose in battle and the rules for choosing: each `cPawnAIAction` says how far the target may be, at what stamina the action is worth using (six weights from very low to very high stamina), for which jobs, which ally HP calls for a support action and what can interrupt it. *(inferred: the names; the readers are listed below)*

<!-- data-model:generated begin -->
The classes `rPawnAIAction` holds its data in: 11 types with 40 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPawnAIAction.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cPawnAIAction`](../../data-classes/ai-and-fsm/cPawnAIAction.md) | One pawn action and the rules for picking it: range, stamina, HP of allies, jobs and interruptions. *(inferred)* | `cAIResource` | 30 |
| `rPawnAIAction::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rPawnAIAction`

No data members.

### Nested types

#### `rPawnAIAction::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `cPawnAIActInter` | 2 | 24 | [`cPawnAIActInter`](../../data-classes/ai-and-fsm/cPawnAIActInter.md) |
| `cPawnAIAction` | 30 | 176 | [`cPawnAIAction`](../../data-classes/ai-and-fsm/cPawnAIAction.md) |
| `cPawnActInterBase` | 2 | 16 | [`cPawnActInterBase`](../../data-classes/ai-and-fsm/cPawnActInterBase.md) |
| `nDDOUtility::cBitSet<10>` | 1 | 4 | [`nDDOUtility::cBitSet<10>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-10.md) |
| `nDDOUtility::cBitSet<11>` | 1 | 4 | [`nDDOUtility::cBitSet<11>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-11.md) |
| `nDDOUtility::cBitSet<128>` | 1 | 16 | [`nDDOUtility::cBitSet<128>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-128.md) |
| `nDDOUtility::cBitSet<22>` | 1 | 4 | [`nDDOUtility::cBitSet<22>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-22.md) |
| `nDDOUtility::cBitSet<33>` | 1 | 8 | [`nDDOUtility::cBitSet<33>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-33.md) |
| `nDDOUtility::cScopedPtr<cPawnActInterBase>` | 1 | 8 | [`nDDOUtility::cScopedPtr<cPawnActInterBase>`](../../data-classes/ai-and-fsm/nDDOUtility.cScopedPtr-cPawnActInterBase.md) |

### Readers

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cPawnActInterface::addPawnActInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::addPawnActInterPre` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::getActiveActInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::reqBreakActInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterface::updateActInterfacePre` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPrioThkCmd::addEnableActID` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::calcDoAction` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::getProperTarget` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportAfter` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportNearEm` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPartyNoElmC` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPartyNoEnchant` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportPre` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmd::isEnableActInterSupportSameElemWithOrder` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetActInter::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkCureArrow` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkCureSpot` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkJob10AreaSupport` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealArrow` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealArrow2` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealArrowCS13` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealingMe` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealingPointMiddle` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetHealAct::checkHealingSpiritAreaMiddle` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- and 21 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry (the [harness](../../glossary.md#harness) stops at the constructor placeholder) |

[rPriorityThink](rPriorityThink.md)'s commands point to these actions (`cPrioThkCmd::mpPawnAct`, `cPawnAIAction*`).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/pwact_tbl.paa` | 79,044 | `pawn/pw` |
| `pawn.arc:pw\pwact_tbl` | 8,488 packed, 79,044 unpacked | `.` |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pwact_tbl.paa.json`](/client/02030004-v2/pawn/pw/pwact_tbl.paa.json).
