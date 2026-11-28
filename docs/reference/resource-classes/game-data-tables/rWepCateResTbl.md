---
status: reconstructed
---

# rWepCateResTbl

Resources shared by a weapon category: each record gives a category, an archive tag, an effect provider and a sound request *(the purpose is inferred from the member names; the 14 records suggest one per weapon category)*. The per-weapon resources are [rWeaponResTable](rWeaponResTable.md)'s.

## At a glance

| | |
| --- | --- |
| Extension | `.wcrt` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cWepCateResTbl::DATA_VERSION`) |
| DTI id | `0x410aa0f7` |
| Base chain | `rWepCateResTbl : rTbl2<cWepCateResTbl> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWepCateResTbl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 2 of 2 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 2 of 2 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cWepCateResTbl>::load` (0x1abc220), the default `loadCore` (0x1abc330), then `rWepCateResTbl::loadData` (0x718920, a recorded body) per record, which reads each field with `nDDOIO::readData` at its DWARF width in member order (`wepCateResTbl.wcrt`: 14 records, 386 bytes). A record is 20 bytes plus its archive tag:

| Field | On disk | Offset in `cWepCateResTbl` |
| --- | --- | --- |
| `mCategory` | `u32` | 0x8 |
| `mArcTag` | `MtString`: a zero-terminated string, read by `MtDataReader::readString` into a 256-byte buffer | 0x18 |
| `mpEffRes` | `cResPath<rEffectProvider>`, one `u64` (`cResPathBase::mId`) | 0x20 |
| `mpSndRes` | `cResPath<rSoundRequest>`, one `u64` | 0x28 |

`mComment` (`MtString`, 0x10) is not in the file. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_select/etc/wepCateResTbl.wcrt` (386 bytes): 14 records of `cWepCateResTbl` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mCategory` | `mArcTag` † |
| --- | --- |
| 1 | "wep300" |
| 2 | "wep301" |
| 3 | "wep302" |
| 4 | "wep303" |
| 5 | "wep304" |

† ddon-extractor's value: the dump does not print this member's type. 3 members the dump does not print and the extractor does not name are left out. ddon-extractor's JSON agrees on all 14 values compared.

## References

The resource paths are DTI ids inside both files:

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rEffectProvider](../effect/rEffectProvider.md) | DTI in files: 6 hits |
| loads or holds | [rSoundRequest](../sound/rSoundRequest.md) | DTI in files: 6 hits |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/etc/wepCateResTbl.wcrt` | 386 | `character_edit_select/etc` |
| `nativePC/rom/wep_res_table/etc/wepCateResTbl.wcrt` | 386 | `wep_res_table/etc` |
| `wep_res_table.arc:etc\wepCateResTbl` | 248 packed, 386 unpacked | rom root |
