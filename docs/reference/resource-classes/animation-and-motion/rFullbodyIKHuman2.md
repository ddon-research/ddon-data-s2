---
status: reconstructed
---

# rFullbodyIKHuman2

A full-body inverse-kinematics setup for a humanoid skeleton, used by the player model and by two-legged enemies *([inferred](../../glossary.md#inferred) from the class name, the file names `human` and `em2leg` and its use by [rIKCtrl](../animation-and-motion/rIKCtrl.md))*.

## At a glance

| | |
| --- | --- |
| Extension | `.fbik_human2` |
| Version | `DATA_VERSION` 0, the XFS minor version (`u16` at 0x6) |
| [DTI](../../glossary.md#dti) id | `0x6e931118` |
| Base chain | `rFullbodyIKHuman2 : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/XFramework/rFullbodyIKHuman2.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 2 loose files; 2 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 2 of 2 files |
| Save | own 2 of 2 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFullbodyIKHuman2::load` (0xe43ef0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 0, `MODE_STATE`. `rFullbodyIKHuman2::save` (0xe43f70) serializes it back as version 0 with the class's DTI. Both bodies are proven.

## Data model

<!-- data-model:generated begin -->
The classes `rFullbodyIKHuman2` holds its data in, from the DWARF layout records: 3 types with 4 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rFullbodyIKHuman2.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFullbodyIKHuman2::JointAssign` |  | `MtObject` | 4 |
| `rFullbodyIKHuman2::JointAssign::MyDTI` |  | `MtDTI` | 0 |
| `rFullbodyIKHuman2::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rFullbodyIKHuman2`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mPri` | `u32` |  |  |
| 0x74 | `mIteration` | `u32` |  |  |
| 0x78 | `mUpperBodyRotRate` | `f32` |  |  |
| 0x7c | `mUpperBodyTransRate` | `f32` |  |  |
| 0x80 | `mUpperBodySyncRate` | `f32` |  |  |
| 0x84 | `mLowerBodyRotRate` | `f32` |  |  |
| 0x88 | `mLowerBodyTransRate` | `f32` |  |  |
| 0x8c | `mLowerBodySyncRate` | `f32` |  |  |
| 0x90 | `mHeadLookAtRate` | `f32` |  |  |
| 0x94 | `mUpperBodyLookAtRate` | `f32` |  |  |
| 0x98 | `mLowerBodyLookAtRate` | `f32` |  |  |
| 0x9c | `mWaistHeightLimit` | `f32` |  |  |
| 0xa0 | `mJointAssign` | `rFullbodyIKHuman2::JointAssign[27]` | 1296 |  |
| 0x5b0 | `mRCollarRotBlend` | `f32` |  |  |
| 0x5b4 | `mLCollarRotBlend` | `f32` |  |  |
| 0x5b8 | `mRCollarUpBlend` | `f32` |  |  |
| 0x5bc | `mRCollarDownBlend` | `f32` |  |  |
| 0x5c0 | `mRCollarFrontBlend` | `f32` |  |  |
| 0x5c4 | `mRCollarBackBlend` | `f32` |  |  |
| 0x5c8 | `mLCollarUpBlend` | `f32` |  |  |
| 0x5cc | `mLCollarDownBlend` | `f32` |  |  |
| 0x5d0 | `mLCollarFrontBlend` | `f32` |  |  |
| 0x5d4 | `mLCollarBackBlend` | `f32` |  |  |
| 0x5d8 | `mSpineUpperRotRate` | `f32` |  |  |
| 0x5dc | `mSpine0RotRate` | `f32` |  |  |
| 0x5e0 | `mSpine1RotRate` | `f32` |  |  |
| 0x5e4 | `mSpine2RotRate` | `f32` |  |  |
| 0x5e8 | `mSpine3RotRate` | `f32` |  |  |
| 0x5ec | `mSpine4RotRate` | `f32` |  |  |

### Nested types

#### `rFullbodyIKHuman2::JointAssign`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mFBIKJntNo` | `u32` |  |  |
| 0xc | `mTargetJntNo` | `u32` |  |  |
| 0x10 | `mEffOffset` | `MtVector3` | 16 |  |
| 0x20 | `mRotate` | `bool` |  |  |

#### `rFullbodyIKHuman2::JointAssign::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFullbodyIKHuman2::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `save` (`derived/rIKCtrl.save.cpp`)
- `uFullbodyIKHuman2::init` (`shared/uFullbodyIKHuman2.cpp`)
- `uFullbodyIKHuman2::setResource` (`shared/uFullbodyIKHuman2.cpp`)
- `uFullbodyIKHumanDDO::init` (`shared/uFullbodyIKHumanDDO.cpp`)
- `uFullbodyIKHumanDDO::setResource` (`shared/uFullbodyIKHumanDDO.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rIKCtrl](rIKCtrl.md) | member `mFullbodyIKResPath` at 0xa0 |
| held by | [rArchive](../../formats/archive.md) | entries of `Human.arc` and `em_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/ik/human.fbik_human2` | 2,824 | `Human/obj/pl/pl000000/ik` |
| `nativePC/rom/em_common/obj/em/emParams/em2leg.fbik_human2` | 2,824 | `em_common/obj/em/emParams` |
| `Human.arc:obj\pl\pl000000\ik\human` | 680 packed, 2,824 unpacked | `nativePC/rom` |
