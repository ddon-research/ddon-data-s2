---
status: reconstructed
---

# rAchievementHeader

The achievement totals the Arisen card shows: a short list of counts *(inferred from the one member and the file name `AchievementTotalInfo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ach` |
| Version | 3: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 3 in 2 of 2 files |
| DTI id | `0x7f92d75b` |
| Base chain | `rAchievementHeader : rTbl2<cAchievementHeaderData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAchievement.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 2 of 2 |
| Save | own 0; derived 2 of 2 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (5 in both files), then the records. `loadData` (0x63d4e0) reads one `u32` per record into `cAchievementHeaderData::mNum` (0x8). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach` (28 bytes): 5 records of `cAchievementHeaderData` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mNum` |
| --- |
| 45 |
| 280 |
| 98 |
| 70 |
| 35 |

ddon-extractor's JSON agrees on all 5 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 2 loaded by the harness |

The achievements themselves are in [rAchievement](rAchievement.md).

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach` | 28 | `ui/uGUIArisenCard/ui/00_param` |
| `nativePC/rom/ui/uGUIArisenCardPop/ui/00_param/AchievementTotalInfo.ach` | 28 | `ui/uGUIArisenCardPop/ui/00_param` |
| `ui/uGUIArisenCard.arc:ui\00_param\AchievementTotalInfo` | 32 packed, 28 unpacked | `ui` |
