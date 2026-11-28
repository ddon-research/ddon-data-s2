---
status: reconstructed
---

# rCalcDamageAtdmAdjRate

A short key-to-rate table that scales the [rCalcDamageAtdmAdj](rCalcDamageAtdmAdj.md) adjustment, one file in `game_common/etc` *(inferred from the names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdarate` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCalcDamageAtdmAdjRate::DATA_VERSION`) |
| DTI id | `0x5ac4b200` |
| Base chain | `rCalcDamageAtdmAdjRate : rTbl2<cCalcDamageAtdmAdjRate> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCalcDamageAtdmAdjRate>::load` (0x1a77e60), the default `loadCore` (0x1a77f70), then `rCalcDamageAtdmAdjRate::loadData` (0x649d70) per record, 8 bytes on disk (the sample: 4 records, 40 bytes):

| Field | Type | Offset in `cCalcDamageAtdmAdjRate` |
| --- | --- | --- |
| `mKeyValue` | `f32` | 0x8 |
| `mAtdmAdjRate` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/calcDamageAtdmAdjRate.cdarate` (40 bytes): 4 records of `cCalcDamageAtdmAdjRate` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mKeyValue` | `mAtdmAdjRate` |
| --- | --- |
| 100 | 1 |
| 200 | 1 |
| 300 | 1 |
| 400 | 1 |

ddon-extractor's JSON agrees on all 8 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/calcDamageAtdmAdjRate.cdarate` | 40 | `game_common/etc` |
| `game_common.arc:etc\calcDamageAtdmAdjRate` | 32 packed, 40 unpacked | rom root |
