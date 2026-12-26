---
status: reconstructed
---

# rEffectProvider

The effects an enemy, object, [stage](../../glossary.md#stage) or player model can show, and when: indexed groups of effect elements (each up to 8 effect lists and a 2D effect, with placement, colour and scale), the motions that trigger them and the events that set them *(from the load's `EffectIndex`, `EffectElement`, `EffectParam`, `EffectMotSyncParam` and `EffectEventParam` records)*.

## At a glance

| | |
| --- | --- |
| Extension | `.epv` |
| Version | `EP_VERSION = 20` (`u32` at 0x4, after the magic `epv\0`); 20 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x12191ba1` |
| [Base chain](../../glossary.md#base-chain) | `rEffectProvider : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEffectProvider.h`](/recompilation/src/DD_ONLINE/prog/rEffectProvider.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,882 loose files; 1,882 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1,882 of 1,882 files |
| Save | own 1,882 of 1,882 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEffectProvider::load` (0x663650, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader` into `mInfo.mEffectInfo`:

1. `u32` magic 0x767065 (`epv\0`) and `u32` version `EP_VERSION`.
2. A `u32` index count; per `EffectIndex`, a `u32` element count; per `EffectElement`:
    - a `u32` release version;
    - `EFC_LIST_MAX` paths of 64 bytes, each created as an [rEffectList](rEffectList.md) when the release version is at most 0x2020 and the path is not empty;
    - `EFC_2D_MAX` paths of 64 bytes, created as [rEffect2D](rEffect2D.md) the same way;
    - the resource and effect types, then the `EffectParam`: set and end types, group and material flags, position, camera offset, direction and its amplitude (three floats each), axis type, order, parent and joint numbers, position and rotation types, default colour with rate and mode, alpha scale, light priority, scale and its amplitude, and the further fields up to the zone, weather, quake, cost and fade-out values.
3. A `u32` count of `EffectMotSyncParam` records: motion number, blend index, start and end frames, interval, leave and set-once flags, and the effect's index and element numbers.
4. A `u32` count of `EffectEventParam` records: event work number and the effect's index and element numbers.

`rEffectProvider::save` (0x6647e0, a recorded body) writes the same fields in the same order, with two differences in what it writes. Each effect list and 2D effect goes out as its path through `writeData(const char*)`, a string to its terminating zero (an empty string when absent), where the load reads a fixed 64-byte field per path; and the release version it writes is the element's `mEffectReleaseVer`, which the load never fills. A file the save writes is therefore not the 64-byte layout the load reads.

## Data model

An effect provider is the list of what an enemy, an object, a stage or the player's model can show and when. Its effects come in numbered groups (`EffectIndex`), and each group holds elements: an element is up to eight [rEffectList](rEffectList.md) effects and one [rEffect2D](rEffect2D.md) with one `EffectParam` that places and draws them, on which joint and at what offset, how they turn with the owner, their colour, opacity and scale, and the weathers and zones they appear in. Two trigger lists say when an element shows: motion triggers (a motion number and a frame range) and event triggers (an event work number). Other tables name an element by its group and number, as an enemy's effect table does ([rEmEffectTable](rEmEffectTable.md)). [Visual effects](../../../explanation/resources/effects.md) explains how the effect files build on one another. 1,882 files.

<!-- data-model:generated begin -->
The classes `rEffectProvider` holds its data in: 18 types with 69 fields; of the types, its own code names 17 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEffectProvider.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEffectProvider::EffectElement` | One effect a provider can show: up to eight effect lists and one 2D effect, with their placement, colour, scale and conditions. | `MtObject` | 6 |
| `rEffectProvider::EffectElement::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::EffectEventParam` | One event trigger: an event work number and the effect it sets. | `MtObject` | 3 |
| `rEffectProvider::EffectEventParam::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::EffectIndex` | One numbered group of effect elements. | `MtObject` | 2 |
| `rEffectProvider::EffectIndex::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::EffectMotSyncParam` | One motion trigger: a motion number, a frame range and the effect it shows then. | `MtObject` | 10 |
| `rEffectProvider::EffectMotSyncParam::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::EffectParam` | How an element is placed and drawn: where, on which joint, how it turns, its colour and scale, and when it ends. | `MtObject` | 40 |
| `rEffectProvider::EffectParam::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::INFO_BASE` | The base of the provider's information records; no data. | `MtObject` | 0 |
| `rEffectProvider::INFO_BASE::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::INFO_EFFECT` | The provider's three lists: effect groups, motion triggers and event triggers. | `rEffectProvider::INFO_BASE` | 6 |
| `rEffectProvider::INFO_EFFECT::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::INFO_PROV` | The provider's information, which holds the `INFO_EFFECT`. | `MtObject` | 1 |
| `rEffectProvider::INFO_PROV::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEffectProvider::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEffectProvider`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mInfo` | `rEffectProvider::INFO_PROV` | 64 | The provider's information; `load` reads the file into `mInfo.mEffectInfo`. |

### Nested types

#### `rEffectProvider::EffectElement`

A class of 304 bytes (0x130); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpEffectList` | `rEffectList* [8]` |  | Up to eight [rEffectList](rEffectList.md) effects, each created from a 64-byte path when the release version allows. |
| 0x48 | `mpEffect2D` | `rEffect2D* [1]` |  | One [rEffect2D](rEffect2D.md) created the same way. |
| 0x50 | `mEffectReleaseVer` | `u32` |  | *Not in the file:* the load reads the element's release version into a temporary and never stores it here; the lists are created only when that version is at most 0x2020. The save writes this member in the version's place. |
| 0x54 | `mResourceType` | `u32` |  | The kind of resource the element shows. *(inferred: the name)* |
| 0x58 | `mEffectType` | `u32` |  | The kind of effect. *(inferred: the name)* |
| 0x60 | `mEffectParam` | `rEffectProvider::EffectParam` | 208 | The element's placement and drawing, an `EffectParam`. |

#### `rEffectProvider::EffectElement::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::EffectEventParam`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEventWorkNo` | `u32` |  | The event work number that sets the effect. *(inferred: the name)* |
| 0xc | `mEfcIndexNo` | `u32` |  | The effect group, an index into the `EffectIndex` list. |
| 0x10 | `mEfcElementNo` | `u32` |  | The element in that group. |

#### `rEffectProvider::EffectEventParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::EffectIndex`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpEffectElement` | `rEffectProvider::EffectElement*` |  | The group's elements. |
| 0x10 | `mEffectElementNum` | `u32` |  | Their number. |

#### `rEffectProvider::EffectIndex::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::EffectMotSyncParam`

A class of 40 bytes (0x28); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMotionNo` | `u32` |  | The motion that shows the effect. *(inferred: the name)* |
| 0xc | `mBlendIndex` | `u32` |  | The motion blend layer. *(inferred: the name)* |
| 0x10 | `mStartFrame` | `f32` |  | The frame the effect starts at. *(inferred: the name)* |
| 0x14 | `mEndFrame` | `f32` |  | The frame it ends at. *(inferred: the name)* |
| 0x18 | `mInterval` | `f32` |  | The frames between repeats. *(inferred: the name)* |
| 0x1c, bit 0 | `mLeaveFlag` | `u32 : 1` | 1 bits | Whether the effect stays when the motion ends, a bit. *(inferred: the name)* |
| 0x1c, bit 1 | `mSetOnceFlag` | `u32 : 1` | 1 bits | Whether it is set only once, a bit. *(inferred: the name)* |
| 0x1c, bit 2 | `__Reserve__` | `u32 : 30` | 30 bits | *Not in the file:* the word's other bits, unused; the load sets only the two flags before them. |
| 0x20 | `mEfcIndexNo` | `u32` |  | The effect group, an index into the `EffectIndex` list. |
| 0x24 | `mEfcElementNo` | `u32` |  | The element in that group. |

#### `rEffectProvider::EffectMotSyncParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::EffectParam`

A class of 208 bytes (0xd0); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSetType` | `u32` |  | How the effect is set, such as once or attached. *(inferred: the name)* |
| 0xc | `mEndType` | `u32` |  | How it ends. *(inferred: the name)* |
| 0x10 | `mGroupFlag` | `u32` |  | The effect lists' unit groups that are shown. *(inferred: the name, as `EFL_GENERATOR::GroupFlag`)* |
| 0x20 | `mPosition` | `MtVector3` | 16 | Its position, from the owner or the joint. *(inferred: the name)* |
| 0x30 | `mCamOfs` | `MtVector3` | 16 | An offset towards the camera. *(inferred: the name)* |
| 0x40 | `mDirection` | `MtVector3` | 16 | Its direction. *(inferred: the name)* |
| 0x50 | `mDirectionAmp` | `MtVector3` | 16 | A random spread of that direction. *(inferred: the name)* |
| 0x60 | `mMaterialFlag` | `u32` |  | The materials it is shown on. *(inferred: the name)* |
| 0x64 | `mAxisType` | `u32` |  | The axis it follows. *(inferred: the name)* |
| 0x68 | `mOrder` | `u32` |  | Its draw order. *(inferred: the name)* |
| 0x6c | `mScale` | `f32` |  | Its scale. *(inferred: the name)* |
| 0x70 | `mScaleAmp` | `f32` |  | A random spread of the scale. *(inferred: the name)* |
| 0x74 | `mDeltaTimeCoef` | `f32` |  | A factor of its playing speed. *(inferred: the name)* |
| 0x78 | `mParentNo` | `u32` |  | The element it follows. *(inferred: the name)* |
| 0x7c | `mPosType` | `u32` |  | How its position follows the owner. *(inferred: the name)* |
| 0x80 | `mRotType` | `u32` |  | How its rotation follows the owner. *(inferred: the name)* |
| 0x84 | `mJointNo` | `s32` |  | The owner's joint it is set on, or -1. *(inferred: the name)* |
| 0x88 | `mDefaultColor` | `MtColor` | 4 | Its default colour. *(inferred: the name)* |
| 0x8c | `mDefaultColorRate` | `f32` |  | The share of that colour. *(inferred: the name)* |
| 0x90 | `mDefaultColorMode` | `u32` |  | How the colour is applied. *(inferred: the name)* |
| 0x94 | `mAlphaScale` | `f32` |  | A scale of its opacity. *(inferred: the name)* |
| 0x98 | `mLightPriority` | `u32` |  | Its light's priority. *(inferred: the name)* |
| 0x9c, bit 0 | `mIncidenceAngleEnable` | `u32 : 1` | 1 bits | A bit-field of the word at 0x9c: whether the angle of incidence matters. *(inferred: the name)* |
| 0x9c, bit 1 | `mLandSetEnable` | `u32 : 1` | 1 bits | Whether it is set on the ground. *(inferred: the name)* |
| 0x9c, bit 2 | `mLandDirEnable` | `u32 : 1` | 1 bits | Whether it turns to the ground. *(inferred: the name)* |
| 0x9c, bit 3 | `mOMMaterialEnable` | `u32 : 1` | 1 bits | Whether an object's material matters. *(inferred: the name)* |
| 0x9c, bit 4 | `mZoneCorrectType` | `u32 : 4` | 4 bits | How the zone corrects it. *(inferred: the name)* |
| 0x9c, bit 8 | `mLoopFrame` | `u32 : 16` | 16 bits | Whether, or where, it loops. *(inferred: the name)* |
| 0x9c, bit 24 | `mE2DType` | `u32 : 3` | 3 bits | How the 2D effect is shown. *(inferred: the name)* |
| 0x9c, bit 27 | `__Reserve__` | `u32 : 4` | 4 bits | The word's other bits, unused. |
| 0xa0 | `mLandLength` | `f32` |  | How far the ground is looked for. *(inferred: the name)* |
| 0xa4 | `mCustomFlag` | `u32` |  | Custom option bits. *(inferred: the name)* |
| 0xa8 | `mParentRelationFlag` | `u32` |  | What it takes from its parent. *(inferred: the name)* |
| 0xac, bit 0 | `mAdhesionDivideMax` | `u32 : 8` | 8 bits | A bit-field of the word at 0xac: the most pieces it sticks to. *(inferred: the name)* |
| 0xac, bit 8 | `__Reserve02__` | `u32 : 24` | 24 bits | The word's other bits, unused. |
| 0xb0 | `mWeatherOnBit` | `cWeatherFlag` | 4 | The weathers it is shown in, a `cWeatherFlag`. *(inferred: the name)* |
| 0xb4 | `mZoneOnBit` | `u32` |  | The zones it is shown in. *(inferred: the name)* |
| 0xb8 | `mQuakeType` | `u32` |  | The camera shake it plays. *(inferred: the name)* |
| 0xbc | `mCreateCost` | `u32` |  | Its cost against the effect budget. *(inferred: the name)* |
| 0xc0 | `mFinishFadeOutFrame` | `f32` |  | The frames of its fade-out when it ends. *(inferred: the name)* |

#### `rEffectProvider::EffectParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::INFO_BASE`

A class of 8 bytes (0x8); bases `MtObject`.

No data members.

#### `rEffectProvider::INFO_BASE::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::INFO_EFFECT`

A class of 56 bytes (0x38); bases `rEffectProvider::INFO_BASE`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpEffectIndex` | `rEffectProvider::EffectIndex*` |  | The effect groups, by number. |
| 0x10 | `mEffectIndexNum` | `u32` |  | Their number. |
| 0x18 | `mpMotSyncList` | `rEffectProvider::EffectMotSyncParam*` |  | The motion triggers. |
| 0x20 | `mMotSyncListNum` | `u32` |  | Their number. |
| 0x28 | `mpEventList` | `rEffectProvider::EffectEventParam*` |  | The event triggers. |
| 0x30 | `mEventListNum` | `u32` |  | Their number. |

#### `rEffectProvider::INFO_EFFECT::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::INFO_PROV`

A class of 64 bytes (0x40); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEffectInfo` | `rEffectProvider::INFO_EFFECT` | 56 | The provider's three lists. |

#### `rEffectProvider::INFO_PROV::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectProvider::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nDDOUtility::cBitSet<32>` | 1 | 4 | [`nDDOUtility::cBitSet<32>`](../../data-classes/shared/nDDOUtility.cBitSet-32.md) |

### Enums

#### `rEffectProvider::DEFAULT_COLOR_MODE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DC_MODE_OVERRIDE` | 0 |  |
| `DC_MODE_ADD` | 1 |  |
| `DC_MODE_MAX` | 2 |  |

#### `rEffectProvider::E2D_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `E2D_TYPE_NONE` | 0 |  |
| `E2D_TYPE_HITOMI_BODY` | 1 |  |
| `E2D_TYPE_HITOMI_EYE` | 2 |  |
| `E2D_TYPE_PL_BLIND` | 3 |  |
| `E2D_TYPE_ULDRAGON` | 4 |  |
| `E2D_TYPE_NUM` | 5 |  |

#### `rEffectProvider::EFC_2D_NO`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_2D_00` | 0 |  |
| `EFC_2D_MAX` | 1 |  |

#### `rEffectProvider::EFC_CAM_CUSTOM_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_CAM_CUSTOM_REPEAT` | 1 |  |
| `EFC_CAM_CUSTOM_Y_ANGLE` | 2 |  |
| `EFC_CAM_CUSTOM_ZONE_GENERATOR_POS` | 16 |  |
| `EFC_CAM_CUSTOM_COLOR_UPDATE` | 32 |  |
| `EFC_CAM_CUSTOM_ZONE_UNIT_COLOR` | 64 |  |
| `EFC_CAM_CUSTOM_LANTERN_CANCEL` | 512 |  |
| `EFC_CAM_CUSTOM_EVENT_OFF` | 1024 |  |
| `EFC_CAM_CUSTOM_COLOR_UPDATE_DISTANCE_CANCEL` | 2048 |  |
| `EFC_CAM_CUSTOM_SIMPLE_EVENT_OFF` | 4096 |  |
| `EFC_CAM_CUSTOM_NO_PAUSE` | 65536 |  |
| `EFC_CAM_CUSTOM_CAMERA_EVENT_OFF` | 131072 |  |
| `EFC_CAM_CUSTOM_PS3_OFF` | 4194304 |  |
| `EFC_CAM_CUSTOM_PS4_OFF` | 8388608 |  |

#### `rEffectProvider::EFC_CUSTOM_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_CUSTOM_FOLLOW_SUN` | 2 |  |
| `EFC_CUSTOM_ZONE_GENERATOR_POS` | 16 |  |
| `EFC_CUSTOM_COLOR_UPDATE` | 32 |  |
| `EFC_CUSTOM_ZONE_UNIT_COLOR` | 64 |  |
| `EFC_CUSTOM_ME_ONLY` | 256 |  |
| `EFC_CUSTOM_LANTERN_CANCEL` | 512 |  |
| `EFC_CUSTOM_EVENT_OFF` | 1024 |  |
| `EFC_CUSTOM_COLOR_UPDATE_DISTANCE_CANCEL` | 2048 |  |
| `EFC_CUSTOM_SIMPLE_EVENT_OFF` | 4096 |  |
| `EFC_CUSTOM_NO_PAUSE` | 65536 |  |
| `EFC_CUSTOM_CAMERA_EVENT_OFF` | 131072 |  |
| `EFC_CUSTOM_DAY_OFF` | 262144 |  |
| `EFC_CUSTOM_NIGHT_OFF` | 524288 |  |
| `EFC_CUSTOM_FOLLOW_MOON` | 1048576 |  |
| `EFC_CUSTOM_PS3_OFF` | 4194304 |  |
| `EFC_CUSTOM_PS4_OFF` | 8388608 |  |
| `EFC_CUSTOM_OTHERS_TRANS_OFF` | 16777216 |  |
| `EFC_CUSTOM_` | -2147483648 |  |

#### `rEffectProvider::EFC_E2D_CUSTOM_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_E2D_CUSTOM_WORLD_POS_MODE` | 1 |  |
| `EFC_E2D_CUSTOM_COLOR_UPDATE` | 32 |  |
| `EFC_E2D_CUSTOM_EVENT_OFF` | 1024 |  |
| `EFC_E2D_CUSTOM_SIMPLE_EVENT_OFF` | 4096 |  |
| `EFC_E2D_CUSTOM_NO_PAUSE` | 65536 |  |
| `EFC_E2D_CUSTOM_CAMERA_EVENT_OFF` | 131072 |  |
| `EFC_E2D_CUSTOM_PS3_OFF` | 4194304 |  |
| `EFC_E2D_CUSTOM_PS4_OFF` | 8388608 |  |

#### `rEffectProvider::EFC_END_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_END_TYPE_LEAVE` | 0 |  |
| `EFC_END_TYPE_FINISH` | 1 |  |
| `EFC_END_TYPE_KILL` | 2 |  |
| `EFC_END_TYPE_MAX` | 3 |  |

#### `rEffectProvider::EFC_GROUP_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_GROUP_FLAG_0` | 1 |  |
| `EFC_GROUP_FLAG_1` | 2 |  |
| `EFC_GROUP_FLAG_2` | 4 |  |
| `EFC_GROUP_FLAG_3` | 8 |  |
| `EFC_GROUP_FLAG_4` | 16 |  |
| `EFC_GROUP_FLAG_5` | 32 |  |
| `EFC_GROUP_FLAG_6` | 64 |  |
| `EFC_GROUP_FLAG_7` | 128 |  |
| `EFC_GROUP_FLAG_8` | 256 |  |
| `EFC_GROUP_FLAG_9` | 512 |  |
| `EFC_GROUP_FLAG_10` | 1024 |  |
| `EFC_GROUP_FLAG_11` | 2048 |  |
| `EFC_GROUP_FLAG_12` | 4096 |  |
| `EFC_GROUP_FLAG_13` | 8192 |  |
| `EFC_GROUP_FLAG_14` | 16384 |  |
| `EFC_GROUP_FLAG_15` | 32768 |  |
| `EFC_GROUP_FLAG_16` | 65536 |  |
| `EFC_GROUP_FLAG_17` | 131072 |  |
| `EFC_GROUP_FLAG_18` | 262144 |  |
| `EFC_GROUP_FLAG_19` | 524288 |  |
| `EFC_GROUP_FLAG_20` | 1048576 |  |
| `EFC_GROUP_FLAG_21` | 2097152 |  |
| `EFC_GROUP_FLAG_22` | 4194304 |  |
| `EFC_GROUP_FLAG_23` | 8388608 |  |
| `EFC_GROUP_FLAG_24` | 16777216 |  |
| `EFC_GROUP_FLAG_25` | 33554432 |  |
| `EFC_GROUP_FLAG_26` | 67108864 |  |
| `EFC_GROUP_FLAG_27` | 134217728 |  |
| `EFC_GROUP_FLAG_PS3_ON` | 268435456 |  |
| `EFC_GROUP_FLAG_PS4_ON` | 536870912 |  |
| `EFC_GROUP_FLAG_SYS_ISMYPLAYER` | 1073741824 |  |
| `EFC_GROUP_FLAG_SYS_YOBI` | -2147483648 |  |

#### `rEffectProvider::EFC_GROUP_ID`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_GROUP_ID_PS3_ON` | 28 |  |
| `EFC_GROUP_ID_PS4_ON` | 29 |  |
| `EFC_GROUP_ID_SYS_ISMYPLAYER` | 30 |  |
| `EFC_GROUP_ID_SYS_YOBI` | 31 |  |

#### `rEffectProvider::EFC_LIST_NO`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_LIST_00` | 0 |  |
| `EFC_LIST_01` | 1 |  |
| `EFC_LIST_02` | 2 |  |
| `EFC_LIST_03` | 3 |  |
| `EFC_LIST_04` | 4 |  |
| `EFC_LIST_05` | 5 |  |
| `EFC_LIST_06` | 6 |  |
| `EFC_LIST_07` | 7 |  |
| `EFC_LIST_MAX` | 8 |  |

#### `rEffectProvider::EFC_MATERIAL_GROUP`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_MATERIAL_GROUP_DEFAULT` | 1 |  |
| `EFC_MATERIAL_GROUP_WATER` | 2 |  |
| `EFC_MATERIAL_GROUP_AIR` | 524288 |  |
| `EFC_MATERIAL_GROUP_EN_NONE` | 1048576 |  |
| `EFC_MATERIAL_GROUP_EN_FIRE` | 2097152 |  |
| `EFC_MATERIAL_GROUP_EN_ICE` | 4194304 |  |
| `EFC_MATERIAL_GROUP_EN_THUNDER` | 8388608 |  |
| `EFC_MATERIAL_GROUP_EN_HOLY` | 16777216 |  |
| `EFC_MATERIAL_GROUP_EN_DARK` | 33554432 |  |

#### `rEffectProvider::EFC_PARENT_RELATION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_PRF_POS` | 1 |  |
| `EFC_PRF_SCALE` | 2 |  |
| `EFC_PRF_ROT` | 4 |  |
| `EFC_PRF_OFFSET` | 8 |  |
| `EFC_PRF_SPEED` | 16 |  |
| `EFC_PRF_ALPHA` | 32 |  |
| `EFC_PRF_DRAW_DEFAULT` | 64 |  |
| `EFC_PRF_END` | -2147483648 |  |

#### `rEffectProvider::EFC_QUAKE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_QUAKE_NONE` | 0 |  |
| `EFC_QUAKE_LARGE` | 1 |  |
| `EFC_QUAKE_MIDDLE` | 2 |  |
| `EFC_QUAKE_SMALL` | 3 |  |
| `EFC_QUAKE_MAX` | 4 |  |

#### `rEffectProvider::EFC_RESOURCE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_RESOURCE_TYPE_EFL` | 0 |  |
| `EFC_RESOURCE_TYPE_E2D` | 1 |  |
| `EFC_RESOURCE_TYPE_MAX` | 2 |  |

#### `rEffectProvider::EFC_SET_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_SET_TYPE_CONST` | 0 |  |
| `EFC_SET_TYPE_STAY` | 1 |  |
| `EFC_SET_TYPE_WORLD` | 2 |  |
| `EFC_SET_TYPE_CAMERA` | 3 |  |
| `EFC_SET_TYPE_MAX` | 4 |  |

#### `rEffectProvider::EFC_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `EFC_TYPE_DEFAULT` | 0 |  |
| `EFC_TYPE_MOTION` | 1 |  |
| `EFC_TYPE_DAMAGE_NIKU_SLASH` | 2 |  |
| `EFC_TYPE_DAMAGE_NIKU_BLOW` | 3 |  |
| `EFC_TYPE_DAMAGE_NIKU_SHOT` | 4 |  |
| `EFC_TYPE_DAMAGE_HAHEN_SLASH` | 5 |  |
| `EFC_TYPE_DAMAGE_HAHEN_BLOW` | 6 |  |
| `EFC_TYPE_DAMAGE_HAHEN_SHOT` | 7 |  |
| `EFC_TYPE_WEAK_DAMAGE_1st_SLASH` | 8 |  |
| `EFC_TYPE_WEAK_DAMAGE_1st_BLOW` | 9 |  |
| `EFC_TYPE_WEAK_DAMAGE_1st_SHOT` | 10 |  |
| `EFC_TYPE_WEAK_DAMAGE_2nd_SLASH` | 11 |  |
| `EFC_TYPE_WEAK_DAMAGE_2nd_BLOW` | 12 |  |
| `EFC_TYPE_WEAK_DAMAGE_2nd_SHOT` | 13 |  |
| `EFC_TYPE_DEAD` | 14 |  |
| `EFC_TYPE_FOOT_SMOKE_FR` | 15 |  |
| `EFC_TYPE_ALWAYS` | 16 |  |
| `EFC_TYPE_BREAK` | 17 |  |
| `EFC_TYPE_WEAPON_WATER_SPLASH` | 18 |  |
| `EFC_TYPE_WATER_SPLASH` | 19 |  |
| `EFC_TYPE_SCR` | 20 |  |
| `EFC_TYPE_TOUCHDOWN` | 21 |  |
| `EFC_TYPE_RIPPLE_WALK` | 22 |  |
| `EFC_TYPE_RIPPLE_RUN` | 23 |  |
| `EFC_TYPE_FOOT_SMOKE_FL` | 24 |  |
| `EFC_TYPE_FOOT_SMOKE_BR` | 25 |  |
| `EFC_TYPE_FOOT_SMOKE_BL` | 26 |  |
| `EFC_TYPE_EVENT` | 27 |  |
| `EFC_TYPE_DAMAGE_WATER_SLASH` | 28 |  |
| `EFC_TYPE_DAMAGE_WATER_BLOW` | 29 |  |
| `EFC_TYPE_DAMAGE_WATER_SHOT` | 30 |  |
| `EFC_TYPE_DAMAGE_ALCHEMY_SLASH` | 31 |  |
| `EFC_TYPE_DAMAGE_ALCHEMY_BLOW` | 32 |  |
| `EFC_TYPE_DAMAGE_ALCHEMY_SHOT` | 33 |  |
| `EFC_TYPE_DAMAGE_ELEMENT` | 34 |  |
| `EFC_TYPE_ST_AILMENT_ELEM_START` | 35 |  |
| `EFC_TYPE_DAMAGE_DOWN` | 36 |  |
| `EFC_TYPE_WEAK_DAMAGE_3rd_SLASH` | 37 |  |
| `EFC_TYPE_WEAK_DAMAGE_3rd_BLOW` | 38 |  |
| `EFC_TYPE_WEAK_DAMAGE_3rd_SHOT` | 39 |  |
| `EFC_TYPE_ST_AILMENT_ELEM_END` | 40 |  |
| `EFC_TYPE_ST_AILMENT_FAINT_START` | 41 |  |
| `EFC_TYPE_ST_AILMENT_FAINT_END` | 42 |  |
| `EFC_TYPE_ST_AILMENT_SLEEP_START` | 43 |  |
| `EFC_TYPE_ST_AILMENT_SLEEP_END` | 44 |  |
| `EFC_TYPE_ST_AILMENT_STONE_START` | 45 |  |
| `EFC_TYPE_ST_AILMENT_STONE_END` | 46 |  |
| `EFC_TYPE_ST_AILMENT_GOLD_START` | 47 |  |
| `EFC_TYPE_ST_AILMENT_GOLD_END` | 48 |  |
| `EFC_TYPE_DAMAGE_VAPOUR_SLASH` | 49 |  |
| `EFC_TYPE_DAMAGE_VAPOUR_BLOW` | 50 |  |
| `EFC_TYPE_DAMAGE_VAPOUR_SHOT` | 51 |  |
| `EFC_TYPE_SEQUENCE7_GENELAL1` | 52 |  |
| `EFC_TYPE_SEQUENCE8_GENELAL2` | 53 |  |
| `EFC_TYPE_DAMAGE_FREEZE` | 54 |  |
| `EFC_TYPE_DAMAGE_EROSION_SLASH` | 55 |  |
| `EFC_TYPE_DAMAGE_EROSION_BLOW` | 56 |  |
| `EFC_TYPE_DAMAGE_EROSION_SHOT` | 57 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_1lv_START` | 58 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_1lv_END` | 59 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_2lv_START` | 60 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_2lv_END` | 61 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_3lv_START` | 62 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_3lv_END` | 63 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_4lv_START` | 64 |  |
| `EFC_TYPE_ST_AILMENT_EROSION_4lv_END` | 65 |  |
| `EFC_TYPE_BREAK_EROSION_1` | 66 |  |
| `EFC_TYPE_BREAK_EROSION_2` | 67 |  |
| `EFC_TYPE_BREAK_EROSION_3` | 68 |  |
| `EFC_TYPE_BREAK_EROSION_4` | 69 |  |
| `EFC_TYPE_REGENERATE_EROSION_1` | 70 |  |
| `EFC_TYPE_REGENERATE_EROSION_2` | 71 |  |
| `EFC_TYPE_REGENERATE_EROSION_3` | 72 |  |
| `EFC_TYPE_REGENERATE_EROSION_4` | 73 |  |
| `EFC_TYPE_SCALES_EROSION` | 74 |  |
| `EFC_TYPE_PARTS_BREAK1` | 75 |  |
| `EFC_TYPE_PARTS_BREAK2` | 76 |  |
| `EFC_TYPE_PARTS_BREAK3` | 77 |  |
| `EFC_TYPE_PARTS_BREAK4` | 78 |  |
| `EFC_TYPE_PARTS_BREAK5` | 79 |  |
| `EFC_TYPE_PARTS_BREAK6` | 80 |  |
| `EFC_TYPE_PARTS_BREAK7` | 81 |  |
| `EFC_TYPE_PARTS_BREAK8` | 82 |  |
| `EFC_TYPE_PARTS_BREAK9` | 83 |  |
| `EFC_TYPE_PARTS_REVIVAL1` | 84 |  |
| `EFC_TYPE_PARTS_REVIVAL2` | 85 |  |
| `EFC_TYPE_PARTS_REVIVAL3` | 86 |  |
| `EFC_TYPE_PARTS_REVIVAL4` | 87 |  |
| `EFC_TYPE_PARTS_REVIVAL5` | 88 |  |
| `EFC_TYPE_PARTS_REVIVAL6` | 89 |  |
| `EFC_TYPE_PARTS_REVIVAL7` | 90 |  |
| `EFC_TYPE_PARTS_REVIVAL8` | 91 |  |
| `EFC_TYPE_PARTS_REVIVAL9` | 92 |  |
| `EFC_TYPE_SUPER_EROSION_CAM` | 93 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS1_DEFAULT` | 94 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS2_DEFAULT` | 95 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS3_DEFAULT` | 96 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS4_DEFAULT` | 97 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS1_LEVEL` | 98 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS2_LEVEL` | 99 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS3_LEVEL` | 100 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS4_LEVEL` | 101 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS1_COREPOINT` | 102 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS2_COREPOINT` | 103 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS3_COREPOINT` | 104 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS4_COREPOINT` | 105 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS1_HORN` | 106 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS2_HORN` | 107 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS3_HORN` | 108 |  |
| `EFC_TYPE_SUPER_EROSION_PARTS4_HORN` | 109 |  |
| `EFC_TYPE_MAX` | 110 |  |

#### `rEffectProvider::PARENT_NO`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PARENT00` | 0 |  |
| `PARENT_MAX` | 1 |  |

#### `rEffectProvider::POS_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `POS_TYPE_JOINT` | 0 |  |
| `POS_TYPE_NULL` | 1 |  |
| `POS_TYPE_MAX` | 2 |  |

#### `rEffectProvider::ROT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ROT_TYPE_JOINT` | 0 |  |
| `ROT_TYPE_NULL` | 1 |  |
| `ROT_TYPE_MAX` | 2 |  |

### Other resources it names

- [`rEffect2D`](rEffect2D.md)
- [`rEffectList`](rEffectList.md)

### Readers

- `aStage::loadResStageEffect` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cCorePointInfo::init` (`recompilation/src/DD_ONLINE/prog/cpCorePointCtrl.cpp`)
- `cEfcMotSync::setupFromProv` (`recompilation/src/DD_ONLINE/prog/cEfcMotSync.cpp`)
- `cFSMOrder::stateUpdateSetEffect` (`recompilation/src/DD_ONLINE/prog/cFSMOrder.cpp`)
- `cHmMagicChantCustomNextChant::move` (`recompilation/src/DD_ONLINE/prog/cHmMagicChantAction.cpp`)
- `cHumanActStoneRecovery::init` (`recompilation/src/DD_ONLINE/prog/cHumanAction.cpp`)
- `cJob02Custom04WireThrow::move` (`recompilation/src/DD_ONLINE/prog/cJob02Action.cpp`)
- `cJob06BlizzardArrowBegin::init` (`recompilation/src/DD_ONLINE/prog/cJob06Action.cpp`)
- `cJob06MeteorFallBegin::init` (`recompilation/src/DD_ONLINE/prog/cJob06Action.cpp`)
- `cOcdBlindHuman::init` (`recompilation/src/DD_ONLINE/prog/cOcdBadStatusHuman.cpp`)
- `cOcdPoisonHuman::init` (`recompilation/src/DD_ONLINE/prog/cOcdBadStatusHuman.cpp`)
- `cOmComponent::initEffectProvider` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cOmComponent::setEffect` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cPlActWpnBow::setEffect` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlayerLoadManager::setWeaponEPV` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cStageEpvCtrl::setEffectProvider` (`recompilation/src/DD_ONLINE/prog/cStageEpvCtrl.cpp`)
- `cStateMagicChant::job04Init` (`recompilation/src/DD_ONLINE/prog/cStateHuman.cpp`)
- `cStateMagicChant::setSynchronizeEffect` (`recompilation/src/DD_ONLINE/prog/cStateHuman.cpp`)
- `cTalkStateOrbPlPowerUp2::routineEffectMove` (`recompilation/src/DD_ONLINE/prog/cTalkStateOrbPlPowerUp2.cpp`)
- `cTalkStateOrbPlPowerUp::routineEffectMove` (`recompilation/src/DD_ONLINE/prog/cTalkStateOrbPlPowerUp.cpp`)
- `cTentacleInfo::callbackPause` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `cTentacleInfo::callbackStop` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `cTentacleInfo::updateTentacleMove` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `cTentacleInfo::updateTentacleStop` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `cWSCEpv::updateCmd` (`recompilation/src/DD_ONLINE/prog/rWeatherScript.cpp`)
- and 80 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1,882 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

rEffectProvider has 17 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rEffectList](rEffectList.md) | member `EffectElement::mpEffectList[8]` at 0x8; load-call in its load; 442 paths in 24 of 24 sampled files |
| loads | [rEffect2D](rEffect2D.md) | member `EffectElement::mpEffect2D[1]` at 0x48; load-call in its load |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprEpv` at 0x1d8; 150 inner loads; 12 paths |
| named by | [rShlParamList](../game-data-other/rShlParamList.md) | 167 paths in 24 of 24 sampled `.shl` |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md), [rStageJoint](../stage-and-map/rStageJoint.md), [rStageCustomParts](../stage-and-map/rStageCustomParts.md) | 615, 72 and 20 paths |
| named by | [rOmParam](../game-data-tables/rOmParam.md), [rWeatherInfoTbl](../stage-and-map/rWeatherInfoTbl.md), [rWepCateResTbl](../game-data-tables/rWepCateResTbl.md) | 220, 12 and 6 DTI ids |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 177 and 588 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc` and `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/epv/em/em0101/p_em0101.epv` | 11,094 | `EM/EM010100/effect/epv/em/em0101` |
| `nativePC/rom/om/om513083/effect/epv/om/p_om513083.epv` | 269 | `om/om513083/effect/epv/om` |
| `Human.arc:effect\epv\pl\pl0000\p_pl0000` | 1,232 packed, 19,570 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/effect/epv/em/em0101/p_em0101.epv.json`](/client/02030004-v2/EM/EM010100/effect/epv/em/em0101/p_em0101.epv.json).
