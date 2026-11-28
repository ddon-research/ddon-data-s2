---
status: reconstructed
---

# rGUIMapSetting

How the map screen lays out one map: its centre and rectangle, the floor base, how many textures tile it, scale and offsets, and a list of shapes per floor that mark regions *(inferred from the member names; one file per map, in `ui/02_map/map`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.gmp` |
| Version | 6 (`u32` at 0x4, after `DATA_MAGIC`); the header's `DATA_VERSION` is 4, but the load compares with 6, and the files hold 6 |
| DTI id | `0x2dcfba48` |
| Base chain | `rGUIMapSetting : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rGUIMapSetting.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 232 loose files; 232 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 232 of 232 files |
| Save | 232 of 232 round-trip through its own save |
| Status | whole |

## Inner workings

`rGUIMapSetting::load` (0x67cb30, a recorded body) reads through `nDDOIO::readData`:

1. `u32` magic, `DATA_MAGIC`.
2. `u32` version, 6 (the constant at 0x67cb91).
3. `mCenter` (two floats), `mFloorBaseId`, `mFloorBaseSizeId`, `mTextureNumX`, `mTextureNumY`, `mRect`, `mFoundationScale`, `mOffsetPosX`, `mOffsetPosY` and `mUseIdTex`.
4. `mArray` through `nDDOIO::readMtArray`: a count, then `cData` entries, each read by `cData::load` (slot 6): a shape (`mpShape`, an `AreaHitShape`, of `mShapeType`), `mFloorId` and `mVisible`.

`rGUIMapSetting::save` (0x67cd50, a harness-verified body) writes the same, with version 6, and each entry through `cData::save`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | one entry per `ui/02_map/map/*/*.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/02_map/map/field000/field000_m00/ui/02_map/map/field000/field000_m00.gmp` | 206 | `ui/02_map/map/field000/field000_m00/…` |
| `nativePC/rom/ui/02_map/map/pd007/pd007_m15/ui/02_map/map/pd007/pd007_m15.gmp` | 911 | `ui/02_map/map/pd007/pd007_m15/…` |
| `ui/02_map/map/field000/field000_m00.arc:ui\02_map\map\field000\field000_m00` | 88 packed, 206 unpacked | `nativePC/rom/ui/02_map/map/field000` |
