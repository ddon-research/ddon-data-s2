---
status: reconstructed
---

# rCharacterEditMuscle

The body-shape vectors of the character editor, one file per sex (`human_f_muscle`, `human_m_muscle`): per entry, the fat-plus, fat-minus and muscle offsets *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edt_muscle` |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`, `cCharacterEditMuscle::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x4b0c7373` |
| [Base chain](../../glossary.md#base-chain) | `rCharacterEditMuscle : rTbl2<cCharacterEditMuscle> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharacterEditMuscle.h`](/recompilation/src/DD_ONLINE/prog/rCharacterEditMuscle.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCharacterEditMuscle>::load` (0x1a7de60), the default `loadCore` (0x1a7df70), then `rCharacterEditMuscle::loadData` (0x653850) per record, 36 bytes on disk (both samples: 22 records, 800 bytes):

| Field | Type | Offset in `cCharacterEditMuscle` |
| --- | --- | --- |
| `mFatP` | `MtVector3` (`readV3`) | 0x10 |
| `mFatM` | `MtVector3` | 0x20 |
| `mMuscle` | `MtVector3` | 0x30 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle` (800 bytes): 22 records of `cCharacterEditMuscle` (64 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

Every member (3) is a type the dump does not print, and no extractor JSON names them: no value to show.

## Data model

An `rCharacterEditMuscle` (`human_f_muscle`, `human_m_muscle`, 22 records each) holds, per joint, the scale the body takes as the editor's fat slider rises or falls and as the muscle slider rises *(inferred from the members' names; no reader beyond the load)*.

<!-- data-model:generated begin -->
The classes `rCharacterEditMuscle` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharacterEditMuscle.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharacterEditMuscle`](../../data-classes/game-data-tables/cCharacterEditMuscle.md) | One joint's scale under the fat and muscle sliders. | `MtObject` | 3 |
| `rCharacterEditMuscle::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCharacterEditMuscle`

No data members.

### Nested types

#### `rCharacterEditMuscle::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharacterEditMuscle` | 3 | 64 | [`cCharacterEditMuscle`](../../data-classes/game-data-tables/cCharacterEditMuscle.md) |

### Readers

- `cpCharacterEdit::getMuscle` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::getMuscleConstRes` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setMuscleConstRes` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::updateBody` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditMuscle`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 44 records of `cCharacterEditMuscle` in 2 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 44 | 22 | 22 | 22 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/preset/body/*.edt_muscle` | 2 | 44 |

#### Field values

No field holds a printed value.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle` | 800 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/human_m_muscle.edt_muscle` | 800 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `character_edit_common.arc:obj\pl\pl000000\edit\preset\body\human_m_muscle` | 240 packed, 800 unpacked | rom root |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle.json).
