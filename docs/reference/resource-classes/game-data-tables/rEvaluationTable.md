---
status: reconstructed
---

# rEvaluationTable

How enemies weigh their evaluation categories: each record gives a category, its maximum, the percentage it decays by, a correction and a lasting correction. One file for every enemy, `evaluation.evl` under `em_common` *(inferred from the member names; `Hosei` and `Eizoku` read as the Japanese for "correction" and "lasting", and `Evalution` is DWARF's spelling)*.

## At a glance

| | |
| --- | --- |
| Extension | `.evl` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cEvaluationTable::DATA_VERSION`) |
| DTI id | `0x331f8048` |
| Base chain | `rEvaluationTable : rTbl2<cEvaluationTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEvaluationTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEvaluationTable>::load` (0x1a8ede0), the default `loadCore` (0x1a8eef0), then `rEvaluationTable::loadData` (0x672b20) per record, 20 bytes on disk (`evaluation.evl`: 7 records, 148 bytes), through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cEvaluationTable` |
| --- | --- | --- |
| `mEvalutionCategory` | `u32` | 0x8 |
| `mEvalutionCategoryMax` | `u32` | 0xc |
| `mEvalutionCategoryDecPer` | `f32` | 0x10 |
| `mEvalutionCategoryHosei` | `f32` | 0x14 |
| `mEvalutionCategoryEizokuHosei` | `f32` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/evaluation.evl` | 148 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\evaluation` | 80 packed, 148 unpacked | `.` |
