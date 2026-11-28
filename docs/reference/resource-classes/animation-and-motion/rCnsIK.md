---
status: reconstructed
---

# rCnsIK

An inverse-kinematics constraint for one limb, an arm or a leg, shared by the player model and the enemies of two- and four-legged shape *([inferred](../../glossary.md#inferred) from the base `rConstraint`, the file names `human_l_arm`, `em2leg_l_leg`, `em4leg_l_arm` and its use by [rIKCtrl](../animation-and-motion/rIKCtrl.md))*.

## At a glance

| | |
| --- | --- |
| Extension | `.ik` |
| Version | `DATA_VERSION` 4, the XFS minor version (`u16` at 0x6) |
| [DTI](../../glossary.md#dti) id | `0x5a7fea62` |
| Base chain | `rCnsIK : rConstraint : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/XFramework/rCnsIK.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 12 loose files; 12 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 12 of 12 files |
| Save | own 12 of 12 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCnsIK::load` (0x120d0f0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 4, `MODE_STATE`. `rCnsIK::save` (0x120d180) serializes it back as version 4 with the class's DTI. Both bodies are proven.

## Data model

<!-- data-model:generated begin -->
The classes `rCnsIK` holds its data in, from the DWARF layout records: 3 types with 6 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rCnsIK.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCnsIK::JointInfo` |  | `MtObject` | 6 |
| `rCnsIK::JointInfo::MyDTI` |  | `MtDTI` | 0 |
| `rCnsIK::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rCnsIK`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x78 | `mJoint` | `rCnsIK::JointInfo[16]` | 512 |  |
| 0x278 | `mJointNum` | `s32` |  |  |
| 0x27c | `mDir` | `s32` |  |  |
| 0x280 | `mUp` | `s32` |  |  |
| 0x284 | `mFitDir` | `s32` |  |  |
| 0x288 | `mFitUp` | `s32` |  |  |
| 0x28c | `mEffectorLimitEnable` | `bool` |  |  |
| 0x290 | `mEffPitchMin` | `f32` |  |  |
| 0x294 | `mEffPitchMax` | `f32` |  |  |
| 0x298 | `mEffRotMin` | `f32` |  |  |
| 0x29c | `mEffRotMax` | `f32` |  |  |
| 0x2a0 | `mEffDistMin` | `f32` |  |  |
| 0x2a4 | `mEffDistMax` | `f32` |  |  |
| 0x2a8 | `mJointLimitEnable` | `bool` |  |  |
| 0x2a9 | `mCollisionEnable` | `bool` |  |  |
| 0x2ac | `mHeelOffset` | `f32` |  |  |
| 0x2b0 | `mHeelHeight` | `f32` |  |  |
| 0x2b4 | `mFit` | `bool` |  |  |
| 0x2b8 | `mCheckGroundLengthUpper` | `f32` |  |  |
| 0x2bc | `mCheckGroundLengthLower` | `f32` |  |  |
| 0x2c0 | `mGroundLevel` | `f32` |  |  |
| 0x2c4 | `mCollisionMode` | `s32` |  |  |
| 0x2c8 | `mGroundDistAdapt` | `bool` |  |  |
| 0x2cc | `mEffLimitMode` | `s32` |  |  |
| 0x2d0 | `mJointLimitMode` | `s32` |  |  |
| 0x2d4 | `mEffectorBehavior` | `s32` |  |  |
| 0x2d8 | `mMotionFitDist` | `f32` |  |  |
| 0x2dc | `mMotionFitDisable` | `bool` |  |  |
| 0x2e0 | `mLimitCoord` | `s32` |  |  |
| 0x2f0 | `mLimitCoordOffset` | `MtVector3` | 16 |  |
| 0x300 | `mEffectorTargetModel` | `bool` |  |  |
| 0x304 | `mEffectorTargetJointNo` | `u32` |  |  |
| 0x308 | `mEffectorTargetModelEnable` | `bool` |  |  |
| 0x309 | `mUpVectorTargetModel` | `bool` |  |  |
| 0x30c | `mUpVectorTargetJointNo` | `u32` |  |  |
| 0x310 | `mUpVectorTargetModelEnable` | `bool` |  |  |
| 0x314 | `mEffectorControl` | `u32` |  |  |
| 0x320 | `mOffsetMat` | `MtMatrix` | 64 |  |
| 0x360 | `mTransScale` | `MtFloat3` | 12 |  |
| 0x36c | `mCenterPosOffset` | `MtFloat3` | 12 |  |
| 0x378 | `mCenterRefJntNo` | `s32` |  |  |
| 0x37c | `mUseScale` | `bool` |  |  |

### Nested types

#### `rCnsIK::JointInfo`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  |  |
| 0xc | `mRotMin` | `f32` |  |  |
| 0x10 | `mRotMax` | `f32` |  |  |
| 0x14 | `mOffset` | `f32` |  |  |
| 0x18 | `mScaleOffset` | `f32` |  |  |
| 0x1c | `mReverse` | `bool` |  |  |

#### `rCnsIK::JointInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rCnsIK::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `save` (`derived/rIKCtrl.save.cpp`)
- `uCnsDDOIK::set` (`shared/uCnsDDOIK.cpp`)
- `uCnsIK::set` (`shared/uCnsIK.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rIKCtrl](rIKCtrl.md) | four `cResPath<rCnsIK>` members (the first at 0x80); 70 DTI ids in 23 of 24 sampled `.ikctrl` |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 12 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of `Human.arc` and `em_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/ik/human_l_arm.ik` | 3,146 | `Human/obj/pl/pl000000/ik` |
| `nativePC/rom/em_common/obj/em/emParams/em4leg_l_arm.ik` | 3,146 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\em2leg_l_leg` | 728 packed, 3,146 unpacked | `nativePC/rom` |
