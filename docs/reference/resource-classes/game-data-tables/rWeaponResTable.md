---
status: reconstructed
---

# rWeaponResTable

The catalogue of weapon resources: each record gives a tag, an archive tag, a sex, and the resources a weapon is built from: two models, a deform weight map, an effect provider, a sound request and two model montages *(the purpose is inferred from the member names and the resources it names)*. Weapon categories' shared effects and sounds are [rWepCateResTbl](rWepCateResTbl.md)'s.

## At a glance

| | |
| --- | --- |
| Extension | `.wrt` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`, `cWeaponResTable::DATA_VERSION`) |
| DTI id | `0x1c8557a3` |
| Base chain | `rWeaponResTable : rTbl2<cWeaponResTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWeaponResTable.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cWeaponResTable>::load` (0x1ab8dc0), the default `loadCore` (0x1ab8ed0), then `rWeaponResTable::loadData` (0x7128b0, a recorded body) per record, which reads each field with `nDDOIO::readData` at its DWARF width (`wepResTable.wrt`: 1,953 records, 147,478 bytes). A record is 64 bytes plus its archive tag:

| Order | Field | On disk | Offset in `cWeaponResTable` |
| --- | --- | --- | --- |
| 1 | `mMTag` | `u32` | 0xc |
| 2 | `mArcTag` | `MtString`: a zero-terminated string, read by `MtDataReader::readString` into a 256-byte buffer | 0x18 |
| 3 | `mSex` | `u32` | 0x20 |
| 4 | `mpModelRes`, `mpModelRes2` | `cResPath<rModel>`, one `u64` each (`cResPathBase::mId`) | 0x28, 0x30 |
| 5 | `mpDeformWeightMapRes` | `cResPath<rDeformWeightMap>` | 0x38 |
| 6 | `mpEffRes` | `cResPath<rEffectProvider>` | 0x40 |
| 7 | `mpSndRes` | `cResPath<rSoundRequest>` | 0x48 |
| 8 | `mpMontageRes`, `mpMontageRes2` | `cResPath<rDDOModelMontage>` | 0x50, 0x58 |

`mResVer` (`u16`, 0x8), `mIsCheck` (`bool`, 0xa) and `mComment` (`MtString`, 0x10) are not in the file. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_select/etc/wepResTable.wrt` (147,478 bytes): 1953 records of `cWeaponResTable` (96 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mResVer` | `mIsCheck` | `mMTag` | `mArcTag` † | `mSex` |
| --- | --- | --- | --- | --- |
| 256 | false | 0 | "" | 0 |
| 256 | false | 1 | "aa200000_00" | 1 |
| 256 | false | 1 | "aa200000_01" | 2 |
| 256 | false | 2 | "aa200002_00" | 1 |
| 256 | false | 2 | "aa200002_01" | 2 |

† ddon-extractor's value: the dump does not print this member's type. 8 members the dump does not print and the extractor does not name are left out. ddon-extractor's JSON agrees on all 3,906 values compared.

## References

```mermaid
--8<-- "diagrams/classes-weaponrestable.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

The resource paths are DTI ids inside both files:

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rModel](../model-and-mesh/rModel.md) | DTI in files: 606 hits |
| loads or holds | [rDDOModelMontage](../model-and-mesh/rDDOModelMontage.md) | DTI in files: 566 hits |
| loads or holds | [rDeformWeightMap](../model-and-mesh/rDeformWeightMap.md) | DTI in files: 74 hits |
| loads or holds | [rSoundRequest](../sound/rSoundRequest.md) | DTI in files: 12 hits |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/etc/wepResTable.wrt` | 147,478 | `character_edit_select/etc` |
| `nativePC/rom/wep_res_table/etc/wepResTable.wrt` | 147,478 | `wep_res_table/etc` |
| `wep_res_table.arc:etc\wepResTable` | 28,632 packed, 147,478 unpacked | rom root |
