---
status: reconstructed
---

# rFatAdjust

Body-fat corrections for the character editor: each record gives a fat threshold and the rotation and translation applied from it, one table each for custom, event and job bodies (`custom.fat_adjust`, `event.fat_adjust`, `job.fat_adjust`) *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fat_adjust` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cFatAdjust::DATA_VERSION`) |
| DTI id | `0x3a4ac634` |
| Base chain | `rFatAdjust : rTbl2<cFatAdjust> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFatAdjust.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649) |
| Save | own 0; derived 3 of 3 round trips |
| Status | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cFatAdjust>::load` (0x1a8fe90), the default `loadCore` (0x1a8ffa0), then `rFatAdjust::loadData` (0x674f40) per record, 28 bytes on disk (every file: 11 records, 316 bytes):

| Field | Type | Offset in `cFatAdjust` |
| --- | --- | --- |
| `mThreshold` | `f32` (`readF32`) | 0x8 |
| `mRot` | `MtVector3` (`readV3`, 12 bytes) | 0x10 |
| `mTrans` | `MtVector3` (`readV3`, 12 bytes) | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust` (316 bytes): 11 records of `cFatAdjust` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mThreshold` |
| --- |
| 0.5 |
| 0 |
| 0 |
| 0.5 |
| 0.5 |

2 members the dump does not print and the extractor does not name are left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/custom.fat_adjust` | 316 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/edit/preset/body/job.fat_adjust` | 316 | `character_edit_common/obj/pl/pl000000/edit/preset/body` |
| `character_edit_common.arc:obj\pl\pl000000\edit\preset\body\event` | 32 packed, 316 unpacked | `.` |
