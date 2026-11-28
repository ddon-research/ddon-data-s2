---
status: reconstructed
---

# rJobLevelUpTbl2

What a job gains per level: each record gives a level and the attack, defence, magic attack and magic defence for it, one file per job (`job01.jlt2` to `job09.jlt2`) *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jlt2` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cIncreaseParam2::DATA_VERSION`) |
| DTI id | `0x6f98baa5` |
| Base chain | `rJobLevelUpTbl2 : rTbl2<cIncreaseParam2> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJobLevelUpTbl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 9 loose files; 9 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 9 of 9 files (all-roots run t649) |
| Save | own 0; derived 9 of 9 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cIncreaseParam2>::load` (0x1a95bb0), the default `loadCore` (0x1a95cc0), then `rJobLevelUpTbl2::loadData` (0x68da70) per record, 20 bytes on disk (every file: 22 records, 448 bytes). It returns false for a null record; otherwise five `readU32`, in member order:

| Field | Offset in `cIncreaseParam2` |
| --- | --- |
| `mLv` | 0x8 |
| `mAtk` | 0xc |
| `mDef` | 0x10 |
| `mMAtk` | 0x14 |
| `mMDef` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The base stats the gains add to are in [rJobBaseParam](rJobBaseParam.md), in the same folder.

## Sample values

`nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2` (448 bytes): 22 records of `cIncreaseParam2` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mLv` | `mAtk` | `mDef` | `mMAtk` | `mMDef` |
| --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 |
| 9 | 40 | 30 | 20 | 20 |
| 19 | 80 | 70 | 40 | 30 |
| 29 | 120 | 110 | 60 | 40 |
| 39 | 160 | 150 | 80 | 50 |

ddon-extractor's JSON agrees on all 110 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 9 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 9 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2` | 448 | `base/obj/pl/pl000000/param/jobleveluptbl` |
| `nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/job07.jlt2` | 448 | `base/obj/pl/pl000000/param/jobleveluptbl` |
| `base.arc:obj\pl\pl000000\param\jobleveluptbl\job02` | 152 packed, 448 unpacked | `.` |
