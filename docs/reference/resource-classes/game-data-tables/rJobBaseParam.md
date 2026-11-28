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
| Header | `recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.h` (the class); `nJobParam::cJobInfo` in `nJobParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trip](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<nJobParam::cJobInfo>::load` (0x1962ce0), the default `loadCore` (0x1962e20), then `rJobBaseParam::loadData` (0x6b350, approximate) per record, 95 bytes on disk (the one file: 9 records, 863 bytes), every field of `cJobInfo` in member order:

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

`nativePC/rom/base/obj/pl/pl000000/param/jobleveluptbl/base.jobbase` (863 bytes): 9 records of `nJobParam::cJobInfo` (112 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rJobBaseParam` holds its data in, from the DWARF layout records: 2 types with 45 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cContextPlayerInfo::applyAbility` (`shared/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcBadStatus` (`shared/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcGoodStatus` (`shared/cContextPlayerInfo.cpp`)
- `cNetGameServer::copyJobData` (`shared/cNetGameServer.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rTbl2.cpp`)
- `getDataNum` (`shared/rTbl2.cpp`)
- `load` (`shared/rTbl2.cpp`)
- `loadCore` (`shared/rTbl2.cpp`)
- `nJobParam::cJobInfo::MyDTI::newInstance` (`shared/nJobParam.cpp`)
- `sGame::createHumanParam` (`shared/sGame.cpp`)
- `sNpcManager::calcJobParam` (`rLayout/sNpcManager.cpp`)
- `save` (`derived/rJobBaseParam.save.cpp`)
- `uGUIArisenCard::initStatus` (`shared/uGUIArisenCard.cpp`)
- `uGUIBase::setExpGauge` (`shared/uGUIBase.cpp`)
- `~rTbl2` (`shared/rTbl2.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
