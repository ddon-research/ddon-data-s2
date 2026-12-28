---
status: reconstructed
---

# rEmDmgTimerTbl

Per-enemy damage timers: for each type, a time in seconds or frames, one small file per enemy under `obj/em/<id>/params` *([inferred](../../glossary.md#inferred) from the member names; the unit of `mTimer` is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.dtt` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cEmDmgTimerTbl::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5a266dd0` |
| [Base chain](../../glossary.md#base-chain) | `rEmDmgTimerTbl : rTbl2<cEmDmgTimerTbl> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmDmgTimerTbl.h`](/recompilation/src/DD_ONLINE/prog/rEmDmgTimerTbl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 302 loose files; 302 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 302 of 302 files |
| Save | own 0; derived 302 of 302 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmDmgTimerTbl>::load` (0x1a865e0), the default `loadCore` (0x1a866f0), then `rEmDmgTimerTbl::loadData` (0x6663f0) per record, 8 bytes on disk (`em010100.dtt`: 2 records, 24 bytes):

| Field | Type | Offset in `cEmDmgTimerTbl` |
| --- | --- | --- |
| `mType` | `u32` | 0x8 |
| `mTimer` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.dtt` (24 bytes): 2 records of `cEmDmgTimerTbl` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mType` | `mTimer` |
| --- | --- |
| 1 | 60 |
| 2 | 60 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 4 values compared.

## Data model

An `rEmDmgTimerTbl` (`.dtt`, 302 files, one per enemy) lists an enemy's damage timers, each a kind (1 to 5) and a duration in frames (60 to 750) *(inferred from the names; no reader beyond the load)*.

<!-- data-model:generated begin -->
The classes `rEmDmgTimerTbl` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmDmgTimerTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmDmgTimerTbl`](../../data-classes/game-data-tables/cEmDmgTimerTbl.md) | One damage timer: its kind and duration. | `MtObject` | 2 |
| `rEmDmgTimerTbl::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmDmgTimerTbl`

No data members.

### Nested types

#### `rEmDmgTimerTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmDmgTimerTbl` | 2 | 16 | [`cEmDmgTimerTbl`](../../data-classes/game-data-tables/cEmDmgTimerTbl.md) |

### Readers

- `cpEmDmgTimer::setResource` (`recompilation/src/DD_ONLINE/prog/cpEmDmgTimer.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmDmgTimerTbl`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 868 records of `cEmDmgTimerTbl` in 302 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 1,736 values compared in 302 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 302 | 868 | 1 | 3 | 5 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.dtt` | 302 | 868 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mType` | 0x8 | 868 | 5 | `1` | `5` | `1` (299), `2` (298), `3` (154) |
| `mTimer` | 0xc | 868 | 18 | `0` | `750` | `0` (262), `60` (261), `600` (107) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.dtt`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 302 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 32 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 81 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.dtt` | 24 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM010901/obj/em/em010900/params/em010900.dtt` | 24 | `EM/EM010901/obj/em/em010900/params` |
| `nativePC/rom/EM/EM015815/obj/em/em015813/params/em015813.dtt` | 32 | `EM/EM015815/obj/em/em015813/params` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.dtt.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.dtt.json).
