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
| Header | `recompilation/src/DD_ONLINE/prog/rMotionParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1,183 loose files; 1,183 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1,183 of 1,183 files |
| Save | derived 1,183 of 1,183 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cMotionParam` records, read by `rTbl2<cMotionParam>::load` (0x1a9d110) and `loadCore` (0x1a9d220). `rMotionParam::loadData` (0x6a5060) reads per record `mInterFrame`, `mIsContinue`, `mIKFlag` and `mIKFlagFSM`. Every sampled file is 3,336 bytes with 256 records (`u32` at 0x4 in 64 of 64).

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam` (3,336 bytes): 256 records of `cMotionParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rMotionParam` holds its data in, from the DWARF layout records: 2 types with 4 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cMotionParam::MyDTI::newInstance` (`shared/rMotionParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rMotionParam.cpp`)
- `getDataNum` (`shared/rMotionParam.cpp`)
- `load` (`shared/rMotionParam.cpp`)
- `loadCore` (`shared/rMotionParam.cpp`)
- `save` (`derived/rMotionParam.save.cpp`)
- `uCharacter::setMotionParam` (`shared/uCharacter.cpp`)
- `uHuman::callbackPreSetMotion` (`shared/uHuman.cpp`)
- `uMockUpModel::setMotionParam` (`shared/uMockUpModel.cpp`)
- `~rTbl2` (`shared/rMotionParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 120 and 233 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of the enemies' `.arc`, `Human.arc` and `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.motparam` | 3,336 | `EM/EM010100/obj/em/em010100/motion/em010100_at` |
| `nativePC/rom/EM/EM011053/obj/pl/pl000000/motion/m0000/m0000_em/m0000_em.motparam` | 3,336 | `EM/EM011053/obj/pl/pl000000/motion/m0000/m0000_em` |
| `Human.arc:obj\pl\pl000000\motion\m0000\m0000_co\m0000_co` | 128 packed, 3,336 unpacked | `nativePC/rom` |
