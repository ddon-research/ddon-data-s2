---
status: reconstructed
---

# rGUIIconInfo

The button icons text can embed: a list of icon names, each with the character code that stands for it, one file per controller set (`ddobtn`, `ddobtn_pc`) *(inferred from the layout and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.gii` |
| Version | 0x10000 (65,536, `VERSION`): `u32` at 0x4 after the magic `GII\0` (0x494947); the same in 3 of 3 files |
| DTI id | `0x07f768af` |
| Base chain | `rGUIIconInfo : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/XFramework/rGUIIconInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 3 loose; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 3 of 3 |
| Save | own 3 of 3 |
| Status | whole |

## Inner workings

`rGUIIconInfo::load` (0x1377a30, a recorded body) reads the magic, `mVersion` and the icon count. With no icons it allocates one empty `nGUI::ICON_INFO` as the terminator. Otherwise it allocates count + 1 `ICON_INFO` entries in `mpIconInfo`, reads count `u32` codes, then the size of the name buffer and the buffer (`mpNameBuffer`, the names one after the other, each zero-terminated), and points each entry's `iconName` into it; the last entry stays empty.

`rGUIIconInfo::save` (0x1377d20) writes the magic, the version, the count, each code, the name buffer's size and the buffer.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 3 loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_font/ddobtn.gii` | 1,442 | `ui/gui_cmn/ui/00_font` |
| `nativePC/rom/ui/gui_cmn/ui/00_font/ddobtn_pc.gii` | 1,074 | `ui/gui_cmn/ui/00_font` |
| `launcher/ui/l_gui_cmn.arc:ui\00_font\ddobtn` | 576 packed, 1,295 unpacked | `launcher/ui` |
