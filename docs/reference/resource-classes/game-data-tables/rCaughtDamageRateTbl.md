---
status: reconstructed
---

# rCaughtDamageRateTbl

A list of damage rates for a character that is caught or held, indexed through [rCaughtDamageRateRefTbl](rCaughtDamageRateRefTbl.md) *(inferred from the names and the one `f32` field)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cdrt` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCaughtDamageRate::DATA_VERSION`) |
| DTI id | `0x7daa553d` |
| Base chain | `rCaughtDamageRateTbl : rTbl2<cCaughtDamageRate> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCaughtDamageRateTbl.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCaughtDamageRate>::load` (0x1a7b9f0), the default `loadCore` (0x1a7bb00), then `rCaughtDamageRateTbl::loadData` (0x6514e0) per record, which returns false for a null record. The sample holds 11 records of 4 bytes (52 bytes):

| Field | Type | Offset in `cCaughtDamageRate` |
| --- | --- | --- |
| `mDamageRate` | `f32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/caughtdamageratetbl.cdrt` (52 bytes): 11 records of `cCaughtDamageRate` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mDamageRate` |
| --- |
| 1 |
| 1 |
| 1.1 |
| 1.5 |
| 1 |

ddon-extractor's JSON agrees on all 11 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/caughtdamageratetbl.cdrt` | 52 | `game_common/param` |
| `game_common.arc:param\caughtdamageratetbl` | 32 packed, 52 unpacked | rom root |
