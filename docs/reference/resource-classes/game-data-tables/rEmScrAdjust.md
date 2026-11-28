---
status: reconstructed
---

# rEmScrAdjust

Enemy terrain-collision ("scr") adjustments: per size class, the collision radius and height, the fall limit and the range of the ground-normal check *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.em_scr_adj` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cEmScrAdjust::DATA_VERSION`) |
| DTI id | `0x5c7c2df7` |
| Base chain | `rEmScrAdjust : rTbl2<cEmScrAdjust> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmScrAdjust.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmScrAdjust>::load` (0x1a884a0), the default `loadCore` (0x1a885b0), then `rEmScrAdjust::loadData` (0x669510) per record, 16 bytes on disk (the sample: 7 records, 120 bytes):

| Field | Type | Offset in `cEmScrAdjust` |
| --- | --- | --- |
| `mRadius` | `f32` | 0x8 |
| `mHeight` | `f32` | 0xc |
| `mFallLimit` | `f32` | 0x10 |
| `mNormalCheckRange` | `f32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/em.em_scr_adj` (120 bytes): 7 records of `cEmScrAdjust` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mRadius` | `mHeight` | `mFallLimit` | `mNormalCheckRange` |
| --- | --- | --- | --- |
| 30 | 50 | 50 | -1 |
| 150 | 200 | 130 | 60 |
| 300 | 0 | 150 | 60 |
| 400 | 500 | 200 | 60 |
| 90 | 100 | 50 | -1 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/em.em_scr_adj` | 120 | `em_common/obj/em/emParams` |
