---
status: reconstructed
---

# rFullbodyIKHuman2

A full-body inverse-kinematics setup for a humanoid skeleton, used by the player model and by two-legged enemies *([inferred](../../glossary.md#inferred) from the class name, the file names `human` and `em2leg` and its use by [rIKCtrl](../animation-and-motion/rIKCtrl.md))*.

## At a glance

| | |
| --- | --- |
| Extension | `.fbik_human2` |
| Version | `DATA_VERSION` 0, the [XFS](../../glossary.md#xfs) minor version (`u16` at 0x6) |
| [DTI](../../glossary.md#dti) id | `0x6e931118` |
| [Base chain](../../glossary.md#base-chain) | `rFullbodyIKHuman2 : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/XFramework/rFullbodyIKHuman2.h`](/recompilation/src/XFramework/rFullbodyIKHuman2.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 2 loose files; 2 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 2 of 2 files |
| Save | own 2 of 2 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rFullbodyIKHuman2::load` (0xe43ef0) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 0, `MODE_STATE`. `rFullbodyIKHuman2::save` (0xe43f70) serializes it back as version 0 with the class's DTI. Both bodies are proven.

## Data model

A full-body IK setup ties a solver's 27 body points to a humanoid model's joints and says how far the upper body, lower body, spine and collarbones may turn and move to reach the limbs' goals and a look-at target. It is stored as an XFS object, for the player model and for two-legged enemies; [rIKCtrl](rIKCtrl.md) names it. The meanings rest on the member names.

<!-- data-model:generated begin -->
The classes `rFullbodyIKHuman2` holds its data in: 3 types with 4 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFullbodyIKHuman2.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rFullbodyIKHuman2::JointAssign` | One of the 27 body points of the solver, tied to a joint of the model with an offset. | `MtObject` | 4 |
| `rFullbodyIKHuman2::JointAssign::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rFullbodyIKHuman2::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rFullbodyIKHuman2`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mPri` | `u32` |  | The constraint's priority among the model's constraints. *(inferred: the name, as `rCnsTinyChain`'s `mPri`)* |
| 0x74 | `mIteration` | `u32` |  | The number of solver passes. *(inferred: the name)* |
| 0x78 | `mUpperBodyRotRate` | `f32` |  | How much the upper body turns to reach the goals. *(inferred: the name)* |
| 0x7c | `mUpperBodyTransRate` | `f32` |  | How much the upper body moves. *(inferred: the name)* |
| 0x80 | `mUpperBodySyncRate` | `f32` |  | How closely the upper body follows the animation. *(inferred: the name)* |
| 0x84 | `mLowerBodyRotRate` | `f32` |  | How much the lower body turns. *(inferred: the name)* |
| 0x88 | `mLowerBodyTransRate` | `f32` |  | How much the lower body moves. *(inferred: the name)* |
| 0x8c | `mLowerBodySyncRate` | `f32` |  | How closely the lower body follows the animation. *(inferred: the name)* |
| 0x90 | `mHeadLookAtRate` | `f32` |  | How much the head turns to a look-at target. *(inferred: the name)* |
| 0x94 | `mUpperBodyLookAtRate` | `f32` |  | How much the upper body turns to it. *(inferred: the name)* |
| 0x98 | `mLowerBodyLookAtRate` | `f32` |  | How much the lower body turns to it. *(inferred: the name)* |
| 0x9c | `mWaistHeightLimit` | `f32` |  | The lowest the waist may sink. *(inferred: the name)* |
| 0xa0 | `mJointAssign` | `rFullbodyIKHuman2::JointAssign[27]` | 1296 | The 27 body points, each tied to a joint of the model. |
| 0x5b0 | `mRCollarRotBlend` | `f32` |  | How much the right collarbone turns with the arm. *(inferred: the name)* |
| 0x5b4 | `mLCollarRotBlend` | `f32` |  | The same for the left. *(inferred: the name)* |
| 0x5b8 | `mRCollarUpBlend` | `f32` |  | The right collarbone's share when the arm is raised. *(inferred: the name)* |
| 0x5bc | `mRCollarDownBlend` | `f32` |  | Its share when the arm is lowered. *(inferred: the name)* |
| 0x5c0 | `mRCollarFrontBlend` | `f32` |  | Its share when the arm reaches forward. *(inferred: the name)* |
| 0x5c4 | `mRCollarBackBlend` | `f32` |  | Its share when the arm reaches back. *(inferred: the name)* |
| 0x5c8 | `mLCollarUpBlend` | `f32` |  | The left collarbone's share when the arm is raised. *(inferred: the name)* |
| 0x5cc | `mLCollarDownBlend` | `f32` |  | Its share when the arm is lowered. *(inferred: the name)* |
| 0x5d0 | `mLCollarFrontBlend` | `f32` |  | Its share when the arm reaches forward. *(inferred: the name)* |
| 0x5d4 | `mLCollarBackBlend` | `f32` |  | Its share when the arm reaches back. *(inferred: the name)* |
| 0x5d8 | `mSpineUpperRotRate` | `f32` |  | The upper spine's share of the body's turn. *(inferred: the name)* |
| 0x5dc | `mSpine0RotRate` | `f32` |  | The first spine joint's share. *(inferred: the name)* |
| 0x5e0 | `mSpine1RotRate` | `f32` |  | The second's. *(inferred: the name)* |
| 0x5e4 | `mSpine2RotRate` | `f32` |  | The third's. *(inferred: the name)* |
| 0x5e8 | `mSpine3RotRate` | `f32` |  | The fourth's. *(inferred: the name)* |
| 0x5ec | `mSpine4RotRate` | `f32` |  | The fifth's. *(inferred: the name)* |

### Nested types

#### `rFullbodyIKHuman2::JointAssign`

A class of 48 bytes (0x30); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mFBIKJntNo` | `u32` |  | The solver's body point. *(inferred: the name)* |
| 0xc | `mTargetJntNo` | `u32` |  | The model's joint it is tied to. *(inferred: the name)* |
| 0x10 | `mEffOffset` | `MtVector3` | 16 | An offset from that joint to the point. *(inferred: the name)* |
| 0x20 | `mRotate` | `bool` |  | Whether the joint takes the solver's rotation. *(inferred: the name)* |

#### `rFullbodyIKHuman2::JointAssign::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rFullbodyIKHuman2::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpIKCtrl::init` (`recompilation/src/DD_ONLINE/prog/cpIKCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rIKCtrl`, which the export leaves out
- `uFullbodyIKHuman2::init` (`recompilation/src/XFramework/uFullbodyIKHuman2.cpp`)
- `uFullbodyIKHuman2::setResource` (`recompilation/src/XFramework/uFullbodyIKHuman2.cpp`)
- `uFullbodyIKHumanDDO::init` (`recompilation/src/DD_ONLINE/prog/uFullbodyIKHumanDDO.cpp`)
- `uFullbodyIKHumanDDO::setResource` (`recompilation/src/DD_ONLINE/prog/uFullbodyIKHumanDDO.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 2 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rIKCtrl](rIKCtrl.md) | member `mFullbodyIKResPath` at 0xa0 |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `Human.arc` and `em_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/ik/human.fbik_human2` | 2,824 | `Human/obj/pl/pl000000/ik` |
| `nativePC/rom/em_common/obj/em/emParams/em2leg.fbik_human2` | 2,824 | `em_common/obj/em/emParams` |
| `Human.arc:obj\pl\pl000000\ik\human` | 680 packed, 2,824 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/ik/human.fbik_human2.json`](/client/02030004-v2/Human/obj/pl/pl000000/ik/human.fbik_human2.json).
