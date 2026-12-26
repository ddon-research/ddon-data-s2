---
status: reconstructed
---

# rMotionList

A set of animations (motions) for a character, enemy, object or cut scene: per motion its curve parameters, sequence pages and key frames *(from the load's `nMotion::MOTION_INFO`, `MOTION_PARAM`, `SEQUENCE_INFO` and `KEYFRAME_INFO` records; the uses are [inferred](../../glossary.md#inferred) from the files' folders `motion` and `event/.../list/motion`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lmt` |
| Version | `DATA_VERSION` 67 (`u16` at 0x4, after the magic `LMT\0`) |
| [DTI](../../glossary.md#dti) id | `0x76820d81` |
| [Base chain](../../glossary.md#base-chain) | `rMotionList : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/XFramework/rMotionList.h`](/recompilation/src/XFramework/rMotionList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit motion offsets, `pc32`) |
| Files | 1,818 loose files; 1,818 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line, returns false |
| Load | 1,818 of 1,818 files |
| Save | own 0,; derived 1,818 of 1,818 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rMotionList::load` (0x11d8af0, a [recorded body](../../glossary.md#recorded-body)) clears the object, reads the whole stream into one block and relocates it:

1. An empty stream fails. The block becomes `mpHdr`, a `MOTION_LIST_HDR`; `magic` must be 0x544d4c (`LMT\0`) and `version` `DATA_VERSION`.
2. For each of `motion_num` slots, a non-null `pmotion[i]` offset becomes a pointer to an `nMotion::MOTION_INFO`, and its `param` offset a pointer to its `MOTION_PARAM` array.
3. Unless the motion shares its parameters (`duplicate & D_MOTION`), each of `param_num` parameters has `pparam` relocated, and `pparamex` too for every type other than `T_UNKNOWN`, `T_VECTOR3_CONST`, `T_QUATERNION3_CONST`, `T_LINEARKEY`, `T_POLAR3KEY`, `T_VECTOR3` and `T_QUATERNION4`.
4. `seq_info` is relocated, and unless `D_SEQUENCE` each of the `MAX_SEQPAGE` pages' `seq` arrays.
5. With `kf_num` key frames, `kf_info` is relocated, and unless `D_KEYFRAME` each key frame's `key`.

`rMotionList::save` (0x11d8ce0) returns false; the [round trip](../../glossary.md#round-trip) goes through a derived save that writes the block back with every pointer turned into its offset.

## Data model

A motion list is a character's, an enemy's or an object's set of animations, one file per body or cut scene. The file is one block that the load relocates in place: a header with a numbered slot per motion, then per motion an `nMotion::MOTION_INFO` with its length, loop frame and root pose, its curves (one `nMotion::MOTION_PARAM` per animated joint channel, a position, rotation or scale of one joint), its sequence pages (flags over frame ranges that time actions during the motion) and its key frame tracks. A motion can share its curves, pages or key frames with another (the `duplicate` bits), and an empty slot keeps the numbers of the motions after it. [Character animation](../../../explanation/resources/character-animation.md) explains how the motion files and the joint and IK files around them work together.

<!-- data-model:generated begin -->
The classes `rMotionList` holds its data in: 7 types with 60 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMotionList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rMotionList::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rMotionList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHdr` | `rMotionList::MOTION_LIST_HDR*` |  | The whole file as one block, read and relocated in place by `load`: the header, then the motions it points at. |

### Nested types

#### `rMotionList::MOTION_LIST_HDR`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The file's magic, 0x544d4c (`LMT\0`); `load` fails on any other. |
| 0x4 | `version` | `u16` |  | The format version, which must equal `DATA_VERSION`. |
| 0x6 | `motion_num` | `u16` |  | The number of motion slots in `pmotion`; a slot may be empty. |
| 0x8 | `pmotion` | `nMotion::MOTION_INFO* [1]` |  | One file offset per motion slot, which `load` turns into a pointer to its `nMotion::MOTION_INFO`; a null offset is an empty slot, so motion numbers keep their place. |

#### `rMotionList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nMotion::KEYFRAME_INFO` | 8 | 16 | [`nMotion::KEYFRAME_INFO`](../../data-classes/animation-and-motion/nMotion.KEYFRAME_INFO.md) |
| `nMotion::KEYINFO_U32` | 14 | 16 | [`nMotion::KEYINFO_U32`](../../data-classes/animation-and-motion/nMotion.KEYINFO_U32.md) |
| `nMotion::MOTION_INFO` | 17 | 96 | [`nMotion::MOTION_INFO`](../../data-classes/animation-and-motion/nMotion.MOTION_INFO.md) |
| `nMotion::MOTION_PARAM` | 13 | 48 | [`nMotion::MOTION_PARAM`](../../data-classes/shared/nMotion.MOTION_PARAM.md) |
| `nMotion::SEQUENCE_INFO` | 4 | 80 | [`nMotion::SEQUENCE_INFO`](../../data-classes/animation-and-motion/nMotion.SEQUENCE_INFO.md) |

### Readers

- `cPlActWpnBow::setLowerWaitMotion` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cStaminaCtrl::stProcParam::convertFromSequence` (`recompilation/src/DD_ONLINE/prog/cStaminaCtrl.cpp`)
- `cpBakeJointHuman::setBakeMotion` (`recompilation/src/DD_ONLINE/prog/cpBakeJointHuman.cpp`)
- `cpJob03::callbackUpdateAfter` (`recompilation/src/DD_ONLINE/prog/cpJob03.cpp`)
- `cpJobBase::setJobMotion` (`recompilation/src/DD_ONLINE/prog/cpJobBase.cpp`)
- `nMotion::setupParam` (`recompilation/src/XFramework/nMotion.cpp`)
- `rCameraList::load` (`recompilation/src/XFramework/rCameraList.cpp`)
- `rGeometry2::cGeometryArray::move` (`recompilation/src/XFramework/rGeometry2.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCameraList`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionList`, which the export leaves out
- `uCharacterSelect::moveLoadUnit` (`recompilation/src/DD_ONLINE/prog/uCharacterSelect.cpp`)
- `uCharacterSelect::updateModel` (`recompilation/src/DD_ONLINE/prog/uCharacterSelect.cpp`)
- `uDDOModel::getMotionInfo` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uHuman::setCustomSkillData` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)
- `uMockUpModel::getMotionMaxFrame` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uMockUpModel::setEmotionList` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uModel::Motion::calcKeyFrame` (`recompilation/src/XFramework/uModelMotion.cpp`)
- `uModel::Motion::calcSequence` (`recompilation/src/XFramework/uModelMotion.cpp`)
- `uModel::getMotionListProp` (`recompilation/src/XFramework/uModel.cpp`)
- `uModel::setMotionList` (`recompilation/src/XFramework/uModelMotion.cpp`)
- `uModel::setupMotionParam` (`recompilation/src/XFramework/uModelMotion.cpp`)
- `uUIMockUp::setupFromSaveData` (`recompilation/src/DD_ONLINE/prog/uUIMockUp.cpp`)
- `uUIMockUp::setupModelContext` (`recompilation/src/DD_ONLINE/prog/uUIMockUp.cpp`)
- `uUIMockUp::setupMyPlayerModel` (`recompilation/src/DD_ONLINE/prog/uUIMockUp.cpp`)
- and 1 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1,818 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (429 loads); 26 paths and 10 DTI ids in its files |
| named by | [rOmParam](../game-data-tables/rOmParam.md) | 56 DTI ids in 2 of 2 `.omp` |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 135 and 296 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc`, `MyRoom.arc` and the enemies' and events' `.arc` |

## Layout differences

The offsets in the PC file are 4 bytes; the PS4 relocates 8-byte `size_t` slots. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt` | 55,324 | `EM/EM010100/obj/em/em010100/motion/em010100_at` |
| `nativePC/rom/event/st0120/st0120ev000/event/st0120/ev000/list/motion/npc0013_000.lmt` | 80,724 | `event/st0120/st0120ev000/event/st0120/ev000/list/motion` |
| `Human.arc:obj\pl\pl000000\motion\m0000\m0000_co\m0000_co` | 436,328 packed, 581,036 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json).
