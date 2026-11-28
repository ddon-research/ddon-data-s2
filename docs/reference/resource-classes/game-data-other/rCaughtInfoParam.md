---
status: reconstructed
---

# rCaughtInfoParam

How a character is held when caught (grabbed): per catch type, the caught-action table to play and the fixed position and angle offsets; one file per enemy kind or body type (`em_goblin_s`, `humanenemy`) *(inferred from the members and the folders `obj/catchparam`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.caip` |
| Version | 15: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 15 in 64 of 64 sampled files |
| DTI id | `0x6aff2211` |
| Base chain | `rCaughtInfoParam : rTbl2<cCaughtInfoParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 197 loose; 197 archive entries, each with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 197 of 197 |
| Save | own 0; derived 197 of 197 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (3 in 55 of 64 sampled files), then the records. `loadData` (0x651ac0) reads each `cCaughtInfoParam`: `mCatchType` and `mCaughtActionTblNo` (`u32`), then `mConstOffsetPos` and `mConstOffsetAngle` (`readV3`, `MtVector3`). The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rOmParam` ([Game data tables](../game-data-tables/index.md)) | DTI in files: 14 in 2 of 2 `.omp` |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 197 loaded by the harness |
| loaded or held by | `rArchiveListArray` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 18 in 10 of 24 sampled `.ala` |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 17 in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/catchparam/em_goblin_s.caip` | 104 | `EM/EM010100/obj/catchparam` |
| `nativePC/rom/EM/EM011072/obj/catchparam/humanenemy.caip` | 104 | `EM/EM011072/obj/catchparam` |
| `Human.arc:obj\catchparam\pl000000` | 208 packed, 552 unpacked | `.` |
