---
status: reconstructed
---

# rDmJobPawnAdjParam

The damage formula's per-job adjustments for pawns: base physical, magic and blow/shrink factors per job *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dja_pawn` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDmJobPawnAdjParam::DATA_VERSION`) |
| DTI id | `0x6ea2e537` |
| Base chain | `rDmJobPawnAdjParam : rTbl2<cDmJobPawnAdjParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmJobPawnAdjParam>::load` (0x1a78ca0), the default `loadCore` (0x1a78db0), then `rDmJobPawnAdjParam::loadData` (0x64c900) per record, 16 bytes on disk (the sample: 10 records, 168 bytes):

| Field | Type | Offset in `cDmJobPawnAdjParam` |
| --- | --- | --- |
| `mJobType` | `u32` | 0x8 |
| `mBaseAttackAdj` | `f32` | 0xc |
| `mBaseMagicAttackAdj` | `f32` | 0x10 |
| `mBaseBlowShrinkAdj` | `f32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The player counterpart is [rDmJobAdjParam](rDmJobAdjParam.md).

## Sample values

`nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn` (168 bytes): 10 records of `cDmJobPawnAdjParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mJobType` | `mBaseAttackAdj` | `mBaseMagicAttackAdj` | `mBaseBlowShrinkAdj` |
| --- | --- | --- | --- |
| 1 | 3 | 2 | 3.5 |
| 2 | 3 | 2 | 1.75 |
| 3 | 3 | 2 | 3.5 |
| 4 | 2 | 3 | 2.625 |
| 5 | 3 | 3 | 5.25 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobPawnAdj.dja_pawn` | 168 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\dmJobPawnAdj` | 72 packed, 168 unpacked | rom root |
