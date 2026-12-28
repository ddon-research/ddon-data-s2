---
status: reconstructed
---

# rJobBaseParam

The base stats of the player's jobs: each record is a whole `nJobParam::cJobInfo`, with level, experience, attack and defence, strength, down, shake and stun power, constitution, guts, job points and every resistance. The one file, `base.jobbase` under `param/jobleveluptbl`, holds nine records *([inferred](../../glossary.md#inferred) from the member and file names; that the nine records are the nine jobs is not traced)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jobbase` |
| Version | `u32` at 0x0 = 263 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x2ccce2fb` |
| [Base chain](../../glossary.md#base-chain) | `rJobBaseParam : rTbl2<nJobParam::cJobInfo> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.h`](/recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.h) (the class); `nJobParam::cJobInfo` in `nJobParam.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<nJobParam::cJobInfo>::load` (0x1962ce0), the default `loadCore` (0x1962e20), then `rJobBaseParam::loadData` (0x6b350, a [proven body](../../glossary.md#body)) per record, 95 bytes on disk (the one file: 9 records, 863 bytes), every field of `cJobInfo` in member order:

| Fields | Type | Offset in `cJobInfo` |
| --- | --- | --- |
| `mLv_pri` | `u16` | 0x8 |
| `mExp_pri` | `u64` | 0x10 |
| `mAtk_pri`, `mDef_pri`, `mMAtk_pri`, `mMDef_pri`, `mStrength_pri`, `mDownPower_pri`, `mShakePower_pri`, `mStanPower_pri`, `mConstitution_pri`, `mGuts_pri` | `u32` x 10 | 0x18 to 0x3c |
| `mJobPoint_pri` | `u64` | 0x40 |
| `mFireResist_pri` to `mDarkResist_pri` | `s16` x 5 | 0x48 to 0x50 |
| `mSpreadResist_pri` to `mItemSealResist_pri` | `u8` x 27 | 0x52 to 0x6c |

No `save` of its own; the reconstruction's derived save inverts `loadData`. [rHumanEnemyParam](rHumanEnemyParam.md) derives its record from `cJobInfo` and reads part of it; the per-level gains are in [rJobLevelUpTbl2](rJobLevelUpTbl2.md), beside this file.

## Sample values

`nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/base.jobbase` (863 bytes): 9 records of `nJobParam::cJobInfo` (112 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mLv_pri` | 0 | 0 | 0 | 0 | 0 |
| `mExp_pri` | 0 | 0 | 0 | 0 | 0 |
| `mAtk_pri` | 27 | 27 | 30 | 0 | 18 |
| `mDef_pri` | 6 | 3 | 6 | 3 | 27 |
| `mMAtk_pri` | 0 | 0 | 0 | 24 | 18 |
| `mMDef_pri` | 6 | 6 | 9 | 30 | 30 |
| `mStrength_pri` | 27 | 30 | 30 | 18 | 27 |
| `mDownPower_pri` | 30 | 30 | 30 | 30 | 30 |

The first 8 of 45 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON names none of the printed members: not compared.

## Data model

