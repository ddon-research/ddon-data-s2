---
status: reconstructed
---

# rBlowSaveEmLvParam

A rate per enemy level key that scales how much blow damage an enemy keeps (`BlowDamageSave.blow_save`), one of the damage formula's tables in `rCalcDamage.h` *(inferred from the names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.blow_save` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cBlowSaveEmLvParam::DATA_VERSION`) |
| DTI id | `0x5e9971c1` |
| Base chain | `rBlowSaveEmLvParam : rTbl2<cBlowSaveEmLvParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cBlowSaveEmLvParam>::load` (0x1a79800), the default `loadCore` (0x1a79910), then `rBlowSaveEmLvParam::loadData` (0x64d630) per record, 8 bytes on disk:

| Field | Type | Offset in `cBlowSaveEmLvParam` |
| --- | --- | --- |
| `mKeyLv` | `u32` | 0x8 |
| `mSaveRate` | `f32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/BlowDamageSave.blow_save` (16 bytes): 1 record of `cBlowSaveEmLvParam` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mKeyLv` | 61 |
| `mSaveRate` | 1 |

ddon-extractor's JSON agrees on all 2 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/BlowDamageSave.blow_save` | 16 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\BlowDamageSave` | 24 packed, 16 unpacked | rom root |
