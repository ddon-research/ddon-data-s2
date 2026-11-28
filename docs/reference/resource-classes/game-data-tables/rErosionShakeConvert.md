---
status: reconstructed
---

# rErosionShakeConvert

Converts how hard a player shakes an eroded enemy's core into extra core time: each record pairs a key-shake rate with the time it adds. One file for every enemy, `erosionShakeConvert.ero_addTime` under `em_common` *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ero_addTime` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cErosionShakeConvert::DATA_VERSION`) |
| DTI id | `0x2a4169e6` |
| Base chain | `rErosionShakeConvert : rTbl2<cErosionShakeConvert> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` (shared with the damage tables) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cErosionShakeConvert>::load` (0x1a7a090), the default `loadCore` (0x1a7a1a0), then `rErosionShakeConvert::loadData` (0x64dc70) per record, 8 bytes on disk (the one file: 9 records, 80 bytes), both through `nDDOIO::readData`:

| Field | Type | Offset in `cErosionShakeConvert` |
| --- | --- | --- |
| `mKeyShakesRate` | `f32` | 0x8 |
| `mAddCoreTime` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime` (80 bytes): 9 records of `cErosionShakeConvert` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mKeyShakesRate` | `mAddCoreTime` |
| --- | --- |
| 0.5 | 60 |
| 1 | 120 |
| 1.5 | 180 |
| 2 | 240 |
| 2.5 | 300 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an ARCC table |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime` | 80 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\erosionShakeConvert` | 72 packed, 80 unpacked | `.` |
