---
status: reconstructed
---

# rTbl2ChatMacro

The chat macros: per macro its text, the chat command it runs and its help message. The shipped file is empty (no rows) *(inferred from the members and the file name `chat_macro`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tcm` |
| Version | 256: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 256 in the one file |
| DTI id | `0x6ed89a4a` |
| Base chain | `rTbl2ChatMacro : rTbl2<cTbl2ChatMacro> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTbl2ChatMacro.h` |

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

A default [rTbl2](../../formats/rtbl2.md) table: version and record count; the one file is 8 bytes with a count of 0. `loadData` (0x709210, a recorded body) reads each `cTbl2ChatMacro`: a string of up to 63 characters into a 64-byte buffer, copied into `mMacro` (`MtString`), then `mCmdId` and `mHelpMsgId` (`u32`). The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/gui_cmn/ui/00_param/chat_macro.tcm` (8 bytes): 0 records of `cTbl2ChatMacro` (24 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

The file holds no record.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/chat_macro.tcm` | 8 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\chat_macro` | 16 packed, 8 unpacked | `ui` |
