---
status: reconstructed
---

# rAchievement

The achievement list: per achievement its id, the count to reach, its message, its category and its trophy grade *(inferred from the members and the file name `achievement`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.acv` |
| Version | 2: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 2 in the one file |
| DTI id | `0x37336731` |
| Base chain | `rAchievement : rTbl2<cAchievementData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAchievement.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (1,318), then the records. `loadData` (0x63d440) reads each `cAchievementData`: `mID`, `mTargetNum`, `mMessageIndex` (`u32`, 0x8 to 0x10), `mCategory` and `mTrophy` (`u8`, 0x14 and 0x15). The class has no `save`; the round trip uses the reconstruction's derived save. The totals per category are in [rAchievementHeader](rAchievementHeader.md).

## Sample values

`nativePC/rom/ui/gui_cmn/ui/00_param/achievement.acv` (18,460 bytes): 1318 records of `cAchievementData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mID` | `mTargetNum` | `mMessageIndex` | `mCategory` | `mTrophy` |
| --- | --- | --- | --- | --- |
| 450 | 1 | 0 | 1 | 4 |
| 519 | 1 | 1 | 1 | 4 |
| 520 | 1 | 2 | 1 | 4 |
| 521 | 1 | 3 | 1 | 4 |
| 522 | 1 | 4 | 1 | 4 |

ddon-extractor's JSON agrees on all 6,590 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/achievement.acv` | 18,460 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\achievement` | 6,776 packed, 18,460 unpacked | `ui` |
