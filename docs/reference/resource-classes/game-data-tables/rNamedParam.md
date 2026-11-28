---
status: reconstructed
---

# rNamedParam

Stat sheets keyed by id: each record gives an HP rate, experience, physical and magic attack and defence (base and weapon), guard, the endurances against shrink, blow, down and shake, and an ailment damage *(the purpose is inferred from the member and file names, `named_param`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ndp` |
| Version | `u32` at 0x0 = 5 (`getDataVersion()`, `cNamedParam::DATA_VERSION`) |
| DTI id | `0x5b413821` |
| Base chain | `rNamedParam : rTbl2<cNamedParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNamedParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNamedParam>::load` (0x1a9dfa0), the default `loadCore` (0x1a9e0b0), then `rNamedParam::loadData` (0x6a90a0) per record, 54 bytes on disk (`named_param.ndp`: 1,174 records, 63,404 bytes). The fields are read in member order:

| Field | Type | Offset in `cNamedParam` |
| --- | --- | --- |
| `mID` | `u32` | 0x8 |
| `mType` | `u32` | 0xc |
| `mHpRate` | `u32` | 0x10 |
| `mExperience` | `u16` | 0x14 |
| `mAttackBasePhys`, `mAttackWepPhys` | `u16` | 0x16, 0x18 |
| `mDefenceBasePhys`, `mDefenceWepPhys` | `u16` | 0x1a, 0x1c |
| `mAttackBaseMagic`, `mAttackWepMagic` | `u16` | 0x1e, 0x20 |
| `mDefenceBaseMagic`, `mDefenceWepMagic` | `u16` | 0x22, 0x24 |
| `mPower` | `u16` | 0x26 |
| `mGuardDefenceBase`, `mGuardDefenceWep` | `u16` | 0x28, 0x2a |
| `mShrinkEnduranceMain`, `mBlowEnduranceMain`, `mDownEnduranceMain`, `mShakeEnduranceMain` | `u16` | 0x2c to 0x32 |
| `mHpSub` | `u16` | 0x34 |
| `mShrinkEnduranceSub`, `mBlowEnduranceSub` | `u16` | 0x36, 0x38 |
| `mOcdEndurance` | `u16` | 0x3a |
| `mAilmentDamage` | `u16` | 0x3c |

After the reads, `loadData` replaces an `mHpRate` of 0 with 1, so a record read back holds 1 where the file holds 0.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/named_param.ndp` (63,404 bytes): 1174 records of `cNamedParam` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mID` | 47 | 48 | 52 | 53 | 54 |
| `mType` | 2 | 4 | 4 | 2 | 2 |
| `mHpRate` | 250 | 40 | 50 | 105 | 108 |
| `mExperience` | 0 | 0 | 100 | 100 | 100 |
| `mAttackBasePhys` | 80 | 60 | 100 | 100 | 100 |
| `mAttackWepPhys` | 100 | 100 | 100 | 100 | 100 |
| `mDefenceBasePhys` | 100 | 50 | 100 | 100 | 100 |
| `mDefenceWepPhys` | 100 | 100 | 100 | 100 | 100 |

The first 8 of 24 members. ddon-extractor's JSON agrees on all 28,176 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/named_param.ndp` | 63,404 | `game_common/param` |
| `game_common.arc:param\named_param` | 6,824 packed, 63,404 unpacked | rom root |
