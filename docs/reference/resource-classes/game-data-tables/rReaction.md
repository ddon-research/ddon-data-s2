---
status: reconstructed
---

# rReaction

An enemy's scripted reactions: each record gives a trigger, up to four conditions (all or any of them), up to four weighted actions, each with a land, air and down action number, and a forced-reaction and option flag *(the purpose is [inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rac` |
| Version | `u32` at 0x0 = 13 (`getDataVersion()`; `cReaction::DATA_VERSION` is a `u16` 13) |
| [DTI](../../glossary.md#dti) id | `0x7f20baca` |
| [Base chain](../../glossary.md#base-chain) | `rReaction : rTbl2<cReaction> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rReaction.h`](/recompilation/src/DD_ONLINE/prog/rReaction.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 25 loose files; 25 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 25 of 25 files |
| Save | own 0; derived 25 of 25 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cReaction>::load` (0x1aa3cb0), the default `loadCore` (0x1aa3dc0), then `rReaction::loadData` (0x6b9380, a [recorded body](../../glossary.md#recorded-body)) per record, 189 bytes on disk (`em015310.rac`: 5 records, 953 bytes; `em022000.rac`: 2 records, 386 bytes; an empty table is 8 bytes). The trigger comes first, before the conditions it sits after in memory:

| Order | Field | On disk | Offset in `cReaction` |
| --- | --- | --- | --- |
| 1 | `mReactTrigger`: `mTrigger`, `mParam`, `mParam1`, `mCount` | `u32` each, 16 bytes | 0xb0 |
| 2 | `mReactCondition[4]` (`REACT_COND_NUM`), each `mCondition` (`u32`), `mParam0` and `mParam1` (`u64`), `mCkAndOR` (`u32`), `mReverse` (`u8`, nonzero is true) | 25 bytes each | 0x8 |
| 3 | `mAllCondition` | `u8`, nonzero is true | 0xa8 |
| 4 | `mReactAction[4]` (`REACT_ACT_NUM`), each `mPercent`, `mActNoLand`, `mActNoAir`, `mActNoDown` | `u32` each, 16 bytes | 0xc8 |
| 5 | `mForceReaction` | `u32` | 0x128 |
| 6 | `mOptionFlg` | `u32` | 0x130 |

`mActPrio` (`u32`, 0x12c) is not read. The two flags are read byte by byte from the reader's buffer, refilling it when empty (an inlined read).

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015310/obj/em/em015310/params/em015310.rac` (953 bytes): 5 records of `cReaction` (312 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mReactCondition` † | `mAllCondition` | `mReactTrigger` † | `mReactAction` † | `mForceReaction` | `mActPrio` | `mOptionFlg` |
| --- | --- | --- | --- | --- | --- | --- |
| [4 entries] | true | {Count: 0, Param: 0, Param1: 0, Trigger: 17, …} | [4 entries] | 4 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 0, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 1, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 2, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |
| [4 entries] | true | {Count: 0, Param: 3, Param1: 0, Trigger: 16, …} | [4 entries] | 2 | 1 | 0 |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 15 values compared.

## Data model

An enemy's scripted reactions: each [`cReaction`](../../data-classes/game-data-tables/cReaction.md) is a [trigger](../../data-classes/game-data-tables/cReaction.cTrigger.md), up to four [conditions](../../data-classes/game-data-tables/cReaction.cCondition.md) (all or any) and up to four weighted [actions](../../data-classes/game-data-tables/cReaction.cAction.md), each with a ground, air and down form. 25 enemies carry a file. See [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rReaction` holds its data in: 5 types with 20 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rReaction.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cReaction`](../../data-classes/game-data-tables/cReaction.md) | The scripted reactions of one enemy, 25 files. | `MtObject` | 7 |
| [`cReaction::cAction`](../../data-classes/game-data-tables/cReaction.cAction.md) | Four per reaction. | `MtObject` | 4 |
| [`cReaction::cCondition`](../../data-classes/game-data-tables/cReaction.cCondition.md) | Four per reaction. | `MtObject` | 5 |
| `rReaction::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rReaction`

No data members.

### Nested types

#### `rReaction::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cReaction` | 7 | 312 | [`cReaction`](../../data-classes/game-data-tables/cReaction.md) |
| `cReaction::cAction` | 4 | 24 | [`cReaction::cAction`](../../data-classes/game-data-tables/cReaction.cAction.md) |
| `cReaction::cCondition` | 5 | 40 | [`cReaction::cCondition`](../../data-classes/game-data-tables/cReaction.cCondition.md) |
| `cReaction::cTrigger` | 4 | 24 | [`cReaction::cTrigger`](../../data-classes/game-data-tables/cReaction.cTrigger.md) |

### Readers

- `cpReaction::checkCondDamageAng` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::checkCondition` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::isTriggerCheck` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::move` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::selectReaction` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::setResource` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `cpReaction::setTriggerFlag` (`recompilation/src/DD_ONLINE/prog/cpReaction.cpp`)
- `rTbl2<cReaction>::allocData` (`recompilation/src/DD_ONLINE/prog/rReaction.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rReaction`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 107 records of `cReaction` in 24 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 321 values compared in 24 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 24 | 107 | 1 | 4 | 8 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.rac` | 24 | 107 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mAllCondition` | 0xa8 | 107 | 2 |  |  | `false` (57), `true` (50) |
| `mForceReaction` | 0x128 | 107 | 4 | `0` | `4` | `0` (50), `4` (28), `2` (27) |
| `mActPrio` | 0x12c | 107 | 1 | `1` | `1` | `1` (107) |
| `mOptionFlg` | 0x130 | 107 | 3 | `0` | `4` | `0` (96), `4` (8), `3` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM015310/obj/em/em015310/params/em015310.rac`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 25 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015310/obj/em/em015310/params/em015310.rac` | 953 | `EM/EM015310/obj/em/em015310/params` |
| `nativePC/rom/EM/EM022000/obj/em/em022000/params/em022000.rac` | 386 | `EM/EM022000/obj/em/em022000/params` |
| `EM/EM010210.arc:obj\em\em010210\params\em010210` | 16 packed, 8 unpacked | `EM` |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json`](/client/02030004-v2/EM/EM015310/obj/em/em015310/params/em015310.rac.json).
