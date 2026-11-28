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
| Header | `recompilation/src/DD_ONLINE/prog/rNamedParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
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

`nativePC/rom/game_common/param/named_param.ndp` (63,404 bytes): 1174 records of `cNamedParam` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rNamedParam` holds its data in, from the DWARF layout records: 2 types with 24 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cCycle04QuestManager::cCycle04QuestManager` (`shared/cCycle04QuestManager.cpp`)
- `cCycle04QuestManager::getRaidBossEnemyParam` (`shared/cCycle04QuestManager.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rNamedParam/rNamedParam.cpp`)
- `getDataNum` (`rNamedParam/rNamedParam.cpp`)
- `load` (`rNamedParam/rNamedParam.cpp`)
- `loadCore` (`rNamedParam/rNamedParam.cpp`)
- `sQuestManagerExt::getRaidBossEnemyParam` (`shared/sQuestManagerExt.cpp`)
- `sSetManager::getNamedData` (`shared/sSetManager.cpp`)
- `sSetManager::getNamedMessage` (`shared/sSetManager.cpp`)
- `save` (`derived/rNamedParam.save.cpp`)
- `uCharacter::getNamedParam` (`shared/uCharacter.cpp`)
- `~rTbl2` (`rNamedParam/rNamedParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
