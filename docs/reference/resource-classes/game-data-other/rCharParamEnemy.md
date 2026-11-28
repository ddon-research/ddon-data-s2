---
status: reconstructed
---

# rCharParamEnemy

An enemy's character parameters: base and weapon attack and defence (physical and magic), power and weight, guard values, sound and push groups, jump attacks, fall damage, motion blending, guard counters and scale; a flying enemy has more *(inferred from the members and the folders `obj/em/<id>/params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cpe` |
| Version | 10 (`DATA_VERSION`): `u32` at 0x4 after the magic `cpe\0` (0x657063); 10 in 64 of 64 sampled files |
| DTI id | `0x03c9db4e` |
| Base chain | `rCharParamEnemy : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharParamEnemy.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 318 loose; 318 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 318 of 318 |
| Save | own 318 of 318 |
| Status | whole |

## Inner workings

`rCharParamEnemy::load` (0x655160, a recorded body) reads the magic and the version (either wrong returns false), then `mFlgEnemyFly` (0x70). It creates a `cCharParamEnemyFly` when that flag is set and a `cCharParamEnemy` otherwise, as `mpCharParamEnemy`, and reads its fields one by one with `nDDOIO::readData`: `mAttackBasePhys`, `mAttackBaseMagic`, `mAttackWepPhys`, `mAttackWepMagic`, the four defence values, `mPower`, `mWeight`, the three guard values, `mWeaponTypeSe`, `mEnemyBodySizeSe`, `mPushGroup`, `mScrAdjustType`, `mScrAdjustSize`, `mShakeCureRateRage`, four `mJumpAttackSpeed` entries (valid flag, speed Z and Y, gravity), `mFallDamageCheckHeight`, the motion blend and history settings, `mReturnTerritoryContTime`, `mBeardownEffective`, ten `mGuardCounter` entries (times, percent), `mGuardReactionCheckType`, `mEnemyScaleBase`, `mEnemyScaleThinkTable` and further fields, with the flying ones last for a flying enemy.

`rCharParamEnemy::save` (0x655ad0) writes the magic, the version, the flag and the same fields in the same order with `nDDOIO::writeData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.cpe` (289 bytes): one record. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `CharParamEnemy` | {AttackBaseMagic: 40, AttackBasePhys: 40, AttackWepMagic: 120, AttackWepPhys: 120, …} |
| `FlgEnemyFly` | false |
| `ScaleDispGui` | 1 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 318 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 33 in 12 of 24 sampled `.ala` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.cpe` | 289 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015850/obj/em/em015850/params/em015850.cpe` | 289 | `EM/EM015850/obj/em/em015850/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 96 packed, 289 unpacked | `EM` |

How enemies use this class: [Enemies and spawning](../../../explanation/features/enemies.md).
