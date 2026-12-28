---
status: partial
---

# rPriorityThink

The [pawns](../../glossary.md#pawn)' priority thinking: coded rules, each a list of commands (add targets, test conditions, return an action) with a priority and the orders that disable it *([inferred](../../glossary.md#inferred) from the class and command names)*. It is out of the [census](../../glossary.md#census)'s scope because its one PC file names a class the PS4 build does not have.

## At a glance

| | |
| --- | --- |
| Extension | `.ptk` |
| Version | 47: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 47 in the one file |
| [DTI](../../glossary.md#dti) id | `0x1f296ec9` |
| [Base chain](../../glossary.md#base-chain) | `rPriorityThink : rTbl2<cPrioThkCode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPriorityThink.h`](/recompilation/src/DD_ONLINE/prog/rPriorityThink.h) |

## Status

!!! warning "Partial"
    Out of scope, and not one the host translates: the one PC `.ptk` names DTI `0x6901500b`, a class the PS4 [ELF](../../glossary.md#elf) does not have, so the PS4 load fails on it. This is a difference between the PC data and the PS4 build, not a gap in the reconstruction's code. With a class of the project's own in its place ([`library/src/extensions.h`](/recompilation/library/src/extensions.h)), the file loads.

| | |
| --- | --- |
| In scope | no: a whole-root line in the format [census](../../glossary.md#census) (differs: a class the PS4 build lacks) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file, with the project's own class in place of the missing one |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| Status | out of scope: the PS4 build's own classes do not load the file |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table. After the version, `loadCore` (0x6d07a0) reads one `u32` (named `magic_act` in [DWARF](../../glossary.md#dwarf)) and calls the default `rTbl2<T>::loadCore`. `loadData` (0x6d0710) reads each `cPrioThkCode`: `mCommands` (0x8) with `nDDOIO::readMtArrayEx`, which creates each command from a DTI id in the file *(inferred: the failing file names a DTI)*; the commands are the `cPrioThkCmd*` classes (`Add…`, `Is…`, `Con…`, `Fil…`, `Ret…`). Then come `mPrio` (0x28, `s32`), `mID` (0x2c), `mDisableOrder` (0x30) and `mDisableTypeFlag` (0x50) as word count and words, and `mCodeFlag` (0x54). The load presumably fails at the command whose DTI the PS4 build lacks *(inferred)*.

## Data model

A pawn's priority thinking: a list of entries, each with a priority and the commands it runs, and the orders that switch it off. The pawn takes the highest entry that applies. *(inferred: the names)*

<!-- data-model:generated begin -->
The classes `rPriorityThink` holds its data in: 6 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPriorityThink.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cPrioThkCode`](../../data-classes/ai-and-fsm/cPrioThkCode.md) | One entry of a pawn's priority thinking: a priority, the commands it runs and the orders that turn it off. *(inferred)* | `cAIResource` | 6 |
| `rPriorityThink::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rPriorityThink`

No data members.

### Nested types

#### `rPriorityThink::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `cPrioThkCmd` | 0 | 8 | [`cPrioThkCmd`](../../data-classes/ai-and-fsm/cPrioThkCmd.md) |
| `cPrioThkCode` | 6 | 88 | [`cPrioThkCode`](../../data-classes/ai-and-fsm/cPrioThkCode.md) |
| `nDDOUtility::cBitSet<256>` | 1 | 32 | [`nDDOUtility::cBitSet<256>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-256.md) |
| `nDDOUtility::cBitSet<4>` | 1 | 4 | [`nDDOUtility::cBitSet<4>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-4.md) |

### Readers

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cPawnActInterActBindAnchor::load` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPrioThkCmdAddAnimalCoop::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddAnimalProtect::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddBase::addResultAllEnemy` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddBase::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddBreakTarget::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddCoreNearTarget::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemy::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyClimb::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyHp::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEnemyRange::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddErosionRequest::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddEvaluation::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddHiPrioEnemy::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddParty::checkSub` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyAction::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyHp::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyHpForShift::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyOcd::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyStamina::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdAddPartyStatus::checkEx` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdConCureSpot::check` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- and 79 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 192 records of `cPrioThkCode` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 192 | 192 | 192 | 192 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/*.ptk` | 1 | 192 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mPrio` | 0x28 | 192 | 146 | `4600` | `19100` | `10800` (12), `6000` (8), `13300` (6) |
| `mID` | 0x2c | 192 | 9 | `184288121` | `4294967295` | `4294967295` (179), `763396170` (5), `607571041` (2) |
| `mCodeFlag` | 0x54 | 192 | 3 | `0` | `3` | `0` (103), `1` (88), `3` (1) |

#### Decoded sample

`nativePC/rom/pawn/pw/priothk.ptk` (26603 bytes): 192 records of `cPrioThkCode`, the first 5 shown, decoded by the reconstruction's own `load`.

| Field | Offset | #0 | #1 | #2 | #3 | #4 |
| --- | --- | --- | --- | --- | --- | --- |
| `mCommands` | 0x8 | `(unprinted)` | `(unprinted)` | `(unprinted)` | `(unprinted)` | `(unprinted)` |
| `mPrio` | 0x28 | `19100` | `19000` | `18900` | `18800` | `18700` |
| `mID` | 0x2c | `4294967295` | `4294967295` | `4294967295` | `4294967295` | `4294967295` |
| `mDisableOrder` | 0x30 | `(unprinted)` | `(unprinted)` | `(unprinted)` | `(unprinted)` | `(unprinted)` |
| `mDisableTypeFlag` | 0x50 | `(unprinted)` | `(unprinted)` | `(unprinted)` | `(unprinted)` | `(unprinted)` |
| `mCodeFlag` | 0x54 | `1` | `1` | `1` | `0` | `0` |

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry (the [harness](../../glossary.md#harness) stops at the sanitizer report) |

## Layout differences

Not a layout difference the host can translate: the PC file holds an object of a class that exists only in the PC build ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/priothk.ptk` | 26,603 | `pawn/pw` |
| `pawn.arc:pw\priothk` | 3,544 packed, 26,603 unpacked | `.` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/priothk.ptk.json`](/client/02030004-v2/pawn/pw/priothk.ptk.json).
