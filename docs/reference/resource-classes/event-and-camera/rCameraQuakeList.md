---
status: reconstructed
---

# rCameraQuakeList

The game's one table of camera shakes *(inferred from the class name and its single file `camera/cam_quake.cql`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cql` |
| Version | `DATA_VERSION` 1, the XFS minor version (`u16` at 0x6) |
| DTI id | `0x3a947ac1` |
| Base chain | `rCameraQuakeList : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCameraQuakeList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rCameraQuakeList::load` (0x64ec60) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 1, `MODE_STATE`; nothing follows. `rCameraQuakeList::save` (0x64ecf0) serializes `this` back as version 1 with the class's DTI. Both bodies are proven.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `camera.arc` |

## Layout differences

The PC file is a 32-bit XFS database; the host widens it with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/camera/camera/cam_quake.cql` | 37,795 | `camera/camera` |
| `camera.arc:camera\cam_quake` | 2,968 packed, 37,795 unpacked | `nativePC/rom` |
