---
status: reconstructed
---

# rEmScaleTable

Per-enemy bone scales over time: each record scales one bone to a vector at a frame. Most files are empty (47 of 64 sampled hold no record) *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esl` |
| Version | `u32` at 0x0 = 257 (`getDataVersion()`, `cEmScaleTable::DATA_VERSION`) |
| DTI id | `0x57caa445` |
| Base chain | `rEmScaleTable : rTbl2<cEmScaleTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmScaleTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 95 loose files; 95 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 95 of 95 files (all-roots run t649) |
| Save | own 0; derived 95 of 95 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmScaleTable>::load` (0x1a88010), the default `loadCore` (0x1a88120), then `rEmScaleTable::loadData` (0x669190) per record, 20 bytes on disk (`em010300.esl`: 2 records, 48 bytes; an empty table is 8 bytes):

| Field | Type | Offset in `cEmScaleTable` |
| --- | --- | --- |
| `mBoneNo` | `u32` | 0x8 |
| `mFrame` | `f32` | 0xc |
| `mScale` | `MtVector3` (`readV3`) | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.esl` (48 bytes): 2 records of `cEmScaleTable` (32 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mBoneNo` | `mFrame` | `mScale` † |
| --- | --- | --- |
| 7 | 30 | {X: 1, Y: 1, Z: 1} |
| 7 | 15 | {X: 1.5, Y: 1.5, Z: 1.5} |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 4 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 95 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 10 hits in 7 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 95 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010300/obj/em/em010300/params/em010300.esl` | 48 | `EM/EM010300/obj/em/em010300/params` |
| `nativePC/rom/EM/EM015100/obj/em/em015100/params/em015100.esl` | 8 | `EM/EM015100/obj/em/em015100/params` |
