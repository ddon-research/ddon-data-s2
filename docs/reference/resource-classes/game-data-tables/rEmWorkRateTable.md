---
status: reconstructed
---

# rEmWorkRateTable

An enemy's work rates: each record pairs a rate with the status it applies in *(inferred from the member names)*. Most sampled files hold two records.

## At a glance

| | |
| --- | --- |
| Extension | `.ewk` |
| Version | `u32` at 0x0 = 258 (`getDataVersion()`, `cEmWorkRateTable::DATA_VERSION`) |
| DTI id | `0x599e3aea` |
| Base chain | `rEmWorkRateTable : rTbl2<cEmWorkRateTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmWorkRateTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 165 loose files; 165 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 165 of 165 files (all-roots run t649) |
| Save | own 0; derived 165 of 165 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmWorkRateTable>::load` (0x1a89d40), the default `loadCore` (0x1a89e50), then `rEmWorkRateTable::loadData` (0x66aab0) per record, 8 bytes on disk (`em010211.ewk`: 2 records, 24 bytes), both fields through `nDDOIO::readData`:

| Field | Type | Offset in `cEmWorkRateTable` |
| --- | --- | --- |
| `mWorkRate` | `f32` | 0x8 |
| `mWorkRateStatus` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.ewk` (24 bytes): 2 records of `cEmWorkRateTable` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mWorkRate` | `mWorkRateStatus` |
| --- | --- |
| 0.97 | 2 |
| 1.05 | 2 |

ddon-extractor's JSON agrees on all 4 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 165 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 20 hits in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 141 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.ewk` | 24 | `EM/EM010211/obj/em/em010211/params` |
| `nativePC/rom/EM/EM015502/obj/em/em015502/params/em015502.ewk` | 24 | `EM/EM015502/obj/em/em015502/params` |
| `EM/EM010211.arc:obj\em\em010211\params\em010211` | 32 packed, 24 unpacked | `EM` |
