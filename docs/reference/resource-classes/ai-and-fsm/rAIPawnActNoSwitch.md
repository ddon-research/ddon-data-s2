---
status: reconstructed
---

# rAIPawnActNoSwitch

A table that maps an enemy's action number to the [pawn](../../glossary.md#pawn) action that answers it, with a type flag per row; one file per pawn behaviour set *([inferred](../../glossary.md#inferred) from the record's members and the file names `pw_act_sw_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pas` |
| Version | 5: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 5 in 11 of 11 files |
| [DTI](../../glossary.md#dti) id | `0x7c253e96` |
| [Base chain](../../glossary.md#base-chain) | `rAIPawnActNoSwitch : rTbl2<cAIPawnActNoSwitch> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.h`](/recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 11 loose; 11 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 11 of 11 files |
| Save | own 0; derived 11 of 11 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table. After the version, the class's own `loadCore` (0x63ec10) reads one more `u32` (named `magic` in [DWARF](../../glossary.md#dwarf)) and then hands over to the default `rTbl2<T>::loadCore`: a record count, then the records. Each record is read by `loadData` (0x63ee70) into a `cAIPawnActNoSwitch`:

| Order | Member | Offset | Read |
| --- | --- | --- | --- |
| 1 | `mEmActNo` | 0x8 | `u32` |
| 2 | `mPwActNo` | 0xc | `u32` |
| 3 | `mTypeFlag` | 0x10 | a `u32` word count, then that many words (`cPwActSwTypeFlag`) |

The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/pawn/pw/pw_act_sw_00.pas` (252 bytes): 15 records of `cAIPawnActNoSwitch` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mEmActNo` | `mPwActNo` |
| --- | --- |
| 0 | 3028586926 |
| 3 | 821632837 |
| 6 | 2904120968 |
| 12 | 3028586926 |
| 14 | 3028586926 |

1 member the dump does not print and the extractor does not name is left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 30 values compared.

## Data model

A pawn reacts to what enemies do: this table maps an enemy action number to the pawn action it answers with, and flags of the switch's type. The names are the evidence; ddon-extractor reads the same three fields. *(inferred)*

<!-- data-model:generated begin -->
The classes `rAIPawnActNoSwitch` holds its data in: 3 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAIPawnActNoSwitch.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIPawnActNoSwitch`](../../data-classes/ai-and-fsm/cAIPawnActNoSwitch.md) | One switch: when an enemy starts an action, the pawn action it maps to. *(inferred)* | `MtObject` | 3 |
| `rAIPawnActNoSwitch::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAIPawnActNoSwitch`

No data members.

### Nested types

#### `rAIPawnActNoSwitch::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIPawnActNoSwitch` | 3 | 24 | [`cAIPawnActNoSwitch`](../../data-classes/ai-and-fsm/cAIPawnActNoSwitch.md) |
| `nDDOUtility::cBitSet<6>` | 1 | 4 | [`nDDOUtility::cBitSet<6>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-6.md) |

### Readers

- `cpPawnThink::addAIPawnActNoSwitchRes` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::reqActInterIDEmActNo` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::setup` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `rAIPawnEmParam::loadData` (`recompilation/src/DD_ONLINE/prog/rAIPawnEmParam.cpp`)
- `rTbl2<cAIPawnActNoSwitch>::allocData` (`recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnActNoSwitch`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAIPawnActNoSwitch`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 182 records of `cAIPawnActNoSwitch` in 11 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 364 values compared in 11 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 11 | 182 | 12 | 15 | 23 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/*.pas` | 11 | 182 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmActNo` | 0x8 | 182 | 42 | `0` | `4209` | `4096` (10), `4097` (10), `4098` (10) |
| `mPwActNo` | 0xc | 182 | 146 | `18618877` | `4294102298` | `1950224573` (10), `2385587678` (10), `821632837` (5) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/pawn/pw/pw_act_sw_00.pas`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 11 loaded by the harness |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 10 in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family: `u32` version, `u32` record count, then the records field by field ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/pw_act_sw_00.pas` | 252 | `pawn/pw` |
| `nativePC/rom/pawn/pw/pw_act_sw_03.pas` | 316 | `pawn/pw` |
| `pawn.arc:pw\pw_act_sw_10` | 176 packed, 284 unpacked | `.` |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/pawn/pw/pw_act_sw_00.pas.json`](/client/02030004-v2/pawn/pw/pw_act_sw_00.pas.json).
