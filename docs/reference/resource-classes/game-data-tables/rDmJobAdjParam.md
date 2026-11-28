---
status: reconstructed
---

# rDmJobAdjParam

The damage formula's per-job adjustments for players: for each job, action-rate, damage, stamina, enchant, blow, ailment, fatigue and chance adjustments, the attack-to-damage rate caps, and the healing factors *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dja` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`, `cDmJobAdjParam::DATA_VERSION`) |
| DTI id | `0x18aaf296` |
| Base chain | `rDmJobAdjParam : rTbl2<cDmJobAdjParam> : rTbl2Base : cResource : MtObject` |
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
| Status | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDmJobAdjParam>::load` (0x1a78220), the default `loadCore` (0x1a78330), then `rDmJobAdjParam::loadData` (0x64ac50) per record, 64 bytes on disk (the sample: 10 records, one per job, 648 bytes). The fields are read in member order:

| Field | Type | Offset in `cDmJobAdjParam` |
| --- | --- | --- |
| `mJobType` | `u32` | 0x8 |
| `mActionRateAdj`, `mDamageAdj`, `mStaminaDamageAdj`, `mEnchantDamageAdj`, `mAbilityBlowAdj`, `mHumanEmOcdAdj`, `mTiredDamageAdj`, `mChanceDamageAdj` | `f32` each | 0xc to 0x28 |
| `mAtDmRateMaxPhys`, `mAtDmRateMaxMagic` | `f32` | 0x2c, 0x30 |
| `mHealBaseMagicAdjAdd`, `mHealBaseMagicAdjMulti`, `mHealWepMagicAdjAdd`, `mHealWepMagicAdjMulti` | `f32` | 0x34 to 0x40 |
| `mShrinkBlowSaveAdj` | `f32` | 0x44 |

No `save` of its own; the reconstruction's derived save inverts `loadData`. The pawn counterpart is [rDmJobPawnAdjParam](rDmJobPawnAdjParam.md).

## Sample values

`nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja` (648 bytes): 10 records of `cDmJobAdjParam` (72 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mJobType` | 1 | 2 | 3 | 4 | 5 |
| `mActionRateAdj` | 1 | 1 | 1 | 1 | 1 |
| `mDamageAdj` | 1 | 1 | 1 | 1 | 1 |
| `mStaminaDamageAdj` | 1.2 | 1 | 1 | 1 | 1 |
| `mEnchantDamageAdj` | 1 | 1 | 1 | 1 | 1 |
| `mAbilityBlowAdj` | 1 | 0.5 | 1 | 1 | 1.25 |
| `mHumanEmOcdAdj` | 0.5 | 0.5 | 0.5 | 0.5 | 0.5 |
| `mTiredDamageAdj` | 1 | 0.5 | 1 | 0.75 | 1.5 |

The first 8 of 16 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/dmJobAdj.dja` | 648 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\dmJobAdj` | 160 packed, 648 unpacked | rom root |
