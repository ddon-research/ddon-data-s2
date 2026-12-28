---
status: reconstructed
---

# rWeaponResTable

The catalogue of weapon resources: each record gives a tag, an archive tag, a sex, and the resources a weapon is built from: two models, a deform weight map, an effect provider, a sound request and two model montages *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the resources it names)*. Weapon categories' shared effects and sounds are [rWepCateResTbl](rWepCateResTbl.md)'s.

## At a glance

| | |
| --- | --- |
| Extension | `.wrt` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`, `cWeaponResTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x1c8557a3` |
| [Base chain](../../glossary.md#base-chain) | `rWeaponResTable : rTbl2<cWeaponResTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeaponResTable.h`](/recompilation/src/DD_ONLINE/prog/rWeaponResTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cWeaponResTable>::load` (0x1ab8dc0), the default `loadCore` (0x1ab8ed0), then `rWeaponResTable::loadData` (0x7128b0, a [recorded body](../../glossary.md#recorded-body)) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width (`wepResTable.wrt`: 1,953 records, 147,478 bytes). A record is 64 bytes plus its archive tag:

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

`nativePC/rom/character_edit_select/etc/wepResTable.wrt` (147,478 bytes): 1953 records of `cWeaponResTable` (96 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mResVer` | `mIsCheck` | `mMTag` | `mArcTag` † | `mSex` |
| --- | --- | --- | --- | --- |
| 256 | false | 0 | "" | 0 |
| 256 | false | 1 | "aa200000_00" | 1 |
| 256 | false | 1 | "aa200000_01" | 2 |
| 256 | false | 2 | "aa200002_00" | 1 |
| 256 | false | 2 | "aa200002_01" | 2 |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. 8 members the dump does not print and the extractor does not name are left out. ddon-extractor's JSON agrees on all 3,906 values compared.

## Data model

The weapons' resources: each [`cWeaponResTable`](../../data-classes/shared/cWeaponResTable.md) record (a shared class, also [rEquipPartsInfo](../game-data-other/rEquipPartsInfo.md)'s) is a weapon model tag with its archive tag (`aa200000_00`), sex and the models, weight map, effects, sounds and montages it is built from. `cpEquip::changeWeapon` matches a model's resource id against `mpModelRes`, and `uWeapon::getNpcItemArcTag` turns `mArcTag` into an archive tag id. Categories' shared resources are [rWepCateResTbl](rWepCateResTbl.md)'s.

<!-- data-model:generated begin -->
The classes `rWeaponResTable` holds its data in: 2 types with 13 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeaponResTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWeaponResTable`](../../data-classes/shared/cWeaponResTable.md) | The 1,953 weapon resource records per file. | `MtObject` | 13 |
| `rWeaponResTable::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rWeaponResTable`

No data members.

### Nested types

#### `rWeaponResTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cWeaponResTable` | 13 | 96 | [`cWeaponResTable`](../../data-classes/shared/cWeaponResTable.md) |

### Other resources it names

- [`rDDOModelMontage`](../model-and-mesh/rDDOModelMontage.md)
- [`rDeformWeightMap`](../model-and-mesh/rDeformWeightMap.md)
- [`rEffectProvider`](../effect/rEffectProvider.md)
- [`rModel`](../model-and-mesh/rModel.md)
- [`rSoundRequest`](../sound/rSoundRequest.md)

### Readers

- `cPlayerLoadManager::createProtectorEx` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::createWeaponEx` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::getWeaponArcTagEx` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::setProtectorSeType` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cpEquip::changeArmor` (`recompilation/src/DD_ONLINE/prog/cpEquip.cpp`)
- `cpEquip::changeWeapon` (`recompilation/src/DD_ONLINE/prog/cpEquip.cpp`)
- `rTbl2<cWeaponResTable>::deleteData` (`recompilation/src/DD_ONLINE/prog/rWeaponResTable.cpp`)
- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sGame::createWepArcParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::createWepResIndex` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getWepResData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getWepResTable` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sSoundExt::getSndWepResource` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeaponResTable`, which the export leaves out
- `uArmor::createArmorModel` (`recompilation/src/DD_ONLINE/prog/uArmor.cpp`)
- `uArmor::createArmorModelHumanEnemy` (`recompilation/src/DD_ONLINE/prog/uArmor.cpp`)
- `uDDOActorModelPl::createGunUnit` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::initWeapon` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uMockUpModel::requestLoadEquipCore` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uWeapon::createWeaponModel` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)
- `uWeapon::createWeaponModelCore` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)
- `uWeapon::getNpcItemArcTag` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 3,906 records of `cWeaponResTable` in 2 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 7,812 values compared in 2 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 3,906 | 1,953 | 1,953 | 1,953 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/etc/*.wrt` | 1 | 1,953 |
| `nativePC/rom/wep_res_table/etc/*.wrt` | 1 | 1,953 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mResVer` | 0x8 | 3,906 | 1 | `256` | `256` | `256` (3,906) |
| `mIsCheck` | 0xa | 3,906 | 1 |  |  | `false` (3,906) |
| `mMTag` | 0xc | 3,906 | 1,367 | `0` | `1394` | `1` (4), `10` (4), `100` (4) |
| `mSex` | 0x20 | 3,906 | 3 | `0` | `2` | `0` (1,488), `1` (1,212), `2` (1,206) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_select/etc/wepResTable.wrt`.

<!-- data-model:statistics end -->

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
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/etc/wepResTable.wrt` | 147,478 | `character_edit_select/etc` |
| `nativePC/rom/wep_res_table/etc/wepResTable.wrt` | 147,478 | `wep_res_table/etc` |
| `wep_res_table.arc:etc\wepResTable` | 28,632 packed, 147,478 unpacked | rom root |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/etc/wepResTable.wrt.json`](/client/02030004-v2/character_edit_select/etc/wepResTable.wrt.json).
