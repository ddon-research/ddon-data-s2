---
status: reconstructed
---

# rCalcDamageAtdmAdj

A curve for the damage formula: for each `mAtdmRate` key, the damage adjustment `mDamageAdj`, with one file for players (`calcDamageAdjAtDm`) and one for enemies (`calcDamageAdjAtDmEm`) *(inferred from the names; what "Atdm" stands for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cda` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCalcDamageAtdmAdj::DATA_VERSION`) |
| DTI id | `0x7bea8828` |
| Base chain | `rCalcDamageAtdmAdj : rTbl2<cCalcDamageAtdmAdj> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 2 of 2 files (all-roots run t649) |
| Save | own 0; derived 2 of 2 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCalcDamageAtdmAdj>::load` (0x1a77aa0), the default `loadCore` (0x1a77bb0), then `rCalcDamageAtdmAdj::loadData` (0x6499e0) per record, 8 bytes on disk (both samples: 401 records, 3,216 bytes):

| Field | Type | Offset in `cCalcDamageAtdmAdj` |
| --- | --- | --- |
| `mAtdmRate` | `f32` | 0x8 |
| `mDamageAdj` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/calcDamageAdjAtDm.cda` (3,216 bytes): 401 records of `cCalcDamageAtdmAdj` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mAtdmRate` | `mDamageAdj` |
| --- | --- |
| -200 | 0.161506 |
| -199 | 0.162985 |
| -198 | 0.164477 |
| -197 | 0.165983 |
| -196 | 0.167503 |

ddon-extractor's JSON agrees on all 802 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/calcDamageAdjAtDm.cda` | 3,216 | `game_common/etc` |
| `nativePC/rom/game_common/etc/calcDamageAdjAtDmEm.cda` | 3,216 | `game_common/etc` |
| `game_common.arc:etc\calcDamageAdjAtDmEm` | 2,320 packed, 3,216 unpacked | rom root |
