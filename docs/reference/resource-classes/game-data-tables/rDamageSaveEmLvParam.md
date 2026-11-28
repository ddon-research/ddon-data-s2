---
status: reconstructed
---

# rDamageSaveEmLvParam

Three damage-save parameters per enemy level key (`DamageSaveEm.damage_save`), the general counterpart of [rBlowSaveEmLvParam](rBlowSaveEmLvParam.md) *(inferred from the names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.damage_save` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDamageSaveEmLvParam::DATA_VERSION`) |
| DTI id | `0x7a201f35` |
| Base chain | `rDamageSaveEmLvParam : rTbl2<cDamageSaveEmLvParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDamageSaveEmLvParam>::load` (0x1a79430), the default `loadCore` (0x1a79540), then `rDamageSaveEmLvParam::loadData` (0x64d290) per record, 16 bytes on disk (the sample: 1 record, 24 bytes):

| Field | Type | Offset in `cDamageSaveEmLvParam` |
| --- | --- | --- |
| `mKeyLv` | `u32` | 0x8 |
| `mSaveParamA`, `mSaveParamB`, `mSaveParamC` | `f32` each | 0xc, 0x10, 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/DamageSaveEm.damage_save` (24 bytes): 1 record of `cDamageSaveEmLvParam` (24 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mKeyLv` | 61 |
| `mSaveParamA` | 210 |
| `mSaveParamB` | 3 |
| `mSaveParamC` | 30 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/DamageSaveEm.damage_save` | 24 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\DamageSaveEm` | 32 packed, 24 unpacked | rom root |
