---
status: reconstructed
---

# rMagicCommandList

The chant commands of one magic job: per spell, three lists of stick directions (angles) for the easy, normal and hard input *([inferred](../../glossary.md#inferred) from the members and the file `job06/.../chantcommand.mgcc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mgcc` |
| Version | none; client build 02020005 (the file starts with the list's count) |
| [DTI](../../glossary.md#dti) id | `0x5a64b2bf` |
| [Base chain](../../glossary.md#base-chain) | `rMagicCommandList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rMagicCommand.h`](/recompilation/src/DD_ONLINE/prog/rMagicCommand.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rMagicCommandList::load` (0x6a17e0, a [recorded body](../../glossary.md#recorded-body)) reads a `u32` count, empties and reserves `mMagicCommandList` (0x70), and for each entry creates a `cMagicCommandList` and calls its `importBinary`, which fills `mMagicCommandListEasy`, `mMagicCommandListNormal` and `mMagicCommandListHard` (0x8, 0x28, 0x48), each a list of `cMagicCommand` (`mDegree`, `f32`). `rMagicCommandList::save` (0x6a1b20) writes the count and each entry's `exportBinary`.

## Sample values

`nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc` (1,900 bytes): 27 records in the extractor's `MagicCommandListTbl` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Easy` | `Hard` | `Normal` |
| --- | --- | --- |
| [1 entries] | [1 entries] | [1 entries] |
| [3 entries] | [7 entries] | [5 entries] |
| [3 entries] | [7 entries] | [5 entries] |
| [3 entries] | [7 entries] | [5 entries] |
| [3 entries] | [7 entries] | [5 entries] |

## Data model

The stick inputs of the chant commands *(inferred: the file `chantcommand.mgcc` in the job 6 folder and the member `mDegree`)*: 27 commands, each with its own list for easy, normal and hard (3, 5 and 7 directions for the second), each input a direction in degrees.

<!-- data-model:generated begin -->
The classes `rMagicCommandList` holds its data in: 3 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMagicCommandList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cMagicCommandList`](../../data-classes/game-data-other/cMagicCommandList.md) | The stick inputs of one chant command, for each difficulty: 27 in `chantcommand.mgcc` (the job 6 folder). | `MtObject` | 3 |
| `rMagicCommandList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rMagicCommandList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mMagicCommandList` | `MtTypedArray<cMagicCommandList>` | 32 | The 27 commands. |

### Nested types

#### `rMagicCommandList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cMagicCommand` | 1 | 16 | [`cMagicCommand`](../../data-classes/game-data-other/cMagicCommand.md) |
| `cMagicCommandList` | 3 | 104 | [`cMagicCommandList`](../../data-classes/game-data-other/cMagicCommandList.md) |

### Readers

- `cpChantCommand::getPoint` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- `cpChantCommand::getPointNum` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- `cpChantCommand::setChantData` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 27 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 27 | 27 | 27 | 27 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/job#/obj/pl/pl#/param/chantcommand/*.mgcc` | 1 | 27 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Easy[].Degree` |  | 79 | 16 | `0.0` | `337.0` | `45.0` (10), `180.0` (8), `22.0` (7) |
| `Hard[].Degree` |  | 183 | 16 | `0.0` | `337.0` | `315.0` (16), `45.0` (16), `0.0` (14) |
| `Normal[].Degree` |  | 131 | 17 | `0.0` | `337.0` | `45.0` (14), `180.0` (12), `22.0` (11) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `MagicCommand` | 393 |
| `MagicCommandList` | 27 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc` | 1,900 | `job06/obj/pl/pl000000/param/chantcommand` |
| `job06.arc:obj\pl\pl000000\param\chantcommand\chantcommand` | 496 packed, 1,900 unpacked | `.` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc.json`](/client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc.json).