The jobs' starting stats: nine [`nJobParam::cJobInfo`](../../data-classes/game-data-tables/nJobParam.cJobInfo.md) records, the class human enemies' stats build on. Every resistance is 0 and down, shake power and guts are the same for all nine. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rJobBaseParam` holds its data in: 2 types with 45 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rJobBaseParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`nJobParam::cJobInfo`](../../data-classes/game-data-tables/nJobParam.cJobInfo.md) | Nine base records, one per job. | `MtObject` | 45 |
| `rJobBaseParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rJobBaseParam`

No data members.

### Nested types

#### `rJobBaseParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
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
- `sGame::createHumanParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sNpcManager::calcJobParam` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJobBaseParam`, which the export leaves out
- `uControlNpc::setJobParam` (`recompilation/src/DD_ONLINE/prog/uControlNpc.cpp`)
- `uGUIArisenCard::initStatus` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCard.cpp`)
- `uGUIBase::setExpGauge` (`recompilation/src/DD_ONLINE/prog/uGUIBase.cpp`)
- `uGUICharacter::setupAbilityInfo` (`recompilation/src/DD_ONLINE/prog/uGUICharacter.cpp`)
- and 8 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 9 records of `nJobParam::cJobInfo` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 0 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 9 | 9 | 9 | 9 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl#/param/jobleveluptbl/*.jobbase` | 1 | 9 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv_pri` | 0x8 | 9 | 1 | `0` | `0` | `0` (9) |
| `mExp_pri` | 0x10 | 9 | 1 | `0` | `0` | `0` (9) |
| `mAtk_pri` | 0x18 | 9 | 4 | `0` | `30` | `0` (3), `18` (2), `27` (2) |
| `mDef_pri` | 0x1c | 9 | 5 | `3` | `30` | `3` (4), `6` (2), `27` (1) |
| `mMAtk_pri` | 0x20 | 9 | 5 | `0` | `30` | `0` (5), `18` (1), `24` (1) |
| `mMDef_pri` | 0x24 | 9 | 6 | `3` | `30` | `27` (2), `30` (2), `6` (2) |
| `mStrength_pri` | 0x28 | 9 | 3 | `18` | `30` | `30` (5), `27` (3), `18` (1) |
| `mDownPower_pri` | 0x2c | 9 | 1 | `30` | `30` | `30` (9) |
| `mShakePower_pri` | 0x30 | 9 | 1 | `30` | `30` | `30` (9) |
| `mStanPower_pri` | 0x34 | 9 | 3 | `1` | `10` | `1` (5), `10` (3), `9` (1) |
| `mConstitution_pri` | 0x38 | 9 | 6 | `9` | `30` | `9` (4), `18` (1), `21` (1) |
| `mGuts_pri` | 0x3c | 9 | 1 | `50` | `50` | `50` (9) |
| `mJobPoint_pri` | 0x40 | 9 | 1 | `0` | `0` | `0` (9) |
| `mFireResist_pri` | 0x48 | 9 | 1 | `0` | `0` | `0` (9) |
| `mIceResist_pri` | 0x4a | 9 | 1 | `0` | `0` | `0` (9) |
| `mThunderResist_pri` | 0x4c | 9 | 1 | `0` | `0` | `0` (9) |
| `mHolyResist_pri` | 0x4e | 9 | 1 | `0` | `0` | `0` (9) |
| `mDarkResist_pri` | 0x50 | 9 | 1 | `0` | `0` | `0` (9) |
| `mSpreadResist_pri` | 0x52 | 9 | 1 | `0` | `0` | `0` (9) |
| `mFreezeResist_pri` | 0x53 | 9 | 1 | `0` | `0` | `0` (9) |
| `mShockResist_pri` | 0x54 | 9 | 1 | `0` | `0` | `0` (9) |
| `mAbsorbResist_pri` | 0x55 | 9 | 1 | `0` | `0` | `0` (9) |
| `mDarkElmResist_pri` | 0x56 | 9 | 1 | `0` | `0` | `0` (9) |
| `mPoisonResist_pri` | 0x57 | 9 | 1 | `0` | `0` | `0` (9) |
| `mSlowResist_pri` | 0x58 | 9 | 1 | `0` | `0` | `0` (9) |
| `mSleepResist_pri` | 0x59 | 9 | 1 | `0` | `0` | `0` (9) |
| `mStunResist_pri` | 0x5a | 9 | 3 | `3` | `10` | `10` (3), `3` (3), `5` (3) |
| `mWetResist_pri` | 0x5b | 9 | 1 | `0` | `0` | `0` (9) |
| `mOilResist_pri` | 0x5c | 9 | 1 | `0` | `0` | `0` (9) |
| `mSealResist_pri` | 0x5d | 9 | 1 | `0` | `0` | `0` (9) |
| `mCurseResist_pri` | 0x5e | 9 | 1 | `0` | `0` | `0` (9) |
| `mSoftResist_pri` | 0x5f | 9 | 1 | `0` | `0` | `0` (9) |
| `mStoneResist_pri` | 0x60 | 9 | 1 | `0` | `0` | `0` (9) |
| `mGoldResist_pri` | 0x61 | 9 | 1 | `0` | `0` | `0` (9) |
| `mFireReduceResist_pri` | 0x62 | 9 | 1 | `0` | `0` | `0` (9) |
| `mIceReduceResist_pri` | 0x63 | 9 | 1 | `0` | `0` | `0` (9) |
| `mThunderReduceResist_pri` | 0x64 | 9 | 1 | `0` | `0` | `0` (9) |
| `mHolyReduceResist_pri` | 0x65 | 9 | 1 | `0` | `0` | `0` (9) |
| `mDarkReduceResist_pri` | 0x66 | 9 | 1 | `0` | `0` | `0` (9) |
| `mAtkDownResist_pri` | 0x67 | 9 | 1 | `0` | `0` | `0` (9) |
| `mDefDownResist_pri` | 0x68 | 9 | 1 | `0` | `0` | `0` (9) |
| `mMAtkDownResist_pri` | 0x69 | 9 | 1 | `0` | `0` | `0` (9) |
| `mMDefDownResist_pri` | 0x6a | 9 | 1 | `0` | `0` | `0` (9) |
| `mErosionResist_pri` | 0x6b | 9 | 1 | `0` | `0` | `0` (9) |
| `mItemSealResist_pri` | 0x6c | 9 | 1 | `0` | `0` | `0` (9) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/base.jobbase`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/base.jobbase` | 863 | `base/obj/pl/pl000000/param/jobleveluptbl` |
| `base.arc:obj\pl\pl000000\param\jobleveluptbl\base` | 136 packed, 863 unpacked | `.` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/jobleveluptbl/base.jobbase.json`](/client/02030004-v2/base/obj/pl/pl000000/param/jobleveluptbl/base.jobbase.json).
