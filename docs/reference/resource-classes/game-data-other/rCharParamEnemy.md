---
status: reconstructed
---

# rCharParamEnemy

An enemy's character parameters: base and weapon attack and defence (physical and magic), power and weight, guard values, sound and push groups, jump attacks, fall damage, motion blending, guard counters and scale; a flying enemy has more *([inferred](../../glossary.md#inferred) from the members and the folders `obj/em/<id>/params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cpe` |
| Version | 10 (`DATA_VERSION`): `u32` at 0x4 after the magic `cpe\0` (0x657063); 10 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x03c9db4e` |
| [Base chain](../../glossary.md#base-chain) | `rCharParamEnemy : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharParamEnemy.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 318 loose; 318 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 318 of 318 |
| Save | own 318 of 318 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCharParamEnemy::load` (0x655160, a [recorded body](../../glossary.md#recorded-body)) reads the magic and the version (either wrong returns false), then `mFlgEnemyFly` (0x70). It creates a `cCharParamEnemyFly` when that flag is set and a `cCharParamEnemy` otherwise, as `mpCharParamEnemy`, and reads its fields one by one with `nDDOIO::readData`: `mAttackBasePhys`, `mAttackBaseMagic`, `mAttackWepPhys`, `mAttackWepMagic`, the four defence values, `mPower`, `mWeight`, the three guard values, `mWeaponTypeSe`, `mEnemyBodySizeSe`, `mPushGroup`, `mScrAdjustType`, `mScrAdjustSize`, `mShakeCureRateRage`, four `mJumpAttackSpeed` entries (valid flag, speed Z and Y, gravity), `mFallDamageCheckHeight`, the motion blend and history settings, `mReturnTerritoryContTime`, `mBeardownEffective`, ten `mGuardCounter` entries (times, percent), `mGuardReactionCheckType`, `mEnemyScaleBase`, `mEnemyScaleThinkTable` and further fields, with the flying ones last for a flying enemy.

`rCharParamEnemy::save` (0x655ad0) writes the magic, the version, the flag and the same fields in the same order with `nDDOIO::writeData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.cpe` (289 bytes): one record. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `CharParamEnemy` | {AttackBaseMagic: 40, AttackBasePhys: 40, AttackWepMagic: 120, AttackWepPhys: 120, …} |
| `FlgEnemyFly` | false |
| `ScaleDispGui` | 1 |

## Data model

The combat parameters of one enemy model: attack and defence, base and weapon, physical and magic, strength and weight, guarding and counters, the AI's link radius and threat weights per player job, the down gauge and enchantments; 318 files, one per enemy model (`em010100.cpe` is the goblin). A flying enemy's file builds the subclass `cCharParamEnemyFly`, which adds its hover levels and flight speed and altitude.

<!-- data-model:generated begin -->
The classes `rCharParamEnemy` holds its data in, from the DWARF layout records: 6 types with 61 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rCharParamEnemy.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharParamEnemy`](../../data-classes/game-data-other/cCharParamEnemy.md) | The combat parameters of one enemy model (`em010100.cpe` for the goblin): 318 files. | `cCharParam` | 48 |
| [`cCharParamEnemyFly`](../../data-classes/game-data-other/cCharParamEnemyFly.md) | The same with the flight values, for an enemy that flies (`mFlgEnemyFly`). | `cCharParamEnemy` | 6 |
| `rCharParamEnemy::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rCharParamEnemy`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mFlgEnemyFly` | `bool` |  | True when the file holds a flying enemy's parameters, so the load builds a `cCharParamEnemyFly`. *(inferred: the name)* |
| 0x78 | `mpCharParamEnemy` | `cCharParamEnemy*` |  | The parameters. *(read: the load)* |

### Nested types

#### `rCharParamEnemy::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharParam` | 1 | 16 | [`cCharParam`](../../data-classes/game-data-other/cCharParam.md) |
| `cCharParamEnemy` | 48 | 480 | [`cCharParamEnemy`](../../data-classes/game-data-other/cCharParamEnemy.md) |
| `cCharParamEnemy::cGuardCounter` | 2 | 16 | [`cCharParamEnemy::cGuardCounter`](../../data-classes/game-data-other/cCharParamEnemy.cGuardCounter.md) |
| `cCharParamEnemy::cJumpAttackSpeed` | 4 | 24 | [`cCharParamEnemy::cJumpAttackSpeed`](../../data-classes/game-data-other/cCharParamEnemy.cJumpAttackSpeed.md) |
| `cCharParamEnemyFly` | 6 | 520 | [`cCharParamEnemyFly`](../../data-classes/game-data-other/cCharParamEnemyFly.md) |

### Readers

- `cCharParam::MyDTI::newInstance` (`rCharParamEnemy/cCharParam.cpp`)
- `cCharParamEnemy::cGuardCounter::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemy.cpp`)
- `cCharParamEnemy::cJumpAttackSpeed::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemy.cpp`)
- `cCharParamEnemyFly::MyDTI::newInstance` (`rCharParamEnemy/cCharParamEnemyFly.cpp`)
- `cpAltitudeFallCtrl::setCharParamEnemy` (`shared/cpAltitudeFallCtrl.cpp`)
- `cpEmParamCtrl::update` (`shared/cpEmParamCtrl.cpp`)
- `uEnemy::callbackAttackBefore` (`shared/uEnemy.cpp`)
- `uEnemy::getCharaParamEnemyObj` (`shared/uEnemy.cpp`)
- `uEnemy::setEmParamFromResToContext` (`shared/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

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
