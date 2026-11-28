---
status: reconstructed
---

# rDmLvPawnAdjParam

The damage formula's level adjustment for pawns: per level key, a base rate and a weapon rate *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdl_pawn` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDmLvPawnAdjParam::DATA_VERSION`) |
| DTI id | `0x0e17edeb` |
| Base chain | `rDmLvPawnAdjParam : rTbl2<cDmLvPawnAdjParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmLvPawnAdjParam>::load` (0x1a79070), the default `loadCore` (0x1a79180), then `rDmLvPawnAdjParam::loadData` (0x64cd70) per record, 12 bytes on disk (the sample: 80 records, 968 bytes):

| Field | Type | Offset in `cDmLvPawnAdjParam` |
| --- | --- | --- |
| `mKeyLv` | `u32` | 0x8 |
| `mLvAdjRateBase` | `f32` | 0xc |
| `mLvAdjRateWep` | `f32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. Its record differs from [rCalcDamageLvAdj](rCalcDamageLvAdj.md)'s, whose extension it extends.

## Sample values

`nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn` (968 bytes): 80 records of `cDmLvPawnAdjParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mKeyLv` | `mLvAdjRateBase` | `mLvAdjRateWep` |
| --- | --- | --- |
| 1 | 10 | 10 |
| 2 | 9 | 9 |
| 3 | 8 | 8 |
| 4 | 7 | 7 |
| 5 | 6 | 6 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmLvPawnAdj.cdl_pawn` | 968 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\dmLvPawnAdj` | 232 packed, 968 unpacked | rom root |
