---
status: reconstructed
---

# rWepCateResTbl

Resources shared by a weapon category: each record gives a category, an archive tag, an effect provider and a sound request *(the purpose is [inferred](../../glossary.md#inferred) from the member names; the 14 records suggest one per weapon category)*. The per-weapon resources are [rWeaponResTable](rWeaponResTable.md)'s.

## At a glance

| | |
| --- | --- |
| Extension | `.wcrt` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cWepCateResTbl::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x410aa0f7` |
| [Base chain](../../glossary.md#base-chain) | `rWepCateResTbl : rTbl2<cWepCateResTbl> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWepCateResTbl.h`](/recompilation/src/DD_ONLINE/prog/rWepCateResTbl.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cWepCateResTbl>::load` (0x1abc220), the default `loadCore` (0x1abc330), then `rWepCateResTbl::loadData` (0x718920, a [recorded body](../../glossary.md#recorded-body)) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width in member order (`wepCateResTbl.wcrt`: 14 records, 386 bytes). A record is 20 bytes plus its archive tag:

| Field | On disk | Offset in `cWepCateResTbl` |
| --- | --- | --- |
| `mCategory` | `u32` | 0x8 |
| `mArcTag` | `MtString`: a zero-terminated string, read by `MtDataReader::readString` into a 256-byte buffer | 0x18 |
| `mpEffRes` | `cResPath<rEffectProvider>`, one `u64` (`cResPathBase::mId`) | 0x20 |
| `mpSndRes` | `cResPath<rSoundRequest>`, one `u64` | 0x28 |

`mComment` (`MtString`, 0x10) is not in the file. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit_select/etc/wepCateResTbl.wcrt` (386 bytes): 14 records of `cWepCateResTbl` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mCategory` | `mArcTag` † |
| --- | --- |
| 1 | "wep300" |
| 2 | "wep301" |
| 3 | "wep302" |
| 4 | "wep303" |
| 5 | "wep304" |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. 3 members the dump does not print and the extractor does not name are left out. ddon-extractor's JSON agrees on all 14 values compared.

## Data model

What a weapon category shares: 14 [`cWepCateResTbl`](../../data-classes/game-data-tables/cWepCateResTbl.md) records, one per category (`SWORD`, `SHIELD`, `GREATSWORD`, `GREATSHIELD`, `ROD`, `DAGGER`, `BOW`, `MAGICK_GAUNTLET`, ...), with its archive tag (`wep300` to `wep313`), effect provider and sound request.

<!-- data-model:generated begin -->
The classes `rWepCateResTbl` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWepCateResTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWepCateResTbl`](../../data-classes/game-data-tables/cWepCateResTbl.md) | The 14 weapon categories. | `MtObject` | 5 |
| `rWepCateResTbl::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rWepCateResTbl`

No data members.

### Nested types

#### `rWepCateResTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cWepCateResTbl` | 5 | 48 | [`cWepCateResTbl`](../../data-classes/game-data-tables/cWepCateResTbl.md) |

### Other resources it names

- [`rEffectProvider`](../effect/rEffectProvider.md)
- [`rSoundRequest`](../sound/rSoundRequest.md)

### Readers

- `rTbl2<cWepCateResTbl>::deleteData` (`recompilation/src/DD_ONLINE/prog/rWepCateResTbl.cpp`)
- `sEffectExt::getEpvResourceFromWeaponCategory` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sGame::createWepArcParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getWepCateResData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sSoundExt::getSndWepCategoryResource` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWepCateResTbl`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 28 records of `cWepCateResTbl` in 2 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 28 values compared in 2 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 28 | 14 | 14 | 14 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/etc/*.wcrt` | 1 | 14 |
| `nativePC/rom/wep_res_table/etc/*.wcrt` | 1 | 14 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCategory` | 0x8 | 28 | 14 | `1` | `14` | `1` (2), `10` (2), `11` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_select/etc/wepCateResTbl.wcrt`.

<!-- data-model:statistics end -->

## References

The resource paths are DTI ids inside both files:

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rEffectProvider](../effect/rEffectProvider.md) | DTI in files: 6 hits |
| loads or holds | [rSoundRequest](../sound/rSoundRequest.md) | DTI in files: 6 hits |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/etc/wepCateResTbl.wcrt` | 386 | `character_edit_select/etc` |
| `nativePC/rom/wep_res_table/etc/wepCateResTbl.wcrt` | 386 | `wep_res_table/etc` |
| `wep_res_table.arc:etc\wepCateResTbl` | 248 packed, 386 unpacked | rom root |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/etc/wepCateResTbl.wcrt.json`](/client/02030004-v2/character_edit_select/etc/wepCateResTbl.wcrt.json).
