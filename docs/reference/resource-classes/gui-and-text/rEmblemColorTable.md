---
status: reconstructed
---

# rEmblemColorTable

The colours a clan emblem may use: one RGBA colour per row *(inferred from the member and the file name `emblemColorTable` in `ui/02_clan`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ect` |
| Version | 3: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 3 in the one file |
| DTI id | `0x05092448` |
| Base chain | `rEmblemColorTable : rTbl2<cEmblemColorTable> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmblemColorTable.h` |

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

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (32), then the records. `loadData` (0x65cc30) reads four `s32` values, red, green, blue and alpha, and packs them into one word, `mColor.rgba`: red in the low byte, then green, blue, and alpha in the high byte. So each record is 16 bytes on disk and 4 in memory. The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/ui/menu_cmn/ui/02_clan/emblemColorTable.ect` (520 bytes): 32 records of `cEmblemColorTable` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mColorNo` |
| --- |
| 0 |
| 0 |
| 0 |
| 0 |
| 0 |

1 member the dump does not print and the extractor does not name is left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/menu_cmn/ui/02_clan/emblemColorTable.ect` | 520 | `ui/menu_cmn/ui/02_clan` |
| `ui/menu_cmn.arc:ui\02_clan\emblemColorTable` | 208 packed, 520 unpacked | `ui` |
