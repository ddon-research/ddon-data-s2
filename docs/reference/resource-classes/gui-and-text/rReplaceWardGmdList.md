---
status: reconstructed
---

# rReplaceWardGmdList

A list of message packages, one path per row; the file name `same_letter_list` suggests the packages that hold words to replace in text *(inferred from the class and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.repgmdlist` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in the one file |
| DTI id | `0x0c151dd8` |
| Base chain | `rReplaceWardGmdList : rTbl2<cReplaceWardGmdList> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rReplaceWardGmdList.h` |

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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (117), then the records. `loadData` (0x6b9c50) reads each record's `mGmdResPath` (`cResPath<rGUIMessage>`) with `nDDOIO::readData`: in the file, each path is stored with the [rGUIMessage](rGUIMessage.md) DTI id (the first at 0xc). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist` (944 bytes): 117 records of `cReplaceWardGmdList` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

Every member (1) is a type the dump does not print, and no extractor JSON names them: no value to show.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rGUIMessage](rGUIMessage.md) | member `mGmdResPath` (`cResPath<rGUIMessage>`); DTI in files: 117 in the one file |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

Paths are game paths without extension, backslash-separated, stored beside the DTI id that picks the class.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/same_letter_list.repgmdlist` | 944 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\same_letter_list` | 640 packed, 944 unpacked | `ui` |
