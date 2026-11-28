---
status: reconstructed
---

# rEnemyBloodStain

When an enemy shows blood stains: a stain type, and for three stain levels the HP rate at which each appears and the body region it marks *(inferred from the member and file names, `em<id>_blood.ebs`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ebs` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cEnemyBloodStain::DATA_VERSION`) |
| DTI id | `0x5e708c5e` |
| Base chain | `rEnemyBloodStain : rTbl2<cEnemyBloodStain> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyBloodStain.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 4 loose files; 4 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 4 of 4 files (all-roots run t649) |
| Save | own 0; derived 4 of 4 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyBloodStain>::load` (0x1a8a260), the default `loadCore` (0x1a8a370), then `rEnemyBloodStain::loadData` (0x66ae20) per record, 28 bytes on disk (every sampled file: 1 record, 36 bytes). The seven fields are read through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cEnemyBloodStain` |
| --- | --- | --- |
| `mBloodStainType` | `s32` | 0x8 |
| `mHpRateLv1`, `mHpRateLv2`, `mHpRateLv3` | `f32` | 0xc, 0x10, 0x14 |
| `mRegionNoLv1`, `mRegionNoLv2`, `mRegionNoLv3` | `s32` | 0x18, 0x1c, 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs` (36 bytes): 1 record of `cEnemyBloodStain` (40 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mBloodStainType` | 1 |
| `mHpRateLv1` | 0.7 |
| `mHpRateLv2` | 0.5 |
| `mHpRateLv3` | 0.3 |
| `mRegionNoLv1` | 7 |
| `mRegionNoLv2` | 8 |
| `mRegionNoLv3` | 9 |

ddon-extractor's JSON agrees on all 7 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 4 entries in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs` | 36 | `EM/EM020402/obj/em/em020402/params` |
| `nativePC/rom/EM/EM021000/obj/em/em021000/params/em021000_blood.ebs` | 36 | `EM/EM021000/obj/em/em021000/params` |
| `EM/EM020402.arc:obj\em\em020402\params\em020402_blood` | 40 packed, 36 unpacked | `EM` |
