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

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/achievement.acv` | 18,460 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\achievement` | 6,776 packed, 18,460 unpacked | `ui` |
