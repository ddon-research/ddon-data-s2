---
status: reconstructed
---

# rMagicCommandWord

The command words of chanted magic: each record is a fixed array of 32 integers, one word sequence for a chant. The one file belongs to job 6 (`job06/.../chantcommand/magicword.mcw`), beside its [rMagicChantParam](rMagicChantParam.md) *([inferred](../../glossary.md#inferred) from the member and file names; what each integer stands for is not traced)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mcw` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cMagicCommandWord::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5d5d3fb6` |
| [Base chain](../../glossary.md#base-chain) | `rMagicCommandWord : rTbl2<cMagicCommandWord> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rMagicCommandWord.h`](/recompilation/src/DD_ONLINE/prog/rMagicCommandWord.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cMagicCommandWord>::load` (0x1a9c5a0), the default `loadCore` (0x1a9c6b0), then `rMagicCommandWord::loadData` (0x6a3920, recorded) per record, 128 bytes on disk (the one file: 15 records, 1,928 bytes): a loop of 32 `nDDOIO::readData` into `mWord.elems[i]`. `mWord` (0x8) is an `nDDOUtility::cArray<int, 32>` (the class's `unsignedArray` alias), so each element is a 4-byte `int`.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw` (1,928 bytes): 15 records of `cMagicCommandWord` (136 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

Every member (1) is a type the dump does not print, and no extractor JSON names them: no value to show.

## Data model

The command words of chanted magic: 15 [`cMagicCommandWord`](../../data-classes/game-data-tables/cMagicCommandWord.md) records of 32 integers, which [ddon-extractor](../../glossary.md#ddon-extractor) names (RAGEDAGNI, JUPITERSPAIN, ABHORRENTFOG, ...). A spell of [rMagicChantParam](rMagicChantParam.md) points at one by `mMagocCommandNo`. How the integers spell a word is not traced.

<!-- data-model:generated begin -->
The classes `rMagicCommandWord` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMagicCommandWord.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cMagicCommandWord`](../../data-classes/game-data-tables/cMagicCommandWord.md) | The 15 command words of job 6. | `MtObject` | 1 |
| `rMagicCommandWord::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rMagicCommandWord`

No data members.

### Nested types

#### `rMagicCommandWord::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cMagicCommandWord` | 1 | 136 | [`cMagicCommandWord`](../../data-classes/game-data-tables/cMagicCommandWord.md) |

### Readers

- `cpChantCommand::requestChantCommand` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- `cpChantCommand::setChantData` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMagicCommandWord`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 15 records of `cMagicCommandWord` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 0 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 15 | 15 | 15 | 15 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/job#/obj/pl/pl#/param/chantcommand/*.mcw` | 1 | 15 |

#### Field values

No field holds a printed value.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw` | 1,928 | `job06/obj/pl/pl000000/param/chantcommand` |
| `job06.arc:obj\pl\pl000000\param\chantcommand\magicword` | 320 packed, 1,928 unpacked | `.` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw.json`](/client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw.json).
