---
status: reconstructed
---

# rCameraQuakeList

The game's one table of camera shakes: named shakes, each with its head, main and tail times, magnitude, position, radius, spread, damping, period, roll and fade curves *(the purpose is [inferred](../../glossary.md#inferred) from the class name, the members and its single file `camera/cam_quake.cql`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cql` |
| Version | `DATA_VERSION` 1, the [XFS](../../glossary.md#xfs) minor version (`u16` at 0x6) |
| [DTI](../../glossary.md#dti) id | `0x3a947ac1` |
| [Base chain](../../glossary.md#base-chain) | `rCameraQuakeList : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCameraQuakeList.h`](/recompilation/src/DD_ONLINE/prog/rCameraQuakeList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCameraQuakeList::load` (0x64ec60) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 1, `MODE_STATE`; nothing follows. `rCameraQuakeList::save` (0x64ecf0) serializes `this` back as version 1 with the class's DTI. Both bodies are proven.

The one property, from `rCameraQuakeList::createProperty`, is `mQuakeList` (0x70, an `MtArray`). The sample's class table names, for its entries, exactly the members of `cQuakeParam` in the same header: `mName` (0x8, `MtString`), `mHeadTime`, `mMainTime`, `mTailTime` (0x10 to 0x18), `mMagnitude` and `mPos` (`MtVector3`, 0x20 and 0x30), `mRadius`, `mSpread`, `mDamping`, `mPeriod`, `mRoll`, `mBalance` (0x40 to 0x54), `mbAsync` (0x58), `mCamera1QuakeTime`, `mTarget1QuakeTime`, `mRoll1QuakeTime`, `mRandDrop` (0x5c to 0x68), `mHeadCurve` and `mTailCurve` (0x6c, 0x70). The names stored in the one file include `EverFall`, `Dragon_0` and `sample_0`.

## Data model

`cam_quake.cql` is the game's one table of camera shakes, an XFS object database of named `cQuakeParam` entries (such as `EverFall` and `Dragon_0`): each a magnitude and a position, how far it reaches, its head, main and tail times and its fade curves. A camera setting picks a shake by number (`cCamExParam::mQuakeNo`); the code that plays the shakes is not examined here.

<!-- data-model:generated begin -->
The classes `rCameraQuakeList` holds its data in: 1 type with 0 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCameraQuakeList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCameraQuakeList::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rCameraQuakeList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mQuakeList` | `MtArray` | 32 | The named camera shakes, an `MtArray` of `cQuakeParam` objects (name, head, main and tail times, magnitude, position, radius, spread, damping, period, roll and fade curves), deserialized from the XFS data; `cCamExParam::mQuakeNo` picks one by its position *(inferred: the name)*. |

### Nested types

#### `rCameraQuakeList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sCameraExt::createQuakeList` (`recompilation/src/DD_ONLINE/prog/sCameraExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `camera.arc` |

## Layout differences

The PC file is a 32-bit XFS database; the host widens it with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/camera/camera/cam_quake.cql` | 37,795 | `camera/camera` |
| `camera.arc:camera\cam_quake` | 2,968 packed, 37,795 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/camera/camera/cam_quake.cql.json`](/client/02030004-v2/camera/camera/cam_quake.cql.json).
