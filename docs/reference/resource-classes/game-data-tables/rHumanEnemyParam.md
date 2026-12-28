---
status: reconstructed
---

# rHumanEnemyParam

The stats of a human enemy (an enemy built like a player character, under `obj/hmem`), one record per level: level, HP, attack and defence with their weapon parts, strength, stun power, constitution, the elemental and ailment resistances, guard values and a territory timer *([inferred](../../glossary.md#inferred) from the member and file names)*. NPC job files in `npc_common.arc` use the class too.

## At a glance

| | |
| --- | --- |
| Extension | `.hmeparam` |
| Version | `u32` at 0x0 = 10 (`getDataVersion()`, `cHumanEnemyParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x49da82ca` |
| [Base chain](../../glossary.md#base-chain) | `rHumanEnemyParam : rTbl2<cHumanEnemyParam> : rTbl2Base : cResource : MtObject`; the record `cHumanEnemyParam : nJobParam::cJobInfo` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rHumanEnemyParam.h`](/recompilation/src/DD_ONLINE/prog/rHumanEnemyParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 76 loose files; 76 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 76 of 76 files |
| Save | own 0; derived 76 of 76 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cHumanEnemyParam>::load` (0x1a947e0), the default `loadCore` (0x1a948f0), then `rHumanEnemyParam::loadData` (0x67ec00, a [proven body](../../glossary.md#body): its one-byte reads are inlined buffer reads, rendered as such) per record, 92 bytes on disk (`em011000.hmeparam`: 14 records, 1,296 bytes; `em011033`: 12 records, 1,112 bytes; `em011001`: 17 records, 1,572 bytes). It fills part of the inherited `nJobParam::cJobInfo` and then the class's own fields, interleaved:

1. `mLv_pri` (`u16`, 0x8);
2. ten `u32`: `mMaxHp` (0x70), `mAtk_pri` (0x18), `mWepAtk` (0x78), `mDef_pri` (0x1c), `mMAtk_pri` (0x20), `mWepMAtk` (0x7c), `mMDef_pri` (0x24), `mStrength_pri` (0x28), `mStanPower_pri` (0x34), `mConstitution_pri` (0x38);
3. five `s16` elemental resistances, `mFireResist_pri` to `mDarkResist_pri` (0x48 to 0x50);
4. twenty-five `u8` resistances, `mSpreadResist_pri` to `mMDefDownResist_pri` (0x52 to 0x6a), in member order;
5. `mGuardDef` (`u32`, 0x74), `mReturnTerritoryContTime` (`f32`, 0x84), `mBeardownEffective` (`u8`, 0x88), `mGuardCounterCnt` (`u32`, 0x80);
6. `mErosionResist_pri` and `mItemSealResist_pri` (`u8`, 0x6b, 0x6c).

`cJobInfo`'s `mExp_pri`, `mDownPower_pri`, `mShakePower_pri`, `mGuts_pri` and `mJobPoint_pri` are not read: [rJobBaseParam](rJobBaseParam.md) reads the whole `cJobInfo`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam` (1,296 bytes): 14 records of `cHumanEnemyParam` (144 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mMaxHp` | `mGuardDef` | `mWepAtk` | `mWepMAtk` | `mGuardCounterCnt` | `mReturnTerritoryContTime` | `mBeardownEffective` |
| --- | --- | --- | --- | --- | --- | --- |
| 330 | 5000 | 120 | 120 | 0 | 5400 | 0 |
| 495 | 5000 | 168 | 168 | 0 | 5400 | 0 |
| 660 | 5000 | 231 | 231 | 0 | 5400 | 0 |
| 990 | 5000 | 372 | 372 | 0 | 5400 | 0 |
| 1320 | 5000 | 533 | 533 | 0 | 5400 | 0 |

## Data model

A human enemy's stats by level: each [`cHumanEnemyParam`](../../data-classes/game-data-tables/cHumanEnemyParam.md) is a whole player-style [`nJobParam::cJobInfo`](../../data-classes/game-data-tables/nJobParam.cJobInfo.md) (attack, defence, every resistance) plus the enemy's HP, guard and weapon power. 76 files, 924 records. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rHumanEnemyParam` holds its data in: 3 types with 52 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rHumanEnemyParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cHumanEnemyParam`](../../data-classes/game-data-tables/cHumanEnemyParam.md) | One record per level, in each human enemy's (and NPC job's) parameter file. | `nJobParam::cJobInfo` | 7 |
| `rHumanEnemyParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rHumanEnemyParam`

No data members.

### Nested types

#### `rHumanEnemyParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cHumanEnemyParam` | 7 | 144 | [`cHumanEnemyParam`](../../data-classes/game-data-tables/cHumanEnemyParam.md) |
| `nJobParam::cJobInfo` | 45 | 112 | [`nJobParam::cJobInfo`](../../data-classes/game-data-tables/nJobParam.cJobInfo.md) |

### Readers

- `cContextPlayerInfo::applyAbility` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcBadStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcGoodStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::reset` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cEnemyThinkName::cEnemyThink::checkEmLevel` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cNetGameServer::copyJobData` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cNetGameServer::updatePawnLvup` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_ABILITY_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_NORMAL_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_ABILITY_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_LEARN_SKILL_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `rJobBaseParam::loadData` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `sNpcManager::calcJobParam` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::createResource` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyParam`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJobBaseParam`, which the export leaves out
- `uControlNpc::setJobParam` (`recompilation/src/DD_ONLINE/prog/uControlNpc.cpp`)
- `uGUIArisenCard::initStatus` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCard.cpp`)
- and 11 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 924 records of `cHumanEnemyParam` in 76 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 76 | 924 | 3 | 12 | 17 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/hmem/em#/params/*.hmeparam` | 56 | 736 |
| `nativePC/rom/npc/npc_common/obj/npc/*.hmeparam` | 20 | 188 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMaxHp` | 0x70 | 924 | 264 | `162` | `65000` | `2976` (32), `4092` (23), `2884` (20) |
| `mGuardDef` | 0x74 | 924 | 17 | `0` | `5000` | `5000` (736), `0` (155), `484` (6) |
| `mWepAtk` | 0x78 | 924 | 109 | `23` | `3360` | `168` (58), `372` (58), `533` (58) |
| `mWepMAtk` | 0x7c | 924 | 114 | `0` | `3319` | `231` (59), `168` (58), `372` (58) |
| `mGuardCounterCnt` | 0x80 | 924 | 5 | `0` | `9` | `3` (803), `0` (56), `6` (41) |
| `mReturnTerritoryContTime` | 0x84 | 924 | 1 | `5400` | `5400` | `5400` (924) |
| `mBeardownEffective` | 0x88 | 924 | 1 | `0` | `0` | `0` (924) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 76 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 4 hits in 4 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 50 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam` | 1,296 | `EM/EM011000/obj/hmem/em011000/params` |
| `nativePC/rom/EM/EM011071/obj/hmem/em011001/params/em011001.hmeparam` | 1,572 | `EM/EM011071/obj/hmem/em011001/params` |
| `npc/npc_common.arc:obj\npc\npcjob01` | 448 packed, 1,480 unpacked | `npc` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam.json`](/client/02030004-v2/EM/EM011000/obj/hmem/em011000/params/em011000.hmeparam.json).
