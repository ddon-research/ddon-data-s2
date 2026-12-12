---
status: reconstructed
---

# rFatAdjust

Body-fat corrections for the character editor: each record gives a fat threshold and the rotation and translation applied from it, one table each for custom, event and job bodies (`custom.fat_adjust`, `event.fat_adjust`, `job.fat_adjust`) *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fat_adjust` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cFatAdjust::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x3a4ac634` |
| [Base chain](../../glossary.md#base-chain) | `rFatAdjust : rTbl2<cFatAdjust> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFatAdjust.h`](/recompilation/src/DD_ONLINE/prog/rFatAdjust.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cFatAdjust>::load` (0x1a8fe90), the default `loadCore` (0x1a8ffa0), then `rFatAdjust::loadData` (0x674f40) per record, 28 bytes on disk (every file: 11 records, 316 bytes):

| Field | Type | Offset in `cFatAdjust` |
| --- | --- | --- |
| `mThreshold` | `f32` (`readF32`) | 0x8 |
| `mRot` | `MtVector3` (`readV3`, 12 bytes) | 0x10 |
| `mTrans` | `MtVector3` (`readV3`, 12 bytes) | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust` (316 bytes): 11 records of `cFatAdjust` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mThreshold` |
| --- |
| 0.5 |
| 0 |
| 0 |
| 0.5 |
| 0.5 |

2 members the dump does not print and the extractor does not name are left out.

## Data model

The character editor's body-fat correction: [`cFatAdjust`](../../data-classes/game-data-tables/cFatAdjust.md) records of a threshold and the rotation and translation applied above it, one file each for custom, event and job bodies. What the correction moves (a joint, a part) is not traced.

<!-- data-model:generated begin -->
The classes `rFatAdjust` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFatAdjust.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cFatAdjust`](../../data-classes/game-data-tables/cFatAdjust.md) | Corrections per body, one file each for custom, event and job bodies. | `MtObject` | 3 |
| `rFatAdjust::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rFatAdjust`

No data members.

### Nested types

#### `rFatAdjust::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cFatAdjust` | 3 | 48 | [`cFatAdjust`](../../data-classes/game-data-tables/cFatAdjust.md) |

### Readers

- `cpCharacterEdit::setCustomFatAdjust` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setEventFatAdjust` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setJobFatAdjust` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setup` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rTbl2<cFatAdjust>::allocData` (`recompilation/src/DD_ONLINE/prog/rFatAdjust.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFatAdjust`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 33 records of `cFatAdjust` in 3 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 33 | 11 | 11 | 11 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/preset/body/*.fat_adjust` | 3 | 33 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mThreshold` | 0x8 | 33 | 2 | `0` | `0.5` | `0.5` (29), `0` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust` | 316 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/job.fat_adjust` | 316 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `character_edit_common.arc:obj\pl\pl000000\edit\preset\body\event` | 32 packed, 316 unpacked | `.` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust.json).
