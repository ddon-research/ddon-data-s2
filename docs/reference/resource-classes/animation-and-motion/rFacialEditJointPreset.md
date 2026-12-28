---
status: reconstructed
---

# rFacialEditJointPreset

A character-editor face preset: per face joint, a translation, rotation and scale to apply, one file per eye, mouth or other facial part *([inferred](../../glossary.md#inferred) from the record fields `mJntNo`, `mTrans`, `mRot`, `mScale` and the files' folder `edit/preset/face`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fedt_jntpreset` |
| Version | 256 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x06b6711a` |
| [Base chain](../../glossary.md#base-chain) | `rFacialEditJointPreset : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFacialEditJointPreset.h`](/recompilation/src/DD_ONLINE/prog/rFacialEditJointPreset.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 625 loose files; 625 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 625 of 625 files |
| Save | derived 625 of 625 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cFacialEditJointPreset` records, read by `rTbl2<cFacialEditJointPreset>::load` (0x1a8f970) and `loadCore` (0x1a8fa80). `rFacialEditJointPreset::loadData` (0x674b50) reads per record `mJntNo` (`s32`), then `mTrans`, `mRot` and `mScale` (three floats each).

## Sample values

`nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/face/eye0.fedt_jntpreset` (728 bytes): 18 records of `cFacialEditJointPreset` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mJntNo` |
| --- |
| 87 |
| 88 |
| 89 |
| 90 |
| 91 |

3 members the dump does not print and the extractor does not name are left out.

## Data model

A face preset of the character editor moves the face's joints: each `cFacialEditJointPreset` names a joint and the translation, rotation and scale to apply to it. The 625 presets, one per shape of an eye, a mouth or another facial part, hold 8,710 joint records over 65 face joints (numbers 80 to 223).

<!-- data-model:generated begin -->
The classes `rFacialEditJointPreset` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFacialEditJointPreset.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cFacialEditJointPreset`](../../data-classes/animation-and-motion/cFacialEditJointPreset.md) | One face joint's adjustment in a preset: its joint, translation, rotation and scale; 8,710 records over 625 presets. | `MtObject` | 4 |
| `rFacialEditJointPreset::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rFacialEditJointPreset`

No data members.

### Nested types

#### `rFacialEditJointPreset::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cFacialEditJointPreset` | 4 | 64 | [`cFacialEditJointPreset`](../../data-classes/animation-and-motion/cFacialEditJointPreset.md) |

### Readers

- `cpCharacterEdit::calcFacialEdit` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::getFacialEditJointPresetRes` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::getOrgJointPresetRes` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setFacialEditJointPresetRes` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setOrgJointPresetRes` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupBakeingEyePreset` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupBakeingMouthPreset` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupBakeingNosePreset` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupEyePreset` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupMouthPreset` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::setupNosePreset` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpCharacterEdit::updateBody` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rTbl2<cFacialEditJointPreset>::allocData` (`recompilation/src/DD_ONLINE/prog/rFacialEditJointPreset.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFacialEditJointPreset`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 8,710 records of `cFacialEditJointPreset` in 625 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 625 | 8,710 | 7 | 16 | 65 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/event/st#/st#ev#/obj/pl/pl#/edit/preset/face/*.fedt_jntpreset` | 372 | 5,045 |
| `nativePC/rom/character_edit/obj/pl/pl#/edit/preset/face/*.fedt_jntpreset` | 84 | 1,200 |
| `nativePC/rom/character_edit_facial/obj/pl/pl#/edit/preset/face/*.fedt_jntpreset` | 84 | 1,200 |
| `nativePC/rom/edit/eye#_fedt_jntpreset/obj/pl/pl#/edit/preset/face/*.fedt_jntpreset` | 36 | 648 |
| `nativePC/rom/edit/mouth#_fedt_jntpreset/obj/pl/pl#/edit/preset/face/*.fedt_jntpreset` | 24 | 384 |
| `nativePC/rom/edit/nose#_fedt_jntpreset/obj/pl/pl#/edit/preset/face/*.fedt_jntpreset` | 24 | 168 |
| `nativePC/rom/character_edit_common/obj/pl/pl#/edit/preset/face/*.fedt_jntpreset` | 1 | 65 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 8,710 | 65 | `80` | `223` | `100` (236), `206` (236), `207` (236) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/face/eye0.fedt_jntpreset`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rCharacterEditPresetPalette](../game-data-tables/rCharacterEditPresetPalette.md) | 84 DTI ids in 3 of 3 `.edt_pset_pal` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 9 and 61 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `character_edit.arc` and `character_edit_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/face/eye0.fedt_jntpreset` | 728 | `character_edit/obj/pl/pl000000/edit/preset/face` |
| `nativePC/rom/edit/mouth12_fedt_jntpreset/obj/pl/pl000000/edit/preset/face/mouth12.fedt_jntpreset` | 648 | `edit/mouth12_fedt_jntpreset/obj/pl/pl000000/edit/preset/face` |
| `character_edit_common.arc:obj\pl\pl000000\edit\preset\face\facial_normal_joint` | 904 packed, 2,608 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/face/eye0.fedt_jntpreset.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/face/eye0.fedt_jntpreset.json).
