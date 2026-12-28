---
status: partial
---

# rShlParamList

The parameters of shells (projectiles and attack bodies) for one enemy or job: groups of shell parameters, each with a name, effect, sound and collision paths and a version, plus the list's common effect and sound paths *([inferred](../../glossary.md#inferred) from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.shl` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 31 (`DATA_VERSION = 31`); `u16` at 0x6 is 31 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x325aaca5` |
| [Base chain](../../glossary.md#base-chain) | `rShlParamList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rShlParamList.h`](/recompilation/src/DD_ONLINE/prog/rShlParamList.h) |

## Status

!!! warning "Partial"
    325 of 329 files load and [round-trip](../../glossary.md#round-trip) with the PS4 build's classes. The other four name two XFS classes, `cShlParamGravity` (`0x604354b7`) and `cShlParamSpread` (`0x7d98c5aa`), that the [ELF](../../glossary.md#elf) does not have, and the PS4 game refuses them. With classes of the project's own in their place ([`library/src/extensions.h`](/recompilation/library/src/extensions.h)), those four load too.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 329 loose; 329 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 329 of 329 files, four of them with the project's own classes in place of two missing ones |
| Save | own 327 of 329; derived 329 of 329 |
| [Status](../../glossary.md#whole) | partial: 325 of 329 files with the PS4 build's own classes |

## Inner workings

`rShlParamList::load` (0x6e57b0) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, DATA_VERSION, this, MODE_STATE)`, into `mParamList` (0x70), `mCmnEpvPath` (0x90) and `mCmnSePath` (0x98). After it, the load walks the groups and points a back-pointer at +344 (0x158) in each nested shell parameter at its owning list; this part of the reconstructed body is approximate. Each `cShlGroupParam` holds `mShlList` (0x8, the `cShlParamBase` objects), `name`, `epvPath[2]`, `sePath[2]`, `colPath`, `ddoVersion`, `seOption` and `isNoArc`. `rShlParamList::save` (0x6e5880) is its mirror, `serializeBinary` with the class's DTI.

## Data model

The projectiles (shells, `shl`) of one user, a weapon, a skill or an enemy: 329 files, each a list of `cShlParamBase`, one per projectile kind. A kind says how the projectile moves and how long it lives, what it hits and how often, what it turns into when it dies or breaks, and which effects, sounds and pad vibrations it plays at each moment. The meanings below rest on the members' names: no load of these XFS lists is examined field by field.

<!-- data-model:generated begin -->
The classes `rShlParamList` holds its data in: 3 types with 88 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rShlParamList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cShlGroupParam`](../../data-classes/game-data-other/cShlGroupParam.md) |  | `MtObject` | 8 |
| [`cShlParamBase`](../../data-classes/game-data-other/cShlParamBase.md) | One projectile (shell, `shl`) kind: how it flies, hits, dies, and which effects and sounds it plays. 329 files, one per user (weapon, skill, enemy). | `MtObject` | 80 |
| `rShlParamList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rShlParamList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParamList` | `MtArray` | 32 | The projectile kinds of the file, by index. *(inferred: the name)* |
| 0x90 | `mCmnEpvPath` | `MtString` | 8 | The effect provider the kinds share. *(inferred: the name)* |
| 0x98 | `mCmnSePath` | `MtString` | 8 | The sound request the kinds share. *(inferred: the name)* |

### Nested types

#### `rShlParamList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cShlGroupParam` | 8 | 104 | [`cShlGroupParam`](../../data-classes/game-data-other/cShlGroupParam.md) |
| `cShlParamBase` | 80 | 352 | [`cShlParamBase`](../../data-classes/game-data-other/cShlParamBase.md) |

### Enums

#### `nShlBase::LIMIT_ID`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LIMIT_ID_NONE` | -1 |  |
| `LIMIT_ID_JOB04_CS03` | 0 |  |
| `LIMIT_ID_JOB04_CS04` | 1 |  |
| `LIMIT_ID_JOB03_UP_SHOT` | 2 |  |
| `LIMIT_ID_JOB08_CS01` | 3 |  |
| `LIMIT_ID_JOB08_CS02` | 4 |  |
| `LIMIT_ID_JOB08_CS05` | 5 |  |
| `LIMIT_ID_JOB08_CS06` | 6 |  |
| `LIMIT_ID_JOB08_CLIMB_ATK` | 7 |  |
| `LIMIT_ID_JOB04_CS07_1` | 8 |  |
| `LIMIT_ID_JOB04_CS07_2` | 9 |  |
| `LIMIT_ID_JOB04_CS07_3` | 10 |  |
| `LIMIT_ID_JOB04_CS07_4` | 11 |  |
| `LIMIT_ID_JOB04_CS07_5` | 12 |  |
| `LIMIT_ID_JOB06_ATK_L` | 13 |  |
| `LIMIT_ID_JOB06_CLIMB_ATK` | 14 |  |
| `LIMIT_ID_JOB08_CS09` | 15 |  |
| `LIMIT_ID_JOB04_CS10` | 16 |  |
| `LIMIT_ID_JOB09_ALCHEMY` | 17 |  |
| `LIMIT_ID_JOB09_CS03` | 18 |  |
| `LIMIT_ID_JOB09_CS04` | 19 |  |
| `LIMIT_ID_JOB09_CS05` | 20 |  |
| `LIMIT_ID_JOB09_CS06` | 21 |  |
| `LIMIT_ID_JOB09_CS06_AIR` | 22 |  |
| `LIMIT_ID_JOB09_CS07` | 23 |  |
| `LIMIT_ID_JOB06_CS14` | 24 |  |
| `LIMIT_ID_JOB04_CS14` | 25 |  |
| `LIMIT_ID_JOB09_CS10` | 26 |  |
| `LIMIT_ID_JOB04_CS14_2` | 27 |  |
| `LIMIT_ID_JOB08_CS14` | 28 |  |
| `LIMIT_ID_JOB10_SUPPORT` | 29 |  |
| `LIMIT_ID_JOB10_CS08` | 30 |  |
| `LIMIT_ID_JOB10_CS05` | 31 |  |
| `LIMIT_ID_JOB10_CS06` | 32 |  |
| `LIMIT_ID_JOB10_CS07` | 33 |  |
| `LIMIT_ID_NUM` | 34 |  |

#### `nShlBase::NOTICE_SHL_ID`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHL_NOTICE_ID_NONE` | 0 |  |
| `SHL_NOTICE_ID_SPHERE_S` | 12 |  |
| `SHL_NOTICE_ID_SPHERE_M` | 13 |  |
| `SHL_NOTICE_ID_SPHERE_L` | 14 |  |
| `SHL_NOTICE_ID_CAPSULE_S` | 15 |  |
| `SHL_NOTICE_ID_CAPSULE_M` | 16 |  |
| `SHL_NOTICE_ID_CAPSULE_L` | 17 |  |
| `SHL_NOTICE2_ID_SPHERE_S` | 18 |  |
| `SHL_NOTICE2_ID_SPHERE_M` | 19 |  |
| `SHL_NOTICE2_ID_SPHERE_L` | 20 |  |
| `SHL_NOTICE2_ID_CAPSULE_S` | 21 |  |
| `SHL_NOTICE2_ID_CAPSULE_M` | 22 |  |
| `SHL_NOTICE2_ID_CAPSULE_L` | 23 |  |

#### `nShlBase::SHL_AXIS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHL_AXIS_XY` | 513 |  |
| `SHL_AXIS_XZ` | 258 |  |
| `SHL_AXIS_YX` | 528 |  |
| `SHL_AXIS_YZ` | 18 |  |
| `SHL_AXIS_ZX` | 288 |  |
| `SHL_AXIS_ZY` | 33 |  |
| `SHL_AXIS_XY_M` | 4609 |  |
| `SHL_AXIS_XZ_M` | 4354 |  |
| `SHL_AXIS_YX_M` | 4624 |  |
| `SHL_AXIS_YZ_M` | 4114 |  |
| `SHL_AXIS_ZX_M` | 4384 |  |
| `SHL_AXIS_ZY_M` | 4129 |  |

#### `nShlBase::SHL_ID`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHL_ID_NONE` | 0 |  |
| `SHL_ID_JOB04_CS03` | 1 |  |
| `SHL_ID_JOB04_CS04` | 2 |  |
| `SHL_ID_JOB08_CS01` | 3 |  |
| `SHL_ID_JOB08_CS02` | 4 |  |
| `SHL_ID_JOB08_CS05` | 5 |  |
| `SHL_ID_JOB08_CS06` | 6 |  |
| `SHL_ID_JOB06_CLIMEB_AT` | 7 |  |
| `SHL_ID_JOB03_NML_01` | 8 |  |
| `SHL_ID_JOB03_NML_02` | 9 |  |
| `SHL_ID_JOB08_NML_01` | 10 |  |
| `SHL_ID_JOB08_NML_02` | 11 |  |
| `SHL_ID_JOB08_NML_03` | 12 |  |
| `SHL_ID_JOB05_NML_01` | 13 |  |
| `SHL_ID_JOB04_AT_S` | 14 |  |
| `SHL_ID_JOB06_AT_S` | 15 |  |
| `SHL_ID_JOB06_AT_L` | 16 |  |
| `SHL_ID_JOB04_HEAL_CIRCLE` | 17 |  |
| `SHL_ID_JOB04_CS07_1` | 18 |  |
| `SHL_ID_JOB04_CS07_2` | 19 |  |
| `SHL_ID_JOB04_CS07_3` | 20 |  |
| `SHL_ID_JOB04_CS07_4` | 21 |  |
| `SHL_ID_JOB04_CS07_5` | 22 |  |
| `SHL_ID_JOB08_CS09` | 23 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_HEAL` | 24 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_SAINT` | 25 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_ATTACK` | 26 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_DEFENCE` | 27 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_IRON` | 28 |  |
| `SHL_ID_JOB04_SHIFT_BIT_HEAL` | 29 |  |
| `SHL_ID_JOB04_SHIFT_BIT_SAINT` | 30 |  |
| `SHL_ID_JOB04_SHIFT_BIT_ATTACK` | 31 |  |
| `SHL_ID_JOB04_SHIFT_BIT_DEFENCE` | 32 |  |
| `SHL_ID_JOB04_SHIFT_BIT_IRON` | 33 |  |
| `SHL_ID_JOB04_SHIFT_BIT_RANGE` | 34 |  |
| `SHL_ID_JOB04_ENEGY_SPOT` | 35 |  |
| `SHL_ID_JOB04_SAINT_CIRCLE` | 36 |  |
| `SHL_ID_JOB08_CS12` | 37 |  |
| `SHL_ID_JOB03_NML2_HIBANA` | 38 |  |
| `SHL_ID_JOB08_CS11_SHOT` | 39 |  |
| `SHL_ID_JOB08_CS11_CONST` | 40 |  |
| `SHL_ID_JOB09_AVOID_ALCHEMY` | 41 |  |
| `SHL_ID_JOB09_CS03` | 42 |  |
| `SHL_ID_JOB09_CS04` | 43 |  |
| `SHL_ID_JOB09_CS07` | 44 |  |
| `SHL_ID_JOB09_CS05` | 45 |  |
| `SHL_ID_JOB09_CS06_LAND` | 46 |  |
| `SHL_ID_JOB09_CS06_AIR` | 47 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_SOLACE` | 48 |  |
| `SHL_ID_JOB04_SHIFT_BIT_SOLACE` | 49 |  |
| `SHL_ID_BLOOD_ORB` | 50 |  |
| `SHL_ID_JOB06_CS14` | 51 |  |
| `SHL_ID_JOB04_CS14` | 52 |  |
| `SHL_ID_JOB04_CS14_BIG` | 53 |  |
| `SHL_ID_JOB06_CS13` | 54 |  |
| `SHL_ID_JOB04_CS14_BIG_SECOND` | 55 |  |
| `SHL_ID_JOB09_CS10` | 56 |  |
| `SHL_ID_JOB04_CS12` | 57 |  |
| `SHL_ID_JOB05_CS12` | 58 |  |
| `SHL_ID_JOB08_CS05_HOMING` | 59 |  |
| `SHL_ID_JOB05_CS11` | 60 |  |
| `SHL_ID_JOB06_CS13_OBJ_HIT` | 61 |  |
| `SHL_ID_JOB10_ATTACK_BOOST` | 62 |  |
| `SHL_ID_JOB10_CS07_SET` | 63 |  |
| `SHL_ID_JOB10_CS05` | 64 |  |
| `SHL_ID_JOB10_CS05_LV2` | 65 |  |
| `SHL_ID_JOB10_CS06` | 66 |  |
| `SHL_ID_JOB10_CS07_CONST` | 67 |  |
| `SHL_ID_JOB10_CS07_CONST_BOOST` | 68 |  |
| `SHL_ID_JOB10_CS06_SE` | 69 |  |
| `SHL_ID_JOB10_CS06_LV2` | 70 |  |
| `SHL_ID_NOT_USE_03` | 71 |  |
| `SHL_ID_JOB10_SHIFT_BIT_STAMINA` | 72 |  |
| `SHL_ID_JOB10_SUP_LIMIT_BREAK` | 73 |  |
| `SHL_ID_JOB10_SUP_LIMIT_BREAK_EFECT` | 74 |  |
| `SHL_ID_JOB10_CS08_ITEM_SPHERE` | 75 |  |
| `SHL_ID_JOB10_NORMAL_SUPPORT` | 76 |  |
| `SHL_ID_JOB10_NORMAL_SUPPORT_BOOST` | 77 |  |
| `SHL_ID_JOB10_CS06_AULA` | 78 |  |
| `SHL_ID_JOB10_CS08` | 79 |  |
| `SHL_ID_JOB10_CS08_BOOST` | 80 |  |
| `SHL_ID_JOB10_CS07_SET_BOOST` | 81 |  |
| `SHL_ID_JOB10_OCD_REDIST_AURA` | 82 |  |
| `SHL_ID_NOT_USE_05` | 83 |  |
| `SHL_ID_SPIRIT_DRAGON_ATK_OM_SHL` | 84 |  |

### Readers

- `cHumanActEm011041Magic::init` (`recompilation/src/DD_ONLINE/prog/cHumanEnemyAction.cpp`)
- `cPlActWpnBow::checkJob03CS05Scale` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::MyDTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::newInstance` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createProperty` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createPropertyEffect` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getDTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getShlDTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::operator delete` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemy::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemy.cpp`)
- `cShlParamAlchemyCS03::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemy.cpp`)
- `cShlParamAlchemyObj::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemyObj.cpp`)
- `cShlParamAlchemyTrap::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemyTrap.cpp`)
- `cShlParamAlchemyTrapAttack::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemyTrap.cpp`)
- `cShlParamArrow::copy` (`recompilation/src/DD_ONLINE/prog/uShlArrow.cpp`)
- `cShlParamArrowInc::copy` (`recompilation/src/DD_ONLINE/prog/uShlArrow.cpp`)
- `cShlParamArrowRainCtrl::copy` (`recompilation/src/DD_ONLINE/prog/uShlArrowRainCtrl.cpp`)
- `cShlParamBakuensen::copy` (`recompilation/src/DD_ONLINE/prog/uShlBakuensen.cpp`)
- `cShlParamBreath::copy` (`recompilation/src/DD_ONLINE/prog/uShlBreath.cpp`)
- `cShlParamComponentCtrl::copy` (`recompilation/src/DD_ONLINE/prog/uShlComponentCtrl.cpp`)
- `cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::MyDTI cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::DTI` (`recompilation/src/DD_ONLINE/prog/uShlCondition.cpp`)
- and 107 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 329 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-shlparamlist.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rEffectProvider](../effect/rEffectProvider.md) (effect) | path: 167 references in 24 of 24 sampled files |
| loads or holds | [rObjCollision](../collision-and-physics/rObjCollision.md) (collision and physics) | path: 166 references in 24 of 24 sampled files |
| loads or holds | [rSoundBank](../sound/rSoundBank.md) (sound) | path: 161 references in 22 of 24 sampled files |
| loads or holds | [rSoundRequest](../sound/rSoundRequest.md) (sound) | path: 163 references in 23 of 24 sampled files |
| loads or holds | [rModel](../model-and-mesh/rModel.md) or [rMaterial](../texture-and-material/rMaterial.md) (model) | path: 9 references in 1 of 24 sampled files (`SHL/SHL_common_GR5/param/common.shl`); the path names a model folder, so the class is one of the two |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 325 loaded by the [harness](../../glossary.md#harness); 4 refused |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 56 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 141 in `lng_jpn.lrc` |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)); the paths inside are game paths without [extension](../../glossary.md#extension).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010103/obj/em/em010103/params/em_010103_00.shl` | 13,980 | `EM/EM010103/obj/em/em010103/params` |
| `nativePC/rom/SHL/SHL_job03_GR7/obj/pl/pl000000/param/shellparam/job03.shl` | 116,311 | `SHL/SHL_job03_GR7/obj/pl/pl000000/param/shellparam` |
| `base.arc:param\common` | 3,512 packed, 38,857 unpacked | `.` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010103/obj/em/em010103/params/em_010103_00.shl.json`](/client/02030004-v2/EM/EM010103/obj/em/em010103/params/em_010103_00.shl.json).
