---
status: reconstructed
---

# rCnsIK

An inverse-kinematics constraint for one limb, an arm or a leg, shared by the player model and the enemies of two- and four-legged shape *([inferred](../../glossary.md#inferred) from the base `rConstraint`, the file names `human_l_arm`, `em2leg_l_leg`, `em4leg_l_arm` and its use by [rIKCtrl](../animation-and-motion/rIKCtrl.md))*.

## At a glance

| | |
| --- | --- |
| Extension | `.ik` |
| Version | `DATA_VERSION` 4, the [XFS](../../glossary.md#xfs) minor version (`u16` at 0x6) |
| [DTI](../../glossary.md#dti) id | `0x5a7fea62` |
| [Base chain](../../glossary.md#base-chain) | `rCnsIK : rConstraint : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/XFramework/rCnsIK.h`](/recompilation/src/XFramework/rCnsIK.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 12 loose files; 12 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 12 of 12 files |
| Save | own 12 of 12 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCnsIK::load` (0x120d0f0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 4, `MODE_STATE`. `rCnsIK::save` (0x120d180) serializes it back as version 4 with the class's DTI. Both bodies are proven.

## Data model

An IK constraint describes one limb's chain, an arm or a leg: up to 16 joints with their bend limits, the axes the chain bends in, limits on where its end may reach, and how the end is fitted to the ground (heel offset and height, how far the ground is looked for). It is stored as an XFS object, and [rIKCtrl](rIKCtrl.md) names one per limb. The meanings rest on the member names.

<!-- data-model:generated begin -->
The classes `rCnsIK` holds its data in: 3 types with 6 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCnsIK.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCnsIK::JointInfo` | One joint of the limb's chain: its joint number, rotation limits, offsets and whether it bends the other way. | `MtObject` | 6 |
| `rCnsIK::JointInfo::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rCnsIK::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rCnsIK`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x78 | `mJoint` | `rCnsIK::JointInfo[16]` | 512 | The chain's joints from the root of the limb to its end, up to 16 `JointInfo`; `mJointNum` of them are used. |
| 0x278 | `mJointNum` | `s32` |  | The number of joints in the chain. *(inferred: the name)* |
| 0x27c | `mDir` | `s32` |  | The axis of the chain's joints that points along the limb. *(inferred: the name)* |
| 0x280 | `mUp` | `s32` |  | The axis that points to the side the limb bends towards. *(inferred: the name)* |
| 0x284 | `mFitDir` | `s32` |  | The end joint's axis that is turned to the ground when it fits. *(inferred: the name)* |
| 0x288 | `mFitUp` | `s32` |  | The end joint's up axis when it fits. *(inferred: the name)* |
| 0x28c | `mEffectorLimitEnable` | `bool` |  | Whether the goal (the effector) is held inside the limits below. *(inferred: the name)* |
| 0x290 | `mEffPitchMin` | `f32` |  | The lowest pitch of the goal around the limb's root. *(inferred: the name)* |
| 0x294 | `mEffPitchMax` | `f32` |  | The highest pitch of the goal. *(inferred: the name)* |
| 0x298 | `mEffRotMin` | `f32` |  | The smallest turn of the goal around the limb's root. *(inferred: the name)* |
| 0x29c | `mEffRotMax` | `f32` |  | The largest turn of the goal. *(inferred: the name)* |
| 0x2a0 | `mEffDistMin` | `f32` |  | The nearest the goal may come to the limb's root. *(inferred: the name)* |
| 0x2a4 | `mEffDistMax` | `f32` |  | The farthest the goal may be. *(inferred: the name)* |
| 0x2a8 | `mJointLimitEnable` | `bool` |  | Whether the joints' own `mRotMin` and `mRotMax` limits apply. *(inferred: the name)* |
| 0x2a9 | `mCollisionEnable` | `bool` |  | Whether the limb's end is checked against the ground. *(inferred: the name)* |
| 0x2ac | `mHeelOffset` | `f32` |  | The heel's offset from the end joint, for a foot. *(inferred: the name)* |
| 0x2b0 | `mHeelHeight` | `f32` |  | The heel's height above the ground. *(inferred: the name)* |
| 0x2b4 | `mFit` | `bool` |  | Whether the end joint is turned to fit the ground's slope. *(inferred: the name)* |
| 0x2b8 | `mCheckGroundLengthUpper` | `f32` |  | How far above the end the ground is looked for. *(inferred: the name)* |
| 0x2bc | `mCheckGroundLengthLower` | `f32` |  | How far below the end the ground is looked for. *(inferred: the name)* |
| 0x2c0 | `mGroundLevel` | `f32` |  | The height taken as the ground when none is found. *(inferred: the name)* |
| 0x2c4 | `mCollisionMode` | `s32` |  | How the ground is found. *(inferred: the name)* |
| 0x2c8 | `mGroundDistAdapt` | `bool` |  | Whether the limb adapts to the distance to the ground. *(inferred: the name)* |
| 0x2cc | `mEffLimitMode` | `s32` |  | How the goal's limits are applied. *(inferred: the name)* |
| 0x2d0 | `mJointLimitMode` | `s32` |  | How the joints' limits are applied. *(inferred: the name)* |
| 0x2d4 | `mEffectorBehavior` | `s32` |  | How the goal follows its target. *(inferred: the name)* |
| 0x2d8 | `mMotionFitDist` | `f32` |  | The distance within which the animation's pose is fitted to the goal. *(inferred: the name)* |
| 0x2dc | `mMotionFitDisable` | `bool` |  | Whether that fitting is off. *(inferred: the name)* |
| 0x2e0 | `mLimitCoord` | `s32` |  | The coordinate frame the limits are given in. *(inferred: the name)* |
| 0x2f0 | `mLimitCoordOffset` | `MtVector3` | 16 | An offset of that frame. *(inferred: the name)* |
| 0x300 | `mEffectorTargetModel` | `bool` |  | Whether the goal is a joint of another model. *(inferred: the name)* |
| 0x304 | `mEffectorTargetJointNo` | `u32` |  | That model's joint. *(inferred: the name)* |
| 0x308 | `mEffectorTargetModelEnable` | `bool` |  | Whether the target model is used now. *(inferred: the name)* |
| 0x309 | `mUpVectorTargetModel` | `bool` |  | Whether the bend direction comes from a joint of another model. *(inferred: the name)* |
| 0x30c | `mUpVectorTargetJointNo` | `u32` |  | That model's joint. *(inferred: the name)* |
| 0x310 | `mUpVectorTargetModelEnable` | `bool` |  | Whether that target is used now. *(inferred: the name)* |
| 0x314 | `mEffectorControl` | `u32` |  | Bits of how the goal is controlled. *(inferred: the name)* |
| 0x320 | `mOffsetMat` | `MtMatrix` | 64 | A matrix applied to the goal. *(inferred: the name)* |
| 0x360 | `mTransScale` | `MtFloat3` | 12 | A scale of the goal's translation, per axis. *(inferred: the name)* |
| 0x36c | `mCenterPosOffset` | `MtFloat3` | 12 | An offset of the centre position. *(inferred: the name)* |
| 0x378 | `mCenterRefJntNo` | `s32` |  | The joint the centre follows. *(inferred: the name)* |
| 0x37c | `mUseScale` | `bool` |  | Whether the model's scale is applied. *(inferred: the name)* |

### Nested types

#### `rCnsIK::JointInfo`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  | The model's joint number. *(inferred: the name)* |
| 0xc | `mRotMin` | `f32` |  | The joint's smallest bend. *(inferred: the name)* |
| 0x10 | `mRotMax` | `f32` |  | The joint's largest bend. *(inferred: the name)* |
| 0x14 | `mOffset` | `f32` |  | An offset of the joint's bend. *(inferred: the name)* |
| 0x18 | `mScaleOffset` | `f32` |  | An offset of the joint's scale. *(inferred: the name)* |
| 0x1c | `mReverse` | `bool` |  | Whether the joint bends the other way, as a knee does against an elbow. *(inferred: the name)* |

#### `rCnsIK::JointInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rCnsIK::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpIKCtrl::init` (`recompilation/src/DD_ONLINE/prog/cpIKCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rIKCtrl`, which the export leaves out
- `uCnsDDOIK::set` (`recompilation/src/DD_ONLINE/prog/uCnsDDOIK.cpp`)
- `uCnsDDOIK::setResource` (`recompilation/src/DD_ONLINE/prog/uCnsDDOIK.cpp`)
- `uCnsIK::set` (`recompilation/src/XFramework/uCnsIK.cpp`)
- `uCnsIK::setResource` (`recompilation/src/XFramework/uCnsIK.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 12 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rIKCtrl](rIKCtrl.md) | four `cResPath<rCnsIK>` members (the first at 0x80); 70 DTI ids in 23 of 24 sampled `.ikctrl` |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 12 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `Human.arc` and `em_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/ik/human_l_arm.ik` | 3,146 | `Human/obj/pl/pl000000/ik` |
| `nativePC/rom/em_common/obj/em/emParams/em4leg_l_arm.ik` | 3,146 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\em2leg_l_leg` | 728 packed, 3,146 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/ik/human_l_arm.ik.json`](/client/02030004-v2/Human/obj/pl/pl000000/ik/human_l_arm.ik.json).
