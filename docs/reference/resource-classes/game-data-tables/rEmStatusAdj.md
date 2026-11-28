---
status: reconstructed
---

# rEmStatusAdj

An enemy's attack adjustments in a raised state: damage, shrink, blow, stamina-damage and ailment multipliers, one file per enemy and attack kind under `obj/em/emStatus_rage` (`EM_CYCLOPS_phy`, `EM_OGRE_phy`) *(inferred from the member names and the folder)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esa` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cEmStatusAdj::DATA_VERSION`) |
| DTI id | `0x04fc5716` |
| Base chain | `rEmStatusAdj : rTbl2<cEmStatusAdj> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmStatusAdj.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 96 loose files; 96 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 96 of 96 files (all-roots run t649) |
| Save | own 0; derived 96 of 96 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmStatusAdj>::load` (0x1a88e60), the default `loadCore` (0x1a88f70), then `rEmStatusAdj::loadData` (0x66a130) per record, 20 bytes on disk (every sampled file: 1 record, 28 bytes):

| Field | Type | Offset in `cEmStatusAdj` |
| --- | --- | --- |
| `mDamageAtkAdj` | `f32` | 0x8 |
| `mShrinkAtkAdj` | `f32` | 0xc |
| `mBlowAtkAdj` | `f32` | 0x10 |
| `mStaminaDamageAtkAdj` | `f32` | 0x14 |
| `mOcdAtkAdj` | `f32` | 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM015000/obj/em/emStatus_rage/EM_CYCLOPS_phy.esa` (28 bytes): 1 record of `cEmStatusAdj` (32 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mDamageAtkAdj` | 0.2 |
| `mShrinkAtkAdj` | 0.2 |
| `mBlowAtkAdj` | 0.2 |
| `mStaminaDamageAtkAdj` | 0.5 |
| `mOcdAtkAdj` | 0.3 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 96 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 12 hits in 7 of 24 sampled `.ala` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM015000/obj/em/emStatus_rage/EM_CYCLOPS_phy.esa` | 28 | `EM/EM015000/obj/em/emStatus_rage` |
| `nativePC/rom/EM/EM015500/obj/em/emStatus_rage/EM_OGRE_phy.esa` | 28 | `EM/EM015500/obj/em/emStatus_rage` |
| `nativePC/rom/EM/EM070410/obj/em/emStatus_rage/EM_CYCLOPS_ma.esa` | 28 | `EM/EM070410/obj/em/emStatus_rage` |
