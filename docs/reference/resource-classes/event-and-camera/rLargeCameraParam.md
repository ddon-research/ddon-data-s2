---
status: reconstructed
---

# rLargeCameraParam

The camera settings for large enemies: per enemy id two ranges, a camera and a group *(inferred from the record fields `mEmId`, `mRange1`, `mRange2`, `mCamera`, `mGroup` and the file name `em_large_camera.lcp`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lcp` |
| Version | 3 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x639f3ad8` |
| Base chain | `rLargeCameraParam : rTbl2Base : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLargeCameraParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
| Save | derived 1 of 1 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cLargeCameraParam` records, read by `rTbl2<cLargeCameraParam>::load` (0x1a995d0) and `loadCore` (0x1a996e0). `rLargeCameraParam::loadData` (0x693120) reads per record `mEmId`, `mRange1`, `mRange2`, `mCamera` and `mGroup`.

## Sample values

`nativePC/rom/camera/param/em_large_camera.lcp` (2,337 bytes): 137 records of `cLargeCameraParam` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mEmId` | `mRange1` | `mRange2` | `mCamera` | `mGroup` |
| --- | --- | --- | --- | --- |
| 86016 | 1000 | 1400 | 1 | false |
| 86017 | 1000 | 1400 | 1 | false |
| 86018 | 1000 | 1400 | 1 | false |
| 86019 | 1000 | 1400 | 1 | false |
| 86048 | 1000 | 1400 | 1 | false |

ddon-extractor's JSON agrees on all 685 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `camera.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/camera/param/em_large_camera.lcp` | 2,337 | `camera/param` |
| `camera.arc:param\em_large_camera` | 440 packed, 2,337 unpacked | `nativePC/rom` |
