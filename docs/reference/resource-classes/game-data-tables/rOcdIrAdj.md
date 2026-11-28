---
status: reconstructed
---

# rOcdIrAdj

An "Ocd" rank per level: each record maps a level to a rank factor *(the purpose is inferred from the member names; what "Ocd" and "Ir" stand for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ir_adj` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cOcdIrAdj::DATA_VERSION`) |
| DTI id | `0x575e584a` |
| Base chain | `rOcdIrAdj : rTbl2<cOcdIrAdj> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdIrAdj.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdIrAdj>::load` (0x1aa0c90), the default `loadCore` (0x1aa0da0), then `rOcdIrAdj::loadData` (0x6b1e60) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`ocdIrAdj.ir_adj`: 20 records, 168 bytes):

| Field | Type | Offset in `cOcdIrAdj` |
| --- | --- | --- |
| `mLv` | `u32` | 0x8 |
| `mOcdRank` | `f32` | 0xc |

The header also declares [rOcdIrAdjPL](rOcdIrAdjPL.md), the same table keyed by item rank. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/ocdIrAdj.ir_adj` (168 bytes): 20 records of `cOcdIrAdj` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mLv` | `mOcdRank` |
| --- | --- |
| 1 | 1 |
| 6 | 2 |
| 11 | 3 |
| 16 | 4 |
| 21 | 5 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/ocdIrAdj.ir_adj` | 168 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\ocdIrAdj` | 104 packed, 168 unpacked | rom root |
