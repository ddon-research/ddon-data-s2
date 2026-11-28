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
| Base chain | `rCameraList : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/XFramework/rCameraList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit record tables, `pc32`) |
| Files | 37 loose files; 37 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line, returns false |
| Load | 37 of 37 files |
| Save | own 0, derived 37 of 37 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCameraList::load` (0x11c2240, a [recorded body](../../glossary.md#body)) reads the whole stream into one block and fixes it up in place:

1. It allocates `getLength()` bytes into `mpHdr` (a `CAMERA_LIST_HDR`) and reads the file into it.
2. `magic` must be 0x4d434c (`LCM\0`) and `version` must equal `DATA_VERSION`.
3. For each of `camera_num` entries, the offset in `pcamera[i]` becomes a pointer into the block.
4. For each `CAMERA_INFO`, the `pparam` and `pparamex` offsets of the three `nMotion::MOTION_PARAM` curves (`mot_pos`, `mot_target`, `mot_quat`) and the `pparam` of the `nMotion::CURVE_PARAM` `mot_fov` are relocated the same way.

`rCameraList::save` (0x11c23c0) returns false; the round trip goes through a derived save that writes the block back with the pointers turned into offsets.

## Data model

<!-- data-model:generated begin -->
The classes `rCameraList` holds its data in, from the DWARF layout records: 5 types with 37 fields, 1 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rCameraList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rCameraList::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rCameraList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHdr` | `rCameraList::CAMERA_LIST_HDR*` |  |  |

### Nested types

#### `rCameraList::CAMERA_INFO`

A class of 216 bytes (0xd8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `userdata` | `s32[8]` |  |  |
| 0x20 | `frame_num` | `u32` |  |  |
| 0x24 | `fovtype` | `u32` |  |  |
| 0x28 | `aspect` | `f32` |  |  |
| 0x2c | `padding` | `u32` |  |  |
| 0x30 | `mot_pos` | `nMotion::MOTION_PARAM` | 48 |  |
| 0x60 | `mot_target` | `nMotion::MOTION_PARAM` | 48 |  |
| 0x90 | `mot_quat` | `nMotion::MOTION_PARAM` | 48 |  |
| 0xc0 | `mot_fov` | `nMotion::CURVE_PARAM` | 24 |  |

#### `rCameraList::CAMERA_LIST_HDR`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  |  |
| 0x4 | `version` | `u16` |  |  |
| 0x6 | `camera_num` | `u16` |  |  |
| 0x8 | `pcamera` | `rCameraList::CAMERA_INFO* [1]` |  |  |

#### `rCameraList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nMotion::CURVE_PARAM` | 11 | 24 | [`nMotion::CURVE_PARAM`](../../data-classes/event-and-camera/nMotion.CURVE_PARAM.md) |
| `nMotion::MOTION_PARAM` | 13 | 48 | [`nMotion::MOTION_PARAM`](../../data-classes/shared/nMotion.MOTION_PARAM.md) |

### Readers

- `nMotion::setupCurveParam` (`shared/nMotion.cpp`)
- `nMotion::setupParam` (`shared/nMotion.cpp`)
- `rCameraParamList::load` (`shared/rCameraParamList.cpp`)
- `rMotionList::load` (`shared/rMotionList.cpp`)
- `save` (`derived/rCameraList.save.cpp`)
- `save` (`derived/rMotionList.save.cpp`)
- `uMotionCamera::setCameraList` (`rCameraParamList/uMotionCamera.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rCameraParamList](rCameraParamList.md) | member `mprCameraList` at 0x98 |
| loaded by | [rScheduler](rScheduler.md) | inner resource in the harness (37 loads); a path in its `.sdl` files |
| held by | [rArchive](../../formats/archive.md) | an entry of each event's `.arc` |

## Layout differences

The file is a memory image whose offset slots are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens the record tables at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0100/st0100ev055/event/st0100/ev055/list/camera/camera.lcm` | 11,508 | `event/st0100/st0100ev055/event/st0100/ev055/list/camera` |
| `nativePC/rom/event/st0408/st0408ev005/event/st0408/ev005/list/camera/camera.lcm` | 57,268 | `event/st0408/st0408ev005/event/st0408/ev005/list/camera` |
| `event/st0100/st0100ev055.arc:event\st0100\ev055\list\camera\camera` | 8,696 packed, 11,508 unpacked | `nativePC/rom/event/st0100` |
