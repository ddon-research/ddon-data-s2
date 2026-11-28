---
status: reconstructed
---

# rDmVecWeightParam

Weight classes for the knock-back vectors of damage reactions: per class, a weight and its adjustments to horizontal and vertical speed and acceleration *(inferred from the member names; [rEmDamageDirInfo](rEmDamageDirInfo.md) has flags of the same four names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dvw` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cDmVecWeightParam::DATA_VERSION`) |
| DTI id | `0x1668faf1` |
| Base chain | `rDmVecWeightParam : rTbl2<cDmVecWeightParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rDmVecWeightParam.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmVecWeightParam>::load` (0x1a84aa0), the default `loadCore` (0x1a84bb0), then `rDmVecWeightParam::loadData` (0x65fe00) per record, 20 bytes on disk (the sample: 3 records, 68 bytes):

| Field | Type | Offset in `cDmVecWeightParam` |
| --- | --- | --- |
| `mWeight` | `f32` | 0x8 |
| `mWeightAdjSpeedXZ`, `mWeightAdjSpeedY` | `f32` | 0xc, 0x10 |
| `mWeightAdjAccXZ`, `mWeightAdjAccY` | `f32` | 0x14, 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/dmWeightParam.dvw` (68 bytes): 3 records of `cDmVecWeightParam` (32 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mWeight` | `mWeightAdjSpeedXZ` | `mWeightAdjSpeedY` | `mWeightAdjAccXZ` | `mWeightAdjAccY` |
| --- | --- | --- | --- | --- |
| 0 | 1 | 1 | 1 | 1 |
| 40 | 1 | 1.02 | 1.1 | 1.1 |
| 90 | 1 | 1.05 | 1.2 | 1.2 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/dmWeightParam.dvw` | 68 | `game_common/etc` |
