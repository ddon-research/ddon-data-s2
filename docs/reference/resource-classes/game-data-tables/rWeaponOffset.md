---
status: reconstructed
---

# rWeaponOffset

Where the player's weapons attach: each record gives a constraint type, then for four poses (normal, held, damaged and special) a joint, a rotation, an offset and a fat (body-size) value *(the purpose is inferred from the member names and the files, `primary`, `secondary` and `other` under `param/weapon_offset`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wpn_ofs` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cWeaponOffset::DATA_VERSION`) |
| DTI id | `0x30e3be3a` |
| Base chain | `rWeaponOffset : rTbl2<cWeaponOffset> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWeaponOffset.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649) |
| Save | own 0; derived 3 of 3 round trips |
| Status | whole |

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

`nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs` (1,988 bytes): 15 records of `cWeaponOffset` (208 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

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

The first 8 of 17 members. † ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 135 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 3 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs` | 1,988 | `Human/obj/pl/pl000000/param/weapon_offset` |
| `nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/secondary.wpn_ofs` | 1,988 | `Human/obj/pl/pl000000/param/weapon_offset` |
| `nativePC/rom/Human/obj/pl/pl000000/param/weapon_offset/other.wpn_ofs` | 1,592 | `Human/obj/pl/pl000000/param/weapon_offset` |
| `Human.arc:obj\pl\pl000000\param\weapon_offset\primary` | 336 packed, 1,988 unpacked | rom root |
