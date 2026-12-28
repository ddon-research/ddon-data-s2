---
status: reconstructed
---

# rNamedParam

Stat sheets keyed by id: each record gives an HP rate, experience, physical and magic attack and defence (base and weapon), guard, the endurances against shrink, blow, down and shake, and an ailment damage *(the purpose is [inferred](../../glossary.md#inferred) from the member and file names, `named_param`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ndp` |
| Version | `u32` at 0x0 = 5 (`getDataVersion()`, `cNamedParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5b413821` |
| [Base chain](../../glossary.md#base-chain) | `rNamedParam : rTbl2<cNamedParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNamedParam.h`](/recompilation/src/DD_ONLINE/prog/rNamedParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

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

`nativePC/rom/game_common/param/named_param.ndp` (63,404 bytes): 1174 records of `cNamedParam` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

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

The first 8 of 24 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 28,176 values compared.

## Data model

The named variants of enemies ("Bounty", "Training", "Final Training", "Treasure Guard", "Mutated", "Dangerous"): each [`cNamedParam`](../../data-classes/game-data-tables/cNamedParam.md) gives the name, how it joins the enemy's own (`NAMED_TYPE`: prefix, suffix, replace) and the variant's stats as percentages of the enemy's, 100 being unchanged. `sSetManager::getNamedData` finds a record by its id. See [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rNamedParam` holds its data in: 2 types with 24 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNamedParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cNamedParam`](../../data-classes/game-data-tables/cNamedParam.md) | The 1,174 named variants every enemy may take. | `MtObject` | 24 |
| `rNamedParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rNamedParam`

No data members.

### Nested types

#### `rNamedParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cNamedParam` | 24 | 64 | [`cNamedParam`](../../data-classes/game-data-tables/cNamedParam.md) |

### Readers

- `cCycle04QuestManager::cCycle04QuestManager` (`recompilation/src/DD_ONLINE/prog/cCycle04QuestManager.cpp`)
- `cCycle04QuestManager::getRaidBossEnemyParam` (`recompilation/src/DD_ONLINE/prog/cCycle04QuestManager.cpp`)
- `cpEmParamCtrl::calcDownMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcHpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcOcdEnduranceMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcShakeMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `sQuestManagerExt::getRaidBossEnemyParam` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sSetManager::getNamedData` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::getNamedMessage` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- `sSetManager::loadCmnResource` (`recompilation/src/DD_ONLINE/prog/sSetManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNamedParam`, which the export leaves out
- `uCharacter::getNamedParam` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)
- `uCharacter::makeOcdAttackInfoCom` (`recompilation/src/DD_ONLINE/prog/uCharacter.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,174 records of `cNamedParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 28,176 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1,174 | 1,174 | 1,174 | 1,174 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.ndp` | 1 | 1,174 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 1,174 | 1,174 | `47` | `1713` | `1000` (1), `1001` (1), `1002` (1) |
| `mType` | 0xc | 1,174 | 4 | `1` | `4` | `2` (760), `4` (349), `3` (61) |
| `mHpRate` | 0x10 | 1,174 | 49 | `20` | `1000` | `100` (669), `110` (76), `80` (63) |
| `mExperience` | 0x14 | 1,174 | 16 | `0` | `1000` | `100` (679), `0` (267), `200` (155) |
| `mAttackBasePhys` | 0x16 | 1,174 | 37 | `0` | `380` | `100` (775), `110` (112), `120` (85) |
| `mAttackWepPhys` | 0x18 | 1,174 | 16 | `0` | `150` | `100` (1,129), `120` (20), `110` (4) |
| `mDefenceBasePhys` | 0x1a | 1,174 | 30 | `25` | `1000` | `100` (994), `60` (37), `80` (28) |
| `mDefenceWepPhys` | 0x1c | 1,174 | 13 | `50` | `1000` | `100` (1,146), `300` (8), `120` (4) |
| `mAttackBaseMagic` | 0x1e | 1,174 | 32 | `15` | `500` | `100` (887), `120` (75), `110` (49) |
| `mAttackWepMagic` | 0x20 | 1,174 | 14 | `45` | `150` | `100` (1,140), `120` (15), `104` (3) |
| `mDefenceBaseMagic` | 0x22 | 1,174 | 28 | `25` | `1000` | `100` (975), `60` (37), `80` (31) |
| `mDefenceWepMagic` | 0x24 | 1,174 | 14 | `50` | `1000` | `100` (1,142), `300` (11), `80` (6) |
| `mPower` | 0x26 | 1,174 | 1 | `100` | `100` | `100` (1,174) |
| `mGuardDefenceBase` | 0x28 | 1,174 | 2 | `100` | `120` | `100` (1,173), `120` (1) |
| `mGuardDefenceWep` | 0x2a | 1,174 | 1 | `100` | `100` | `100` (1,174) |
| `mShrinkEnduranceMain` | 0x2c | 1,174 | 32 | `10` | `1000` | `100` (942), `200` (53), `150` (24) |
| `mBlowEnduranceMain` | 0x2e | 1,174 | 30 | `10` | `1000` | `100` (958), `200` (53), `150` (24) |
| `mDownEnduranceMain` | 0x30 | 1,174 | 30 | `5` | `1000` | `100` (956), `125` (26), `200` (25) |
| `mShakeEnduranceMain` | 0x32 | 1,174 | 32 | `10` | `1000` | `100` (934), `120` (37), `75` (36) |
| `mHpSub` | 0x34 | 1,174 | 37 | `0` | `1000` | `100` (913), `200` (43), `50` (29) |
| `mShrinkEnduranceSub` | 0x36 | 1,174 | 30 | `10` | `1000` | `100` (1,019), `200` (46), `150` (17) |
| `mBlowEnduranceSub` | 0x38 | 1,174 | 30 | `10` | `1000` | `100` (1,028), `200` (44), `150` (16) |
| `mOcdEndurance` | 0x3a | 1,174 | 29 | `10` | `700` | `100` (958), `150` (67), `200` (23) |
| `mAilmentDamage` | 0x3c | 1,174 | 22 | `10` | `350` | `100` (1,007), `150` (57), `30` (39) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/named_param.ndp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/named_param.ndp` | 63,404 | `game_common/param` |
| `game_common.arc:param\named_param` | 6,824 packed, 63,404 unpacked | rom root |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/named_param.ndp.json`](/client/02030004-v2/game_common/param/named_param.ndp.json).
