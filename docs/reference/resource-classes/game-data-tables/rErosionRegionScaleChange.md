---
status: reconstructed
---

# rErosionRegionScaleChange

How an erosion region's scale changes: each record gives the scale to start from and the number of frames the change takes. One file for every enemy, under `em_common/obj/em/emParams` *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.scl_change` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cErosionRegionScaleChange::DATA_VERSION`) |
| DTI id | `0x4aa35586` |
| Base chain | `rErosionRegionScaleChange : rTbl2<cErosionRegionScaleChange> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegionScaleChange.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionRegionScaleChange>::load` (0x1a8e8a0), the default `loadCore` (0x1a8e9b0), then `rErosionRegionScaleChange::loadData` (0x6724f0) per record, 16 bytes on disk (`emErosionScaleChange.scl_change`: 3 records, 56 bytes):

| Field | Type | Offset in `cErosionRegionScaleChange` |
| --- | --- | --- |
| `mInitScale` | `MtVector3` (`readV3`, 12 bytes) | 0x10 |
| `mChangeFrame` | `f32` (`nDDOIO::readData`) | 0x20 |

[rErosionRegion](rErosionRegion.md) has a `mScaleChangeType`; what it selects here is not traced. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/emErosionScaleChange.scl_change` (56 bytes): 3 records of `cErosionRegionScaleChange` (48 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mChangeFrame` |
| --- |
| 0 |
| 10 |
| 10 |

1 member the dump does not print and the extractor does not name is left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/emErosionScaleChange.scl_change` | 56 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\emErosionScaleChange` | 32 packed, 56 unpacked | `.` |
