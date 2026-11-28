---
status: partial
---

# rCameraList

The camera cuts of one cut scene: per camera, the motion curves of its position, target, rotation and field of view *(inferred from the members `mot_pos`, `mot_target`, `mot_quat`, `mot_fov` and from the files' folder `event/.../list/camera`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lcm` |
| Version | `DATA_VERSION` 5 (`u16` at 0x4, after the magic `LCM\0`) |
| DTI id | `0x39c52040` |
| Base chain | `rCameraList : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/XFramework/rCameraList.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC layout differs (32-bit record tables). The host translates every file, and all 37 then load and round-trip.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit record tables) |
| Files | 37 loose files; 37 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: out of line, returns false |
| Load | 37 of 37 files |
| Save | own 0, derived 37 of 37 (a written derived save) |
| Status | out of scope; would be whole |

## Inner workings

`rCameraList::load` (0x11c2240, a recorded body) reads the whole stream into one block and fixes it up in place:

1. It allocates `getLength()` bytes into `mpHdr` (a `CAMERA_LIST_HDR`) and reads the file into it.
2. `magic` must be 0x4d434c (`LCM\0`) and `version` must equal `DATA_VERSION`.
3. For each of `camera_num` entries, the offset in `pcamera[i]` becomes a pointer into the block.
4. For each `CAMERA_INFO`, the `pparam` and `pparamex` offsets of the three `nMotion::MOTION_PARAM` curves (`mot_pos`, `mot_target`, `mot_quat`) and the `pparam` of the `nMotion::CURVE_PARAM` `mot_fov` are relocated the same way.

`rCameraList::save` (0x11c23c0) returns false; the round trip goes through a derived save that writes the block back with the pointers turned into offsets.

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
