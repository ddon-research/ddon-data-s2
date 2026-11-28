---
status: partial
---

# rCameraParamList

A list of camera parameter sets for an enemy, an event or a stage, each set a `cCamExParam` object, with the camera list it plays *(inferred from the members `mParamList`, `mCameraListPath` and from the files' folders `camera/cam` and `event/.../fsm`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cpl` |
| Version | `DATA_VERSION` 6, the XFS minor version (`u16` at 0x6) |
| DTI id | `0x12c3bfa7` |
| Base chain | `rCameraParamList : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCameraParamList.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC files are 32-bit XFS. The host translates every file, and all 326 then load and round-trip.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 326 loose files; 326 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: out of line |
| Load | 326 of 326 files |
| Save | own 32, derived 326 of 326 |
| Status | out of scope; would be whole |

## Inner workings

`rCameraParamList::load` (0x64e660, a recorded body):

1. An `MtSerializer` (64 KiB work buffer) deserializes the [XFS](../../formats/xfs.md) database into `this` with `DATA_VERSION` and `MODE_STATE`; a null result fails the load.
2. It releases any previous `mprCameraList` and creates the [rCameraList](rCameraList.md) named by `mCameraListPath` through `sArchiveManager::createRes` (`ARC_LOAD_MODE_ONCE`).
3. For each `cCamExParam` in `mParamList`, it sets `mprCameraParamList` back to `this` and `mCameraParamListIndex` to its index.

`rCameraParamList::save` (0x64e780) serializes `this` as XFS version 6 with the class's DTI.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rCameraList](rCameraList.md) | member `mprCameraList` at 0x98 |
| held by | `rStageInfo` | member `mprCmrPrmLstFld` at 0xd8; inner resource (49 loads); 3 paths in 3 of 24 sampled `.sti` |
| named by | [rEventParam](rEventParam.md) | 116 paths in `event_list.evp` |
| named by | `rArchiveListArray` | 27 DTI ids in 10 of 24 sampled `.ala` |
| named by | `rLanguageResIDConverter` | 73 DTI ids in `lng_jpn.lrc` |
| held by | [rArchive](../../formats/archive.md) | archive entries such as `camera.arc` and `job01.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010205/camera/cam/em/em010205.cpl` | 9,405 | `EM/EM010205/camera/cam/em` |
| `nativePC/rom/event/st0201/st0201ev130/event/st0201/ev130/fsm/st0201ev130.cpl` | 7,045 | `event/st0201/st0201ev130/event/st0201/ev130/fsm` |
| `camera.arc:camera\cam\template` | 2,896 packed, 33,975 unpacked | `nativePC/rom` |
