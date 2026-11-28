---
status: reconstructed
---

# rOcdImmuneParamRes

Per-enemy immunity to each "Ocd" state: each record gives an Ocd id, an immunity rate and a count *(the purpose is inferred from the member names; what "Ocd" stands for and what `mImmuneNum` counts are not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.oIp` |
| Version | `u32` at 0x0 = 23 (`getDataVersion()`) |
| DTI id | `0x3c987d87` |
| Base chain | `rOcdImmuneParamRes : rTbl2<cOcdImmuneParamRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 315 loose files; 315 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 315 of 315 files (all-roots run t649) |
| Save | own 0; derived 315 of 315 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdImmuneParamRes>::load` (0x1aa9fb0), the default `loadCore` (0x1aaa0c0), then `rOcdImmuneParamRes::loadData` (0x6c5d20) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 12 bytes on disk (`em010100.oIp`: 74 records, 896 bytes). All 64 sampled files hold 74 records.

| Field | Type | Offset in `cOcdImmuneParamRes` |
| --- | --- | --- |
| `mOcdUID` | `u32` | 0x8 |
| `mImmuneRate` | `f32` | 0xc |
| `mImmuneNum` | `u32` | 0x10 |

The class shares `rOcdParam.h` with [rOcdStatusParamRes](rOcdStatusParamRes.md). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.oIp` (896 bytes): 74 records of `cOcdImmuneParamRes` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mOcdUID` | `mImmuneRate` | `mImmuneNum` |
| --- | --- | --- |
| 1 | 1 | 0 |
| 2 | 1 | 0 |
| 3 | 1 | 0 |
| 4 | 1 | 0 |
| 5 | 1 | 0 |

ddon-extractor's JSON agrees on all 222 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 315 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 33 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 108 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.oIp` | 896 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015840/obj/em/em015840/params/em015840.oIp` | 896 | `EM/EM015840/obj/em/em015840/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 192 packed, 896 unpacked | `EM` |
