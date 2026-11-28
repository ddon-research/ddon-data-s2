---
status: reconstructed
---

# rErosionSmallInfoRes

The erosion settings of a small enemy: one record of cancel and cancel-wait timers and the scale rates while the erosion is active and inactive *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eroSmall_info` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cErosionSmallInfoRes::DATA_VERSION`) |
| DTI id | `0x68b68e59` |
| Base chain | `rErosionSmallInfoRes : rTbl2<cErosionSmallInfoRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` (shared with the other erosion tables) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 14 loose files; 14 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 14 of 14 files (all-roots run t649) |
| Save | own 0; derived 14 of 14 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionSmallInfoRes>::load` (0x1a8dbf0), the default `loadCore` (0x1a8dd00), then `rErosionSmallInfoRes::loadData` (0x671e70) per record, 20 bytes on disk (every file: 1 record, 28 bytes): five `f32` through `nDDOIO::readData`, in member order:

| Field | Offset in `cErosionSmallInfoRes` |
| --- | --- |
| `mCancelTimer` | 0x8 |
| `mCancelWaitTimer` | 0xc |
| `mScaleActiveRate` | 0x10 |
| `mScaleInActiveMax` | 0x14 |
| `mScaleInActiveMin` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info` (28 bytes): 1 record of `cErosionSmallInfoRes` (32 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mCancelTimer` | 480 |
| `mCancelWaitTimer` | 480 |
| `mScaleActiveRate` | 1.14 |
| `mScaleInActiveMax` | 0.92 |
| `mScaleInActiveMin` | 0.85 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 14 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info` | 28 | `EM/EM010160/obj/em/em010160/params` |
| `nativePC/rom/EM/EM010614/obj/em/em010614/params/em010614.eroSmall_info` | 28 | `EM/EM010614/obj/em/em010614/params` |
| `EM/EM010160.arc:obj\em\em010160\params\em010160` | 32 packed, 28 unpacked | `EM` |
