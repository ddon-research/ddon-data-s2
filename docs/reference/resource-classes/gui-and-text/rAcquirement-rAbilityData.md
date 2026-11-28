---
status: reconstructed
---

# rAcquirement::rAbilityData

The augments (abilities) the menus list: per ability its id, name and description message indexes, icon, cost, sort order and whether pawns may not use it *(inferred from the members and the file name `ability_data`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.abd` |
| Version | 3: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 3 in the one file |
| DTI id | `0x67c828fe` |
| Base chain | `rAcquirement::rAbilityData : rTbl2<rAcquirement::cAbilityData> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAcquirement.h` |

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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (452), then the records. `loadData` (0x63e040) reads each `cAbilityData` with `nDDOIO::readData`, member by member: `mId`, `mMsgNameIndex`, `mMsgExpIndex`, `mIconId`, `mCost`, `mSortNo` (`u16` each, 0x8 to 0x12) and `mIsPawnDisable` (0x14, `bool`). The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

Part of the [rAcquirement](rAcquirement.md) namespace.

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/skill_ability/ability_data.abd` | 5,884 | `ui/gui_cmn/ui/00_param/skill_ability` |
| `ui/gui_cmn.arc:ui\00_param\skill_ability\ability_data` | 2,928 packed, 5,884 unpacked | `ui` |
