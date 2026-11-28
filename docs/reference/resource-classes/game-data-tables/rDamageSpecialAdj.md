---
status: reconstructed
---

# rDamageSpecialAdj

A short list of special damage rates for enemies (`damageSpAdj`), one `f32` per case *(inferred from the names; which cases the rows stand for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.damage_spAdj` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDamageSpecialAdj::DATA_VERSION`) |
| DTI id | `0x353bb82b` |
| Base chain | `rDamageSpecialAdj : rTbl2<cDamageSpecialAdj> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDamageSpecialAdj>::load` (0x1a79c50), the default `loadCore` (0x1a79d60), then `rDamageSpecialAdj::loadData` (0x64d900) per record, 4 bytes on disk (the sample: 2 records, 16 bytes):

| Field | Type | Offset in `cDamageSpecialAdj` |
| --- | --- | --- |
| `mDamageRate` | `f32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/damageSpAdj.damage_spAdj` (16 bytes): 2 records of `cDamageSpecialAdj` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mDamageRate` |
| --- |
| 1 |
| 0.5 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/damageSpAdj.damage_spAdj` | 16 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\damageSpAdj` | 24 packed, 16 unpacked | rom root |
