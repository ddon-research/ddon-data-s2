---
status: reconstructed
---

# rJobLevelUpTbl2

What a job gains per level: each record gives a level and the attack, defence, magic attack and magic defence for it, one file per job (`job01.jlt2` to `job09.jlt2`) *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jlt2` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cIncreaseParam2::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x6f98baa5` |
| [Base chain](../../glossary.md#base-chain) | `rJobLevelUpTbl2 : rTbl2<cIncreaseParam2> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rJobLevelUpTbl.h`](/recompilation/src/DD_ONLINE/prog/rJobLevelUpTbl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 9 loose files; 9 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 9 of 9 files |
| Save | own 0; derived 9 of 9 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cIncreaseParam2>::load` (0x1a95bb0), the default `loadCore` (0x1a95cc0), then `rJobLevelUpTbl2::loadData` (0x68da70) per record, 20 bytes on disk (every file: 22 records, 448 bytes). It returns false for a null record; otherwise five `readU32`, in member order:

| Field | Offset in `cIncreaseParam2` |
| --- | --- |
| `mLv` | 0x8 |
| `mAtk` | 0xc |
| `mDef` | 0x10 |
| `mMAtk` | 0x14 |
| `mMDef` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The base stats the gains add to are in [rJobBaseParam](rJobBaseParam.md), in the same folder.

## Sample values

`nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2` (448 bytes): 22 records of `cIncreaseParam2` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mLv` | `mAtk` | `mDef` | `mMAtk` | `mMDef` |
| --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 |
| 9 | 40 | 30 | 20 | 20 |
| 19 | 80 | 70 | 40 | 30 |
| 29 | 120 | 110 | 60 | 40 |
| 39 | 160 | 150 | 80 | 50 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 110 values compared.

## Data model

What a job gains as it levels: [`cIncreaseParam2`](../../data-classes/game-data-tables/cIncreaseParam2.md) bands every ten levels with the attack, defence, magic attack and magic defence gained, one file per job. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rJobLevelUpTbl2` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rJobLevelUpTbl2.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cIncreaseParam2`](../../data-classes/game-data-tables/cIncreaseParam2.md) | Level bands of one job, one file per job. | `MtObject` | 5 |
| `rJobLevelUpTbl2::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rJobLevelUpTbl2`

No data members.

### Nested types

#### `rJobLevelUpTbl2::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cIncreaseParam2` | 5 | 32 | [`cIncreaseParam2`](../../data-classes/game-data-tables/cIncreaseParam2.md) |

### Readers

- `sGame::createHumanParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJobLevelUpTbl2`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 198 records of `cIncreaseParam2` in 9 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 990 values compared in 9 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 9 | 198 | 22 | 22 | 22 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl#/param/jobleveluptbl/*.jlt2` | 9 | 198 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv` | 0x8 | 198 | 22 | `0` | `999` | `0` (9), `109` (9), `119` (9) |
| `mAtk` | 0xc | 198 | 58 | `0` | `690` | `200` (27), `110` (13), `0` (9) |
| `mDef` | 0x10 | 198 | 57 | `0` | `690` | `120` (28), `300` (16), `0` (9) |
| `mMAtk` | 0x14 | 198 | 60 | `0` | `790` | `200` (27), `300` (15), `0` (9) |
| `mMDef` | 0x18 | 198 | 61 | `0` | `690` | `110` (26), `300` (14), `0` (9) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 9 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 9 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2` | 448 | `base/obj/pl/pl000000/param/jobleveluptbl` |
| `nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/job07.jlt2` | 448 | `base/obj/pl/pl000000/param/jobleveluptbl` |
| `base.arc:obj\pl\pl000000\param\jobleveluptbl\job02` | 152 packed, 448 unpacked | `.` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2.json`](/client/02030004-v2/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2.json).
