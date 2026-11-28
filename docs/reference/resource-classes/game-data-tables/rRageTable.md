---
status: reconstructed
---

# rRageTable

When an enemy enrages: each record gives an HP band, as start and end percentages, the mind status the enemy enters and its longest duration in frames. The class lives in the enemy think (AI) code, `cpEnemyThink.h` *(the purpose is inferred from the member and class names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rag` |
| Version | `u32` at 0x0 = 257 (`getDataVersion()`; `cRage::DATA_VERSION` is a `u16` 257) |
| DTI id | `0x49ceb024` |
| Base chain | `rRageTable : rTbl2<cRage> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/cpEnemyThink.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 105 loose files; 105 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 105 of 105 files (all-roots run t649) |
| Save | own 0; derived 105 of 105 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cRage>::load` (0x1a593f0), the default `loadCore` (0x1a59500), then `rRageTable::loadData` (0x475b10) per record, which reads four fields with `nDDOIO::readData` at their DWARF width, 16 bytes on disk (`em015000.rag`: 2 records, 40 bytes; an empty table is 8 bytes). Of 64 sampled files, 51 hold two records and 5 none.

| Field | Type | Offset in `cRage` |
| --- | --- | --- |
| `mStatusStartHpPer` | `u32` | 0xc |
| `mStatusEndHpPer` | `u32` | 0x10 |
| `mMindStatus` | `u32` | 0x14 |
| `mMindStatusFrameMax` | `f32` | 0x18 |

The other members are runtime state, not in the file: `mEnable` (`bool`, 0x8), `mMindStatusForced` (`bool`, 0x1c), `mMindStatusFrame` (`f32`, 0x20) and `mNowMindStatus` (`u32`, 0x24).

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015000/obj/em/em015000/params/em015000.rag` (40 bytes): 2 records of `cRage` (40 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mEnable` | `mStatusStartHpPer` | `mStatusEndHpPer` | `mMindStatus` | `mMindStatusFrameMax` | `mMindStatusForced` | `mMindStatusFrame` | `mNowMindStatus` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| true | 85 | 65 | 1 | 0 | false | 0 | 0 |
| true | 30 | 10 | 1 | 0 | false | 0 | 0 |

ddon-extractor's JSON agrees on all 8 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 105 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 13 hits in 7 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 72 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015000/obj/em/em015000/params/em015000.rag` | 40 | `EM/EM015000/obj/em/em015000/params` |
| `nativePC/rom/EM/EM015706/obj/em/em015706/params/em015706.rag` | 8 | `EM/EM015706/obj/em/em015706/params` |
| `EM/EM015000.arc:obj\em\em015000\params\em015000` | 32 packed, 40 unpacked | `EM` |
