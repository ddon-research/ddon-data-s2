---
status: reconstructed
---

# rMotionParam

The per-motion settings that go with a motion list: for each motion its blend frames, whether it continues, and its IK flags *([inferred](../../glossary.md#inferred) from the record fields `mInterFrame`, `mIsContinue`, `mIKFlag`, `mIKFlagFSM` and the files' folder `motion`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.motparam` |
| Version | 21 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x7f99f211` |
| [Base chain](../../glossary.md#base-chain) | `rMotionParam : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rMotionParam.h`](/recompilation/src/DD_ONLINE/prog/rMotionParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,183 loose files; 1,183 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1,183 of 1,183 files |
| Save | derived 1,183 of 1,183 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cMotionParam` records, read by `rTbl2<cMotionParam>::load` (0x1a9d110) and `loadCore` (0x1a9d220). `rMotionParam::loadData` (0x6a5060) reads per record `mInterFrame`, `mIsContinue`, `mIKFlag` and `mIKFlagFSM`. Every sampled file is 3,336 bytes with 256 records (`u32` at 0x4 in 64 of 64).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam` (3,336 bytes): 256 records of `cMotionParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mInterFrame` | `mIsContinue` | `mIKFlag` | `mIKFlagFSM` |
| --- | --- | --- | --- |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |
| -1 | false | 4 | 4 |

## Data model

A motion parameter file goes with a motion list: one `cMotionParam` per motion number, 256 per file, giving the frames of the blend into the motion, whether it continues from the one before and which IK stays on while it plays. Over the 1,183 files nearly every record keeps the defaults (a blend of -1 frames, IK bits 4), so a file mostly marks the few motions that differ. [Character animation](../../../explanation/resources/character-animation.md) puts it beside the other files of a body.

<!-- data-model:generated begin -->
The classes `rMotionParam` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMotionParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cMotionParam`](../../data-classes/animation-and-motion/cMotionParam.md) | One motion's blend and IK settings, by its motion number; 256 per file. | `MtObject` | 4 |
| `rMotionParam::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rMotionParam`

No data members.

### Nested types

#### `rMotionParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cMotionParam` | 4 | 24 | [`cMotionParam`](../../data-classes/animation-and-motion/cMotionParam.md) |

### Readers

- `cpJobBase::setJobMotionParam` (`recompilation/src/DD_ONLINE/prog/cpJobBase.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionParam`, which the export leaves out
- `uCharacter::getMotionInterFrame` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)
- `uCharacter::setMotionParam` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)
- `uCharacterEdit::setModel` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::updateMatrix` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::callbackPreSetMotion` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::setCustomSkillData` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::updateArmIK` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uMockUpModel::setMotionParam` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uMockUpModel::updateArmIK` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 302,847 records of `cMotionParam` in 1,183 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1,183 | 302,847 | 255 | 256 | 256 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/motion/em#_co/*.motparam` | 303 | 77,568 |
| `nativePC/rom/EM/EM#/obj/em/em#/motion/em#_dm/*.motparam` | 298 | 76,288 |
| `nativePC/rom/EM/EM#/obj/em/em#/motion/em#_at/*.motparam` | 277 | 70,912 |
| `nativePC/rom/job#_cs#/obj/pl/pl#/motion/m#/m#_at/*.motparam` | 72 | 18,432 |
| `nativePC/rom/EM/EM#/obj/em/em#/motion/em#_at_#/*.motparam` | 69 | 17,664 |
| `nativePC/rom/EM/EM#/obj/pl/pl#/motion/m#/m#_em/*.motparam` | 56 | 14,336 |
| `nativePC/rom/EM/EM#/obj/em/em#/motion/em#_np/*.motparam` | 25 | 6,400 |
| `nativePC/rom/EM/EM#/obj/em/em#/motion/em#_ex/*.motparam` | 10 | 2,560 |
| `nativePC/rom/job#/obj/pl/pl#/motion/m#/m#_at/*.motparam` | 10 | 2,559 |
| `nativePC/rom/job#/obj/pl/pl#/motion/m#/m#_co/*.motparam` | 10 | 2,560 |

And 33 patterns more.

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mInterFrame` | 0x8 | 302,847 | 8 | `-1` | `20` | `-1` (299,655), `0` (3,098), `10` (42) |
| `mIsContinue` | 0xc | 302,847 | 2 |  |  | `false` (286,547), `true` (16,300) |
| `mIKFlag` | 0x10 | 302,847 | 5 | `0` | `13` | `4` (300,652), `12` (1,999), `5` (137) |
| `mIKFlagFSM` | 0x14 | 302,847 | 7 | `4` | `15` | `4` (300,744), `12` (1,996), `7` (60) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 120 and 233 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the enemies' `.arc`, `Human.arc` and `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam` | 3,336 | `EM/EM010100/obj/em/em010100/motion/em010100_at` |
| `nativePC/rom/EM/EM011053/obj/pl/pl000000/motion/m0000/m0000_em/m0000_em.motparam` | 3,336 | `EM/EM011053/obj/pl/pl000000/motion/m0000/m0000_em` |
| `Human.arc:obj\pl\pl000000\motion\m0000\m0000_co\m0000_co` | 128 packed, 3,336 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam.json).
