---
status: reconstructed
---

# rErosionRegion

The erosion regions of an enemy: each record gives a region category and up to three joints, each with the shell index fired when the region breaks and when it regrows, plus the joints and type of a scale change *(inferred from the member names; "ersion" is the file's own spelling)*.

## At a glance

| | |
| --- | --- |
| Extension | `.reg_ersion` |
| Version | `u32` at 0x0 = 6 (`getDataVersion()`, `cErosionRegionRes::DATA_VERSION`) |
| DTI id | `0x084a77d5` |
| Base chain | `rErosionRegion : rTbl2<cErosionRegionRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 8 loose files; 8 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 8 of 8 files (all-roots run t649) |
| Save | own 0; derived 8 of 8 round trips |
| Status | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionRegionRes>::load` (0x1a8d930), the default `loadCore` (0x1a8da40), then `rErosionRegion::loadData` (0x671be0) per record, 52 bytes on disk (`em015012.reg_ersion`: 3 records, 164 bytes; `em015717.reg_ersion`: 4 records, 216 bytes): thirteen `s32` through `nDDOIO::readData`, in member order but for one gap:

| Field | Offset in `cErosionRegionRes` |
| --- | --- |
| `mRegionCategory` | 0x8 |
| `mJointNo`, `mBreakShlIndex`, `mGenerateShlIndex` | 0x10, 0x14, 0x18 |
| `mJointNo2`, `mBreakShlIndex2`, `mGenerateShlIndex2` | 0x1c, 0x20, 0x24 |
| `mJointNo3`, `mBreakShlIndex3`, `mGenerateShlIndex3` | 0x28, 0x2c, 0x30 |
| `mScaleJointNo`, `mScaleJointNo2`, `mScaleChangeType` | 0x34, 0x38, 0x3c |

`mRegeneratePriority` (0xc) is never read from the file.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion` (164 bytes): 3 records of `cErosionRegionRes` (64 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 |
| --- | --- | --- | --- |
| `mRegionCategory` | 1 | 2 | 3 |
| `mRegeneratePriority` | 0 | 0 | 0 |
| `mJointNo` | 69 | 68 | 70 |
| `mBreakShlIndex` | 0 | 0 | 0 |
| `mGenerateShlIndex` | 0 | 0 | 0 |
| `mJointNo2` | -1 | -1 | 71 |
| `mBreakShlIndex2` | 0 | 0 | 0 |
| `mGenerateShlIndex2` | 0 | 0 | 0 |

The first 8 of 14 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 8 entries in ARCC tables |

The other erosion tables, by name only (no edge links them): [rErosionInfoRes](rErosionInfoRes.md) in the same folder, [rErosionSmallInfoRes](rErosionSmallInfoRes.md), [rErosionSuperInfoRes](rErosionSuperInfoRes.md), and the game-wide [rErosionRegionScaleChange](rErosionRegionScaleChange.md) and [rErosionShakeConvert](rErosionShakeConvert.md).

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015012/obj/em/em015012/params/em015012.reg_ersion` | 164 | `EM/EM015012/obj/em/em015012/params` |
| `nativePC/rom/EM/EM015717/obj/em/em015717/params/em015717.reg_ersion` | 216 | `EM/EM015717/obj/em/em015717/params` |
| `EM/EM015012.arc:obj\em\em015012\params\em015012` | 56 packed, 164 unpacked | `EM` |
