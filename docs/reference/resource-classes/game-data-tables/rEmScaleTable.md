---
status: reconstructed
---

# rEmScaleTable

Per-enemy bone scales over time: each record scales one bone to a vector at a frame. Most files are empty (47 of 64 sampled hold no record) *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esl` |
| Version | `u32` at 0x0 = 257 (`getDataVersion()`, `cEmScaleTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x57caa445` |
| [Base chain](../../glossary.md#base-chain) | `rEmScaleTable : rTbl2<cEmScaleTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmScaleTable.h`](/recompilation/src/DD_ONLINE/prog/rEmScaleTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 95 loose files; 95 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 95 of 95 files |
| Save | own 0; derived 95 of 95 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmScaleTable>::load` (0x1a88010), the default `loadCore` (0x1a88120), then `rEmScaleTable::loadData` (0x669190) per record, 20 bytes on disk (`em010300.esl`: 2 records, 48 bytes; an empty table is 8 bytes):

| Field | Type | Offset in `cEmScaleTable` |
| --- | --- | --- |
| `mBoneNo` | `u32` | 0x8 |
| `mFrame` | `f32` | 0xc |
| `mScale` | `MtVector3` (`readV3`) | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.esl` (48 bytes): 2 records of `cEmScaleTable` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mBoneNo` | `mFrame` | `mScale` † |
| --- | --- | --- |
| 7 | 30 | {X: 1, Y: 1, Z: 1} |
| 7 | 15 | {X: 1.5, Y: 1.5, Z: 1.5} |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 4 values compared.

## Data model

An `rEmScaleTable` (`.esl`, 95 files) lists joint scale changes of an enemy: which joint, over how many frames, to which scale *(inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rEmScaleTable` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmScaleTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmScaleTable`](../../data-classes/game-data-tables/cEmScaleTable.md) | One joint scale change of an enemy. | `MtObject` | 3 |
| `rEmScaleTable::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmScaleTable`

No data members.

### Nested types

#### `rEmScaleTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmScaleTable` | 3 | 32 | [`cEmScaleTable`](../../data-classes/game-data-tables/cEmScaleTable.md) |

### Readers

- `cpStatusChange::setChangeStatusBit` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setEnemyStatusChange` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- `cpStatusChange::setScaleTable` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmScaleTable`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 82 records of `cEmScaleTable` in 24 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 164 values compared in 24 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 24 | 82 | 2 | 2 | 8 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.esl` | 24 | 82 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBoneNo` | 0x8 | 82 | 8 | `4` | `237` | `7` (24), `100` (16), `105` (16) |
| `mFrame` | 0xc | 82 | 4 | `0` | `60` | `15` (38), `60` (20), `0` (12) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.esl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 95 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 10 hits in 7 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 95 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.esl` | 48 | `EM/EM010300/obj/em/em010300/params` |
| `nativePC/rom/EM/EM015100/obj/em/em015100/params/em015100.esl` | 8 | `EM/EM015100/obj/em/em015100/params` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.esl.json`](/client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.esl.json).
