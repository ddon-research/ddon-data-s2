---
status: reconstructed
---

# rOcdStatusParamRes

How each "Ocd" state behaves on a character: each record gives an Ocd id, whether it takes effect, its endurance, whether it recovers over time, its active time, its cure wait and cure value, and two free parameters. Enemies carry one file each, and the player and enemy commons one each *(the purpose is [inferred](../../glossary.md#inferred) from the member names; what "Ocd" stands for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.osp` |
| Version | `u32` at 0x0 = 23 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x7f9fe4e7` |
| [Base chain](../../glossary.md#base-chain) | `rOcdStatusParamRes : rTbl2<cOcdStatusParamRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOcdParam.h`](/recompilation/src/DD_ONLINE/prog/rOcdParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 376 loose files; 376 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 376 of 376 files |
| Save | own 0; derived 376 of 376 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdStatusParamRes>::load` (0x1aa9ca0), the default `loadCore` (0x1aa9db0), then `rOcdStatusParamRes::loadData` (0x6c5b50) per record, 30 bytes on disk (`em010100_status.osp`: 74 records, 2,228 bytes; of 64 sampled files, 50 hold 74 records and 14 hold 75):

| Field | On disk | Offset in `cOcdStatusParamRes` |
| --- | --- | --- |
| `mOcdUID` | `u32` | 0x8 |
| `mIsEffective` | `u8`, nonzero is true | 0xc |
| `mEndurance` | `f32`, through `setEndurance` | 0x10 |
| `mIsTimeRecover` | `u8`, nonzero is true | 0x14 |
| `mActiveTime` | `f32`, through `setActiveTime` | 0x18 |
| `mCureWaitTime` | `f32` | 0x1c |
| `mCureValue` | `f32`, through `setCureValue` | 0x20 |
| `mFreeParam0` | `f32`, through `setFreeParam0` | 0x24 |
| `mFreeParam1` | `f32`, through `setFreeParam1` | 0x28 |

Each setter (`cOcdStatusParamRes::setEndurance` at 0x3a90d0, `setActiveTime` 0x3a90e0, `setCureValue` 0x3a90f0, `setFreeParam0` 0x3a9100, `setFreeParam1` 0x3a9110, all proven bodies) stores the value twice: in the field and in its `…CheatCheck` copy (0x2c to 0x3c). The five copies are not on disk.

The class shares `rOcdParam.h` with [rOcdImmuneParamRes](rOcdImmuneParamRes.md). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_status.osp` (2,228 bytes): 74 records of `cOcdStatusParamRes` (64 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 1 | 2 | 3 | 4 | 5 |
| `mIsEffective` | true | true | true | true | true |
| `mEndurance` | 1000 | 1000 | 1000 | 1000 | 1000 |
| `mIsTimeRecover` | true | true | true | true | true |
| `mActiveTime` | 60 | 60 | 60 | 60 | 60 |
| `mCureWaitTime` | 5 | 5 | 5 | 5 | 5 |
| `mCureValue` | 0.5 | 0.5 | 0.5 | 0.5 | 0.5 |
| `mFreeParam0` | 0.3 | -0.3 | 0.3 | -0.3 | 1 |

The first 8 of 14 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 666 values compared.

## Data model

How each condition behaves on one character: one [`cOcdStatusParamRes`](../../data-classes/game-data-tables/cOcdStatusParamRes.md) per condition id, with whether it takes effect, its buildup, duration and cure; 376 files (each enemy, the player and the enemy commons). See [Object conditions](../../../explanation/resources/object-conditions.md).

<!-- data-model:generated begin -->
The classes `rOcdStatusParamRes` holds its data in: 2 types with 14 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOcdStatusParamRes.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOcdStatusParamRes`](../../data-classes/game-data-tables/cOcdStatusParamRes.md) | One record per condition, per character (376 files). | `MtObject` | 14 |
| `rOcdStatusParamRes::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rOcdStatusParamRes`

No data members.

### Nested types

#### `rOcdStatusParamRes::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOcdStatusParamRes` | 14 | 64 | [`cOcdStatusParamRes`](../../data-classes/game-data-tables/cOcdStatusParamRes.md) |

### Readers

- `cContextPlayerInfo::calcBadStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::calcGoodStatus` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cOcdBase::setStatusParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cOcdInfo::setStatusParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdInfo.cpp`)
- `cOcdStatusParam::setParamFromRes` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cpEmParamCtrl::calcOcdEnduranceMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpOcdCtrl::getOcdStatusParamResData` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::setStatusCommonParamRes` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::setStatusParamRes` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::setupStatusParam` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `sObjCondition::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::getOcdStatusCommonRes` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sPlayerManager::getOcdStatusParamRes` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::loadResource` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdStatusParamRes`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)
- `uHumanEnemy::setupBeforeContext` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 27,893 records of `cOcdStatusParamRes` in 376 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 251,037 values compared in 376 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 376 | 27,893 | 74 | 74 | 75 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.osp` | 302 | 22,403 |
| `nativePC/rom/EM/EM#/obj/hmem/ocd/*.osp` | 56 | 4,144 |
| `nativePC/rom/EM/EM#/obj/em/emEnvCommon/params/*.osp` | 13 | 975 |
| `nativePC/rom/Human/obj/pl/pl#/param/ocdparam/*.osp` | 2 | 149 |
| `nativePC/rom/em_common/obj/em/emParams/*.osp` | 2 | 148 |
| `nativePC/rom/em_common/obj/hmem/ocd/*.osp` | 1 | 74 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 0x8 | 27,893 | 75 | `1` | `16387` | `1` (376), `10` (376), `11` (376) |
| `mIsEffective` | 0xc | 27,893 | 2 |  |  | `false` (14,822), `true` (13,071) |
| `mEndurance` | 0x10 | 27,893 | 29 | `-1` | `100000` | `1000` (17,974), `0` (2,118), `2000` (1,714) |
| `mIsTimeRecover` | 0x14 | 27,893 | 2 |  |  | `true` (18,805), `false` (9,088) |
| `mActiveTime` | 0x18 | 27,893 | 29 | `-9999` | `604800` | `60` (9,235), `120` (7,457), `0` (3,263) |
| `mCureWaitTime` | 0x1c | 27,893 | 5 | `-1` | `10` | `5` (17,134), `10` (6,773), `0` (3,168) |
| `mCureValue` | 0x20 | 27,893 | 4 | `-1` | `5` | `0.5` (23,905), `0` (3,613), `-1` (371) |
| `mFreeParam0` | 0x24 | 27,893 | 36 | `-9999` | `9999` | `0` (8,466), `45` (2,770), `0.5` (1,572) |
| `mFreeParam1` | 0x28 | 27,893 | 27 | `-9999` | `9999` | `0` (17,159), `1` (3,624), `-9999` (1,726) |
| `mEnduranceCheatCheck` | 0x2c | 27,893 | 29 | `-1` | `100000` | `1000` (17,974), `0` (2,118), `2000` (1,714) |
| `mActiveTimeCheatCheck` | 0x30 | 27,893 | 29 | `-9999` | `604800` | `60` (9,235), `120` (7,457), `0` (3,263) |
| `mCureValueCheatCheck` | 0x34 | 27,893 | 4 | `-1` | `5` | `0.5` (23,905), `0` (3,613), `-1` (371) |
| `mFreeParam0CheatCheck` | 0x38 | 27,893 | 36 | `-9999` | `9999` | `0` (8,466), `45` (2,770), `0.5` (1,572) |
| `mFreeParam1CheatCheck` | 0x3c | 27,893 | 27 | `-9999` | `9999` | `0` (17,159), `1` (3,624), `-9999` (1,726) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_status.osp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 376 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 37 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 109 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100_status.osp` | 2,228 | `EM/EM010100/obj/em/em010100/params` |
| `Human.arc:obj\pl\pl000000\param\ocdparam\status_common` | 432 packed, 2,228 unpacked | rom root |
| `em_common.arc:obj\em\emParams\ocdCommonParam` | 432 packed, 2,228 unpacked | rom root |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md#status-conditions).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_status.osp.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_status.osp.json).
