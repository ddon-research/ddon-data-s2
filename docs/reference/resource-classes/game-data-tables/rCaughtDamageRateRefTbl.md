---
status: reconstructed
---

# rCaughtDamageRateRefTbl

An index table that maps each case to a row of [rCaughtDamageRateTbl](rCaughtDamageRateTbl.md), the damage rates applied while a character is caught *(inferred from the names and the one `u32` field)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdrr` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCaughtDamageRateReference::DATA_VERSION`) |
| DTI id | `0x2ec2e88a` |
| Base chain | `rCaughtDamageRateRefTbl : rTbl2<cCaughtDamageRateReference> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCaughtDamageRateRefTbl.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCaughtDamageRateReference>::load` (0x1a7b4b0), the default `loadCore` (0x1a7b5c0), then `rCaughtDamageRateRefTbl::loadData` (0x651170) per record, which returns false for a null record. The sample holds 22 records of 4 bytes (96 bytes):

| Field | Type | Offset in `cCaughtDamageRateReference` |
| --- | --- | --- |
| `mReferenceIndex` | `u32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/caughtdamageratereftbl.cdrr` (96 bytes): 22 records of `cCaughtDamageRateReference` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mReferenceIndex` |
| --- |
| 1 |
| 2 |
| 1 |
| 1 |
| 1 |

ddon-extractor's JSON agrees on all 22 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/caughtdamageratereftbl.cdrr` | 96 | `game_common/param` |
| `game_common.arc:param\caughtdamageratereftbl` | 32 packed, 96 unpacked | rom root |
