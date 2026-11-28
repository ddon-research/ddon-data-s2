---
status: reconstructed
---

# rOcdIrAdjPL

An "Ocd" rank per item rank, for the player side as the `PL` suffix suggests: each record maps an item rank to a rank factor *(the purpose is inferred from the member and class names; what "Ocd" and "Ir" stand for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ir_adj_pl` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cOcdIrAdjPL::DATA_VERSION`) |
| DTI id | `0x2af779f8` |
| Base chain | `rOcdIrAdjPL : rTbl2<cOcdIrAdjPL> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdIrAdjPL>::load` (0x1aa10e0), the default `loadCore` (0x1aa11f0), then `rOcdIrAdjPL::loadData` (0x6b21e0) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`ocdIrAdjPl.ir_adj_pl`: 28 records, 232 bytes):

| Field | Type | Offset in `cOcdIrAdjPL` |
| --- | --- | --- |
| `mItemLank` | `u32` | 0x8 |
| `mOcdRank` | `f32` | 0xc |

`mItemLank` is DWARF's spelling. The record differs from [rOcdIrAdj](rOcdIrAdj.md)'s only in its key. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl` (232 bytes): 28 records of `cOcdIrAdjPL` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mItemLank` | `mOcdRank` |
| --- | --- |
| 1 | 1 |
| 2 | 2 |
| 3 | 3 |
| 4 | 4 |
| 5 | 5 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl` | 232 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\ocdIrAdjPl` | 144 packed, 232 unpacked | rom root |
