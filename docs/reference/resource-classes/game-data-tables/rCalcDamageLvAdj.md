---
status: reconstructed
---

# rCalcDamageLvAdj

The damage formula's level-difference adjustment: for each level difference `mLvDiff`, six adjustment factors *(inferred from the names; which six cases the array indexes is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdl` |
| Version | `u32` at 0x0 = 17 (`getDataVersion()`, `cCalcDamageLvAdj::DATA_VERSION`) |
| DTI id | `0x3b5b24bb` |
| Base chain | `rCalcDamageLvAdj : rTbl2<cCalcDamageLvAdj> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCalcDamageLvAdj>::load` (0x1a776d0), the default `loadCore` (0x1a777e0), then `rCalcDamageLvAdj::loadData` (0x649610) per record, 26 bytes on disk (the sample: 6 records, 164 bytes):

| Field | Type | Offset in `cCalcDamageLvAdj` |
| --- | --- | --- |
| `mLvDiff` | `s16` | 0x8 |
| `mLvAdj` | `f32[6]`, read in index order | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`. Its pawn counterpart, by the extension `.cdl_pawn`, is [rDmLvPawnAdjParam](rDmLvPawnAdjParam.md) *(inferred from the name)*.

## Sample values

`nativePC/rom/game_common/etc/calcDamageAdjLv.cdl` (164 bytes): 6 records of `cCalcDamageLvAdj` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mLvDiff` | `mLvAdj` † |
| --- | --- |
| -999 | [1, 1, 1, 1, …] (6) |
| -20 | [1, 1, 1, 1, …] (6) |
| -6 | [1, 1, 1, 1, …] (6) |
| 6 | [1, 1, 1, 1, …] (6) |
| 20 | [1, 1, 1, 1, …] (6) |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 6 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/calcDamageAdjLv.cdl` | 164 | `game_common/etc` |
| `game_common.arc:etc\calcDamageAdjLv` | 48 packed, 164 unpacked | rom root |
