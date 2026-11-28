---
status: reconstructed
---

# rLocationData

A stage's named locations: each a position with a radius, angle and range, a message number, a type, a warp point and whether it is a safe zone *(inferred from the members of `rLocationData::Data`)*. One file per stage, held by its [rStageInfo](../stage-and-map/rStageInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.lcd` |
| Version | `DATA_VERSION` 16 (`u32` at 0x4, after the magic `lcd\0`) |
| DTI id | `0x68bfa317` |
| Base chain | `rLocationData : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLocationData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 33 loose files; 33 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 33 of 33 files |
| Save | 33 of 33 round-trip through a derived save (the load inverted) |
| Status | whole |

## Inner workings

`rLocationData::load` (0x69fcb0, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x64636c (`lcd\0`).
2. `u32` version, 16.
3. A `u32` count, then that many `Data` records, each by `Data::load`, into `mpArray` and `mArrayNum`. A record holds `mPos`, `mRadius`, `mAngle`, `mRange`, `mMessageNo`, `mType`, `mWarpPointId`, `mSafeZone` and `mVersion`.

The game cannot write these files: the class inherits `cResource::save`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rStageInfo](rStageInfo.md) | member `rStageInfo::mprLocation`, a `res_ptr<rLocationData>`; 6 paths in 3 of 24 sampled files; inner resource (33 loaded on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.lcd` | 2,949 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0407/st0407/scr/st0407/etc/st0407.lcd` | 111 | `stage/st0407/st0407/scr/st0407/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100` | 1,952 packed, 2,949 unpacked | `nativePC/rom/stage/st0100` |
