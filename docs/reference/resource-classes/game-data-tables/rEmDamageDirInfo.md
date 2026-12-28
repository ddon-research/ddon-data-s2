---
status: reconstructed
---

# rEmDamageDirInfo

How an enemy category turns when it takes a damage reaction: per category and reaction type, how the direction is judged, whether it is adjusted, and which of the [rDmVecWeightParam](rDmVecWeightParam.md) weight terms apply *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.edv` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cEmDamageDirInfo::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x1424c8ef` |
| [Base chain](../../glossary.md#base-chain) | `rEmDamageDirInfo : rTbl2<cEmDamageDirInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmDamageDirInfo.h`](/recompilation/src/DD_ONLINE/prog/rEmDamageDirInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 2 of 2 files |
| Save | own 0; derived 2 of 2 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmDamageDirInfo>::load` (0x1a86160), the default `loadCore` (0x1a86270), then `rEmDamageDirInfo::loadData` (0x665fa0, recorded) per record, 17 bytes on disk (both samples: 153 records, 2,609 bytes), in member order:

| Field | Type | Offset in `cEmDamageDirInfo` |
| --- | --- | --- |
| `mEmCategory` | `u32` | 0x8 |
| `mDmReactionType` | `u32` | 0xc |
| `mDirJudgeType` | `u32` | 0x10 |
| `mIsAdjustDir` | `bool` | 0x14 |
| `mIsWeightSpeedXZ`, `mIsWeightSpeedY`, `mIsWeightAccXZ`, `mIsWeightAccY` | `bool` | 0x15 to 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/emDamageDirInfo.edv` (2,609 bytes): 153 records of `cEmDamageDirInfo` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mEmCategory` | `mDmReactionType` | `mDirJudgeType` | `mIsAdjustDir` | `mIsWeightSpeedXZ` | `mIsWeightSpeedY` | `mIsWeightAccXZ` | `mIsWeightAccY` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 1 | true | true | true | true | true |
| 0 | 1 | 1 | true | true | true | true | true |
| 0 | 2 | 1 | true | true | true | true | true |
| 0 | 3 | 0 | true | true | true | true | true |
| 0 | 4 | 1 | true | true | true | true | true |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 1,224 values compared.

## Data model

An `rEmDamageDirInfo` (`emDamageDirInfo.edv`, two copies) holds, per enemy body class (`nEnemy::EM_CLASS_TYPE`: two-legged, four-legged, flying, floating, human, ...) and per reaction (`SHRINK_BLOW_TYPE`, ground and air), how the reaction's direction is judged and whether its speed and acceleration scale with the unit's weight ([rDmVecWeightParam](rDmVecWeightParam.md)). `sObjCollision::getEmDamageDirBlowInfo`, `getEmDamageDirShrinkInfo` and `getEmDamageDirStormInfo` read it.

<!-- data-model:generated begin -->
The classes `rEmDamageDirInfo` holds its data in: 2 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmDamageDirInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmDamageDirInfo`](../../data-classes/game-data-tables/cEmDamageDirInfo.md) | For one body class and reaction, how the direction is judged and which motion terms scale with weight. | `MtObject` | 8 |
| `rEmDamageDirInfo::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmDamageDirInfo`

No data members.

### Nested types

#### `rEmDamageDirInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmDamageDirInfo` | 8 | 32 | [`cEmDamageDirInfo`](../../data-classes/game-data-tables/cEmDamageDirInfo.md) |

### Readers

- `cEmActDamageBase::isAdjustDmDir` (`recompilation/src/DD_ONLINE/prog/cEnemyAction.cpp`)
- `cEmActDamageBase::setVelocityDefault` (`recompilation/src/DD_ONLINE/prog/cEnemyAction.cpp`)
- `cEmActDamageBase::setVelocityFromDamageVec` (`recompilation/src/DD_ONLINE/prog/cEnemyAction.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getEmDamageDirBlowInfo` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getEmDamageDirShrinkInfo` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getEmDamageDirStormInfo` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmDamageDirInfo`, which the export leaves out
- `uEnemy::decideDamageReaction` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::isEnableStorm` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 306 records of `cEmDamageDirInfo` in 2 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2,448 values compared in 2 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 306 | 153 | 153 | 153 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.edv` | 1 | 153 |
| `nativePC/rom/game_common/obj/em/emParams/*.edv` | 1 | 153 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmCategory` | 0x8 | 306 | 11 | `0` | `12` | `0` (28), `1` (28), `2` (28) |
| `mDmReactionType` | 0xc | 306 | 14 | `0` | `262` | `0` (22), `1` (22), `2` (22) |
| `mDirJudgeType` | 0x10 | 306 | 3 | `0` | `3` | `0` (264), `1` (34), `3` (8) |
| `mIsAdjustDir` | 0x14 | 306 | 2 |  |  | `false` (202), `true` (104) |
| `mIsWeightSpeedXZ` | 0x15 | 306 | 2 |  |  | `false` (188), `true` (118) |
| `mIsWeightSpeedY` | 0x16 | 306 | 2 |  |  | `false` (188), `true` (118) |
| `mIsWeightAccXZ` | 0x17 | 306 | 2 |  |  | `false` (188), `true` (118) |
| `mIsWeightAccY` | 0x18 | 306 | 2 |  |  | `false` (188), `true` (118) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/emDamageDirInfo.edv`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/emDamageDirInfo.edv` | 2,609 | `em_common/obj/em/emParams` |
| `nativePC/rom/game_common/obj/em/emParams/emDamageDirInfo.edv` | 2,609 | `game_common/obj/em/emParams` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/emDamageDirInfo.edv.json`](/client/02030004-v2/em_common/obj/em/emParams/emDamageDirInfo.edv.json).
