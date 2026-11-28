---
status: reconstructed
---

# rAdjLimitParam

The upper and lower bounds of the damage formula's adjustments (guard, stamina, HP damage, shrink, blow, shake, down, status ailments, healing), kept in one table `dmAdjLimitParam.alp` *(inferred from the member names; the owner is `rCalcDamage.h`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.alp` |
| Version | `u32` at 0x0 = 5 (`getDataVersion()`, `cAdjLimitParam::DATA_VERSION`) |
| DTI id | `0x4e5da7ff` |
| Base chain | `rAdjLimitParam : rTbl2<cAdjLimitParam> : rTbl2Base : cResource : MtObject` |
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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cAdjLimitParam>::load` (0x1a788b0), the default `loadCore` (0x1a789c0), then `rAdjLimitParam::loadData` (0x64b630, 3,564 bytes) per record. Each array is read pairwise, Max then Min for index 0, then for index 1, and so on:

| Fields | Type | Count each | Offsets in `cAdjLimitParam` |
| --- | --- | --- | --- |
| `mGuardAtkAdjMax/Min`, `mGuardDefAdjMax/Min`, `mStaminaDamageAdjMax/Min` | `f32[5]` | 5 | 0x8 to 0x6c |
| `mHpDamageAtkAdjMax/Min`, `mHpDamageDefAdjMax/Min` | `f32[7]` | 7 | 0x80 to 0xd4 |
| `mShrink…`, `mBlow…`, `mShake…`, `mDown…`, `mOcd…`, `mHpHeal…`, `mStaminaHeal…` (`Atk` and `Def`, `Max` and `Min`) | `f32[5]` | 5 | 0xf0 to 0x30c |
| `mHolyAbsorpMax`, `mHolyAbsorpMin` | `u16` | 1 | 0x320, 0x322 |
| `mDamageMax`, `mDamageMin` | `f32` | 1 | 0x324, 0x328 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/dmAdjLimitParam.alp` (812 bytes): 1 record of `cAdjLimitParam` (816 bytes each). Decoded by the reconstruction's own load (the harness's field dump, golden t663), at DWARF's offsets and widths.

| Field | Record 0 |
| --- | --- |
| `mGuardAtkAdjMax` † | [10, 0, 10, -10, …] (5) |
| `mGuardAtkAdjMin` † | [-10, 10, -10, 10, …] (5) |
| `mGuardDefAdjMax` † | [10, -10, 10, -10, …] (5) |
| `mGuardDefAdjMin` † | [-10, 10, -10, 10, …] (5) |
| `mStaminaDamageAdjMax` † | [10, -10, 10, -10, …] (5) |
| `mStaminaDamageAdjMin` † | [-10, 10, -10, 10, …] (5) |
| `mHpDamageAtkAdjMax` † | [10, -10, 10, -10, …] (7) |
| `mHpDamageAtkAdjMin` † | [-10, 10, -10, 10, …] (7) |
| `mHpDamageDefAdjMax` † | [10, -10, 10, -10, …] (7) |
| `mHpDamageDefAdjMin` † | [-10, 10, -10, 10, …] (7) |
| `mShrinkAtkAdjMax` † | [10, -10, 10, -10, …] (5) |
| `mShrinkAtkAdjMin` † | [-10, 10, -10, 10, …] (5) |

The first 12 of 42 members. † from ddon-extractor's JSON: the field dump does not print this member's type (an array or a nested record). ddon-extractor's JSON for the file agrees on all 4 scalar values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row: `u32` version, `u32` record count, then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/dmAdjLimitParam.alp` | 812 | `game_common/etc` |
| `game_common.arc:etc\dmAdjLimitParam` | 40 packed, 812 unpacked | rom root |
