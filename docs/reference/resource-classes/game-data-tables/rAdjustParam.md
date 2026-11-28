---
status: reconstructed
---

# rAdjustParam

A list of single `f32` adjustment factors for the player character, one file per body type or job (`hm_com.ajp`) *(inferred from the names and the one-field record)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ajp` |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`, `cAdjustParam::DATA_VERSION`) |
| DTI id | `0x4046f1e1` |
| Base chain | `rAdjustParam : rTbl2<cAdjustParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAdjustParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 98 loose files; 98 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent (no `save` of its own) |
| Load | 98 of 98 files (all-roots run t649) |
| Save | own 0; derived 98 of 98 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cAdjustParam>::load` (0x1a70f70) checks the version, the default `loadCore` (0x1a71080) reads the record count, then `rAdjustParam::loadData` (0x63e5e0) reads each record:

| Field | Type | Offset in `cAdjustParam` |
| --- | --- | --- |
| `mParam` | `f32` | 0x8 |

The class has no `save`; the reconstruction writes the same layout back by inverting `loadData` (the derived save).

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp` (696 bytes): 172 records of `cAdjustParam` (16 bytes each), the first 5 shown. Decoded by the reconstruction's own load (the harness's field dump, golden t663), at DWARF's offsets and widths.

| `mParam` |
| --- |
| -2.205 |
| 22.5 |
| 0.11 |
| 90 |
| 500 |

ddon-extractor's JSON for the file agrees on all 172 scalar values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 98 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 10 hits in 6 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 13 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row: a `u32` version compared with `getDataVersion()` in `rTbl2<T>::loadRoot`, a `u32` record count, then the records, each read field by field by `loadData`. MT's own format, the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp` | 696 | `Human/obj/pl/pl000000/param/adjustparam` |
| `nativePC/rom/job04_cs04/obj/pl/pl000000/param/arcdummy/dummy.ajp` | 12 | `job04_cs04/obj/pl/pl000000/param/arcdummy` |
| `Human.arc:obj\pl\pl000000\param\adjustparam\hm_com` | 376 packed, 696 unpacked | rom root |
