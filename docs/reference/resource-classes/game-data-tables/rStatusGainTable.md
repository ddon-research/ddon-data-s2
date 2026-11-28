---
status: reconstructed
---

# rStatusGainTable

Stat gains bought with dogma: each record gives the dogma needed and the amount a status rises by, one file per status (ability, HP, lost timer and one more) *(the purpose is inferred from the member and file names, `ability_gain_table`, `hp_gain_table`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sg_tbl` |
| Version | `u32` at 0x0 = 257 (`getDataVersion()`; `cStatusGain::DATA_VERSION` is a `u16` 257) |
| DTI id | `0x3a2f1717` |
| Base chain | `rStatusGainTable : rTbl2<cStatusGain> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStatusGainTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 4 loose files; 4 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 4 of 4 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 4 of 4 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cStatusGain>::load` (0x1ab4030), the default `loadCore` (0x1ab4140), then `rStatusGainTable::loadData` (0x708720) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 8 bytes on disk (`hp_gain_table.sg_tbl`: 10 records, 88 bytes; `ability_gain_table.sg_tbl`: 5 records, 48 bytes):

| Field | Type | Offset in `cStatusGain` |
| --- | --- | --- |
| `mRequiedDogma` | `u32` | 0x8 |
| `mUpStatusValue` | `u32` | 0xc |

`mRequiedDogma` is DWARF's spelling. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/base/obj/pl/pl000000/param/etc/ability_gain_table.sg_tbl` (48 bytes): 5 records of `cStatusGain` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mRequiedDogma` | `mUpStatusValue` |
| --- | --- |
| 10 | 1 |
| 20 | 1 |
| 50 | 1 |
| 100 | 1 |
| 250 | 1 |

ddon-extractor's JSON agrees on all 5 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 4 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 4 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/ability_gain_table.sg_tbl` | 48 | `base/obj/pl/pl000000/param/etc` |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/hp_gain_table.sg_tbl` | 88 | `base/obj/pl/pl000000/param/etc` |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/lostTimer_gain_table.sg_tbl` | 88 | `base/obj/pl/pl000000/param/etc` |
| `base.arc:obj\pl\pl000000\param\etc\ability_gain_table` | 32 packed, 48 unpacked | rom root |
