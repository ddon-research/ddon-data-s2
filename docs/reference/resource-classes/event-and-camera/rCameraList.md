---
status: reconstructed
---

# rCameraList

The camera cuts of one cut scene: per camera, the motion curves of its position, target, rotation and field of view *([inferred](../../glossary.md#inferred) from the members `mot_pos`, `mot_target`, `mot_quat`, `mot_fov` and from the files' folder `event/.../list/camera`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lcm` |
| Version | `DATA_VERSION` 5 (`u16` at 0x4, after the magic `LCM\0`) |
| [DTI](../../glossary.md#dti) id | `0x39c52040` |
| [Base chain](../../glossary.md#base-chain) | `rCameraList : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | [`recompilation/src/XFramework/rCameraList.h`](/recompilation/src/XFramework/rCameraList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 37 loose files; 37 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line, returns false |
| Load | 37 of 37 files |
| Save | own 0,; derived 37 of 37 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCameraList::load` (0x11c2240, a [recorded body](../../glossary.md#recorded-body)) reads the whole stream into one block and fixes it up in place:

1. It allocates `getLength()` bytes into `mpHdr` (a `CAMERA_LIST_HDR`) and reads the file into it.
2. `magic` must be 0x4d434c (`LCM\0`) and `version` must equal `DATA_VERSION`.
3. For each of `camera_num` entries, the offset in `pcamera[i]` becomes a pointer into the block.
4. For each `CAMERA_INFO`, the `pparam` and `pparamex` offsets of the three `nMotion::MOTION_PARAM` curves (`mot_pos`, `mot_target`, `mot_quat`) and the `pparam` of the `nMotion::CURVE_PARAM` `mot_fov` are relocated the same way.

`rCameraList::save` (0x11c23c0) returns false; the [round trip](../../glossary.md#round-trip) goes through a derived save that writes the block back with the pointers turned into offsets.

## Data model

A camera list holds the camera cuts of one cut scene. Its file is one block relocated in place: a header with the number of cameras, then per camera its length in frames and four curves, the position, the look-at point, the rotation and the field of view, each an `nMotion` curve of the same kind the motion lists use for joints ([rMotionList](../animation-and-motion/rMotionList.md)). The 37 files sit beside the events' timelines, and the [rScheduler](rScheduler.md) of an event creates its camera list as a resource.

<!-- data-model:generated begin -->
The classes `rCameraList` holds its data in: 5 types with 37 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCameraList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCameraList::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rCameraList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHdr` | `rCameraList::CAMERA_LIST_HDR*` |  | The whole file as one block, read and relocated in place by `load`: the header, then the cameras it points at. |

### Nested types

#### `rCameraList::CAMERA_INFO`

A class of 216 bytes (0xd8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `userdata` | `s32[8]` |  | Eight words for the tool or the game's own use, not read by the load. *(inferred: the name)* |
| 0x20 | `frame_num` | `u32` |  | The cut's length in frames. *(inferred: the name)* |
| 0x24 | `fovtype` | `u32` |  | How `mot_fov` is to be read, for example as a vertical or a horizontal angle. *(inferred: the name)* |
| 0x28 | `aspect` | `f32` |  | The aspect ratio the cut was authored for. *(inferred: the name)* |
| 0x2c | `padding` | `u32` |  | Padding to align the curves that follow. |
| 0x30 | `mot_pos` | `nMotion::MOTION_PARAM` | 48 | The camera's position over the cut, an `nMotion::MOTION_PARAM` curve whose `pparam` and `pparamex` offsets `load` relocates. |
| 0x60 | `mot_target` | `nMotion::MOTION_PARAM` | 48 | The point the camera looks at over the cut, a `MOTION_PARAM` curve relocated the same way. |
| 0x90 | `mot_quat` | `nMotion::MOTION_PARAM` | 48 | The camera's rotation over the cut, a `MOTION_PARAM` curve relocated the same way. *(inferred: the name, a quaternion)* |
| 0xc0 | `mot_fov` | `nMotion::CURVE_PARAM` | 24 | The field of view over the cut, an `nMotion::CURVE_PARAM` float curve whose `pparam` `load` relocates. |

#### `rCameraList::CAMERA_LIST_HDR`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The file's magic, 0x4d434c (`LCM\0`); `load` fails on any other. |
| 0x4 | `version` | `u16` |  | The format version, which must equal `DATA_VERSION`. |
| 0x6 | `camera_num` | `u16` |  | The number of cameras (cuts) in `pcamera`. |
| 0x8 | `pcamera` | `rCameraList::CAMERA_INFO* [1]` |  | One file offset per camera, which `load` turns into a pointer to its `CAMERA_INFO`; a null offset stays null. |

#### `rCameraList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nMotion::CURVE_PARAM` | 11 | 24 | [`nMotion::CURVE_PARAM`](../../data-classes/event-and-camera/nMotion.CURVE_PARAM.md) |
| `nMotion::MOTION_PARAM` | 13 | 48 | [`nMotion::MOTION_PARAM`](../../data-classes/shared/nMotion.MOTION_PARAM.md) |

### Readers

- `cCamImpMot::moveSub` (`recompilation/src/DD_ONLINE/prog/cCameraGameMot.cpp`)
- `nMotion::setupCurveParam` (`recompilation/src/XFramework/nMotion.cpp`)
- `nMotion::setupParam` (`recompilation/src/XFramework/nMotion.cpp`)
- `rCameraParamList::load` (`recompilation/src/DD_ONLINE/prog/rCameraParamList.cpp`)
- `rMotionList::load` (`recompilation/src/XFramework/rMotionList.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCameraList`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionList`, which the export leaves out
- `uModel::setupMotionParam` (`recompilation/src/XFramework/uModelMotion.cpp`)
- `uMotionCamera::getFrameMax` (`recompilation/src/XFramework/uMotionCamera.cpp`)
- `uMotionCamera::move` (`recompilation/src/XFramework/uMotionCamera.cpp`)
- `uMotionCamera::setCameraList` (`recompilation/src/XFramework/uMotionCamera.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 37 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rCameraParamList](rCameraParamList.md) | member `mprCameraList` at 0x98 |
| loaded by | [rScheduler](rScheduler.md) | inner resource in the [harness](../../glossary.md#harness) (37 loads); a path in its `.sdl` files |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of each event's `.arc` |

## Layout differences

The file is a memory image whose offset slots are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens the record tables at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0100/st0100ev055/event/st0100/ev055/list/camera/camera.lcm` | 11,508 | `event/st0100/st0100ev055/event/st0100/ev055/list/camera` |
| `nativePC/rom/event/st0408/st0408ev005/event/st0408/ev005/list/camera/camera.lcm` | 57,268 | `event/st0408/st0408ev005/event/st0408/ev005/list/camera` |
| `event/st0100/st0100ev055.arc:event\st0100\ev055\list\camera\camera` | 8,696 packed, 11,508 unpacked | `nativePC/rom/event/st0100` |

**See also:** how the game uses this class in [Events, cutscenes and the scenario](../../../explanation/features/events.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev055/event/st0100/ev055/list/camera/camera.lcm.json`](/client/02030004-v2/event/st0100/st0100ev055/event/st0100/ev055/list/camera/camera.lcm.json).
