---
status: reconstructed
---

# rAcquirement::rAbilityData

The augments (abilities) the menus list: per ability its id, name and description message indexes, icon, cost, sort order and whether pawns may not use it *([inferred](../../glossary.md#inferred) from the members and the file name `ability_data`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.abd` |
| Version | 3: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 3 in the one file |
| [DTI](../../glossary.md#dti) id | `0x67c828fe` |
| Base chain | `rAcquirement::rAbilityData : rTbl2<rAcquirement::cAbilityData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAcquirement.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (452), then the records. `loadData` (0x63e040) reads each `cAbilityData` with `nDDOIO::readData`, member by member: `mId`, `mMsgNameIndex`, `mMsgExpIndex`, `mIconId`, `mCost`, `mSortNo` (`u16` each, 0x8 to 0x12) and `mIsPawnDisable` (0x14, `bool`). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/00_param/skill_ability/ability_data.abd` (5,884 bytes): 452 records of `rAcquirement::cAbilityData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mId` | `mMsgNameIndex` | `mMsgExpIndex` | `mIconId` | `mCost` | `mSortNo` | `mIsPawnDisable` |
| --- | --- | --- | --- | --- | --- | --- |
| 27 | 0 | 0 | 0 | 4 | 0 | false |
| 62 | 1 | 1 | 4 | 3 | 0 | false |
| 82 | 2 | 2 | 0 | 4 | 0 | false |
| 111 | 3 | 3 | 5 | 5 | 0 | false |
| 126 | 4 | 4 | 2 | 2 | 0 | false |

ddon-extractor's JSON agrees on all 3,164 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

Part of the [rAcquirement](rAcquirement.md) namespace.

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/skill_ability/ability_data.abd` | 5,884 | `ui/gui_cmn/ui/00_param/skill_ability` |
| `ui/gui_cmn.arc:ui\00_param\skill_ability\ability_data` | 2,928 packed, 5,884 unpacked | `ui` |
