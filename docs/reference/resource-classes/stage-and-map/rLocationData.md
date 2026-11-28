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

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100.lcd` (2,949 bytes): 89 records of `rLocationData::Data` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mPos` † | {X: -120083, Y: 2654.33, Z: -85421.1} | {X: -111819, Y: 4056.76, Z: -60776.9} | {X: -86905.1, Y: 4682.36, Z: -55375.1} | {X: -229493, Y: 2519.3, Z: -51228.4} | {X: -207025, Y: 1947.66, Z: -77436.4} |
| `mRadius` | 50000 | 7000 | 3000 | 64500 | 5800 |
| `mAngle` | -147.08841 | -95.224815 | 23.442015 | 4.572378 | -49.475143 |
| `mRange` | 360 | 320 | 360 | 360 | 360 |
| `mMessageNo` | 460 | 451 | 519 | 461 | 452 |
| `mType` | 1 | 1 | 0 | 1 | 1 |
| `mWarpPointId` | 0 | 2 | 0 | 0 | 3 |
| `mSafeZone` | false | true | false | false | true |

The first 8 of 9 members. † ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 623 values compared.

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
