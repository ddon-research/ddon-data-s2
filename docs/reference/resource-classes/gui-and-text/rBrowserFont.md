---
status: reconstructed
---

# rBrowserFont

A font for the launcher's built-in browser: a fixed header and one block of font data, about 2 MB, kept as it is *(inferred from the layout and the folder `launcher/ui/l_uGUITitle/etc/browser`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.bft` |
| Version | 0x20140000 (`DATA_VERSION`, 538,181,632): `u32` at 0x0; the same in 2 of 2 files |
| DTI id | `0x42c59a8c` |
| Base chain | `rBrowserFont : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rBrowserFont.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line, but it writes nothing |
| Load | 2 of 2 |
| Save | own 0; derived 2 of 2 |
| Status | whole |

## Inner workings

`rBrowserFont::load` (0x648d90) clears the resource, reads the version word (anything but 0x20140000 returns false), then `mFontSize` (`u32`, 2,097,152 in both files), allocates that many bytes (16-byte aligned) as `mpFontData` and reads the block into it. `rBrowserFont::save` (0x648e60) only returns true, so the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 2 loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/launcher/ui/l_uGUITitle/etc/browser/fontjpn00.bft` | 2,097,160 | `launcher/ui/l_uGUITitle/etc/browser` |
| `nativePC/rom/launcher/ui/l_uGUITitle/etc/browser/fontjpn01.bft` | 2,097,160 | `launcher/ui/l_uGUITitle/etc/browser` |
| `launcher/ui/l_uGUITitle.arc:etc\browser\fontjpn01` | 836,656 packed, 2,097,160 unpacked | `launcher/ui` |
