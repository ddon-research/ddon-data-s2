---
status: reconstructed
---

# rWeaponOffset

Where the player's weapons attach: each record gives a constraint type, then for four poses (normal, held, damaged and special) a joint, a rotation, an offset and a fat (body-size) value *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the files, `primary`, `secondary` and `other` under `param/weapon_offset`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wpn_ofs` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cWeaponOffset::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x30e3be3a` |
| [Base chain](../../glossary.md#base-chain) | `rWeaponOffset : rTbl2<cWeaponOffset> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rWeaponOffset.h`](/recompilation/src/DD_ONLINE/prog/rWeaponOffset.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cWeaponOffset>::load` (0x1ab8660), the default `loadCore` (0x1ab8770), then `rWeaponOffset::loadData` (0x7121c0) per record, in member order, 132 bytes on disk (`primary.wpn_ofs`: 15 records, 1,988 bytes; `other.wpn_ofs`: 12 records, 1,592 bytes):

| Field | On disk | Offset in `cWeaponOffset` |
| --- | --- | --- |
| `mConstType` | `u32` | 0x8 |
| `mJntNo`, `mRot`, `mOfs`, `mFat` | `s32`, `MtVector3` (`readV3`), `MtVector3`, `f32` | 0xc, 0x10, 0x20, 0x30 |
| `mJntNoHold`, `mRotHold`, `mOfsHold`, `mFatHold` | the same | 0x34, 0x40, 0x50, 0x60 |
| `mJntNoDamage`, `mRotDamage`, `mOfsDamage`, `mFatDamage` | the same | 0x64, 0x70, 0x80, 0x90 |
| `mJntNoSpecial`, `mRotSpecial`, `mOfsSpecial`, `mFatSpecial` | the same | 0x94, 0xa0, 0xb0, 0xc0 |

The vectors are 12 bytes each on disk. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs` (1,988 bytes): 15 records of `cWeaponOffset` (208 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mConstType` | 0 | 0 | 0 | 0 | 0 |
| `mJntNo` | 0 | 13 | 11 | 2 | 2 |
| `mRot` † | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 122, Z: -77} | {X: 0, Y: -30, Z: -10} | {X: 72, Y: 180, Z: 22} | {X: -84, Y: -5, Z: 19} |
| `mOfs` † | {X: 0, Y: 0, Z: 0} | {X: 22, Y: -4.3, Z: 5.4} | {X: 13, Y: 0, Z: 0} | {X: -18, Y: 52, Z: -11} | {X: 4, Y: -1, Z: -20} |
| `mFat` | 1 | 0.5 | 1 | 1 | 1 |
| `mJntNoHold` | 0 | 150 | 11 | 152 | 151 |
| `mRotHold` † | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | {X: -30, Y: 20, Z: -20} | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} |
| `mOfsHold` † | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} | {X: 20, Y: 0, Z: 0.5} | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} |

The first 8 of 17 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 135 values compared.

## Data model

Where the player's weapons attach: [`cWeaponOffset`](../../data-classes/game-data-tables/cWeaponOffset.md) records of a joint, rotation, offset and body-fat value for four poses (normal, held, damaged, special), for primary, secondary and other weapons.

<!-- data-model:generated begin -->
The classes `rWeaponOffset` holds its data in: 2 types with 17 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rWeaponOffset.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cWeaponOffset`](../../data-classes/game-data-tables/cWeaponOffset.md) | The attach points of the primary, secondary and other weapons. | `MtObject` | 17 |
| `rWeaponOffset::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rWeaponOffset`

No data members.

### Nested types

#### `rWeaponOffset::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cWeaponOffset` | 17 | 208 | [`cWeaponOffset`](../../data-classes/game-data-tables/cWeaponOffset.md) |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeaponOffset`, which the export leaves out
- `uWeapon::createWeaponModelCore` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 42 records of `cWeaponOffset` in 3 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 378 values compared in 3 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 42 | 12 | 15 | 15 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl#/param/weapon_offset/*.wpn_ofs` | 3 | 42 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mConstType` | 0x8 | 42 | 2 | `0` | `1` | `0` (41), `1` (1) |
| `mJntNo` | 0xc | 42 | 9 | `0` | `152` | `0` (16), `2` (9), `13` (5) |
| `mFat` | 0x30 | 42 | 2 | `0.5` | `1` | `1` (37), `0.5` (5) |
| `mJntNoHold` | 0x34 | 42 | 9 | `0` | `152` | `0` (16), `150` (8), `151` (5) |
| `mFatHold` | 0x60 | 42 | 2 | `0.5` | `1` | `1` (41), `0.5` (1) |
| `mJntNoDamage` | 0x64 | 42 | 9 | `0` | `152` | `0` (16), `8` (12), `12` (5) |
| `mFatDamage` | 0x90 | 42 | 2 | `0.5` | `1` | `1` (41), `0.5` (1) |
| `mJntNoSpecial` | 0x94 | 42 | 7 | `0` | `152` | `0` (26), `150` (5), `8` (5) |
| `mFatSpecial` | 0xc0 | 42 | 2 | `0.5` | `1` | `1` (41), `0.5` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs` | 1,988 | `Human/obj/pl/pl000000/param/weapon_offset` |
| `nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/secondary.wpn_ofs` | 1,988 | `Human/obj/pl/pl000000/param/weapon_offset` |
| `nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/other.wpn_ofs` | 1,592 | `Human/obj/pl/pl000000/param/weapon_offset` |
| `Human.arc:obj\pl\pl000000\param\weapon_offset\primary` | 336 packed, 1,988 unpacked | rom root |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs.json).
