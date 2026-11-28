---
status: reconstructed
---

# rKeyConfigTextTable

The rows of the key configuration screen: per key assignment its id, the message that describes it, its sort order and the message of its group *(inferred from the members and the file name `KeyConfigTextTable`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.kctt` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in the one file |
| DTI id | `0x48dd2e14` |
| Base chain | `rKeyConfigTextTable : rTbl2<nKeyConfigTextTable::cKeyText> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rKeyConfigTextTable.h` |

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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (79), then the records. `loadData` (0x690df0) reads four `u32` values into each `cKeyText`: `mKeyCustom`, `mDetailMsgId`, `mSortNo`, `mGroupMsgId`. The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt` (1,272 bytes): 79 records of `nKeyConfigTextTable::cKeyText` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mKeyCustom` | `mDetailMsgId` | `mSortNo` | `mGroupMsgId` | `mSerialNumber` | `mCustomSortNo` |
| --- | --- | --- | --- | --- | --- |
| 28 | 0 | 1000 | 0 | 0 | 0 |
| 29 | 1 | 1001 | 0 | 0 | 0 |
| 30 | 2 | 1002 | 0 | 0 | 0 |
| 31 | 3 | 1003 | 0 | 0 | 0 |
| 32 | 4 | 1040 | 0 | 0 | 0 |

ddon-extractor's JSON agrees on all 316 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIKeyConfig/ui/00_param/KeyConfigTextTable.kctt` | 1,272 | `ui/uGUIKeyConfig/ui/00_param` |
| `ui/uGUIKeyConfig.arc:ui\00_param\KeyConfigTextTable` | 512 packed, 1,272 unpacked | `ui` |
