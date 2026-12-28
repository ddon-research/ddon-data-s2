---
status: reconstructed
---

# rAdjustParam

A list of single `f32` adjustment factors for the player character, one file per body type or job (`hm_com.ajp`) *([inferred](../../glossary.md#inferred) from the names and the one-field record)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ajp` |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`, `cAdjustParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x4046f1e1` |
| [Base chain](../../glossary.md#base-chain) | `rAdjustParam : rTbl2<cAdjustParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAdjustParam.h`](/recompilation/src/DD_ONLINE/prog/rAdjustParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 98 loose files; 98 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (no `save` of its own) |
| Load | 98 of 98 files |
| Save | own 0; derived 98 of 98 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cAdjustParam>::load` (0x1a70f70) checks the version, the default `loadCore` (0x1a71080) reads the record count, then `rAdjustParam::loadData` (0x63e5e0) reads each record:

| Field | Type | Offset in `cAdjustParam` |
| --- | --- | --- |
| `mParam` | `f32` | 0x8 |

The class has no `save`; the reconstruction writes the same layout back by inverting `loadData` (the derived save).

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp` (696 bytes): 172 records of `cAdjustParam` (16 bytes each), the first 5 shown. Decoded by the reconstruction's own load (the [harness](../../glossary.md#harness)'s field dump), at [DWARF](../../glossary.md#dwarf)'s offsets and widths.

| `mParam` |
| --- |
| -2.205 |
| 22.5 |
| 0.11 |
| 90 |
| 500 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 172 values compared.

## Data model

An `rAdjustParam` is a list of single floats, and its meaning is the position: the reader asks for entry `i` by an enum of its own (`sEnemyManager::getEmAdjustParam(nEnemy::EM_ADJUST_PARAM)`, `sGame::getBaseParam`, `sObjCollision::getSystemParam`, `sPlayerManager::getWeightMax` takes entry 23 of the human adjust file). 98 files use it: the job files (`job09param.ajp`), the human and enemy common files (`hm_com.ajp`, `emAdjustParam.ajp`), the base status, the damage parameters (`calcDamageParam.ajp`) and the condition parameters (`ocdCommomParam.ajp`).

<!-- data-model:generated begin -->
The classes `rAdjustParam` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAdjustParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAdjustParam`](../../data-classes/game-data-tables/cAdjustParam.md) | One tuning value; the file's entries are read by number, each number an enum of the reader. | `MtObject` | 1 |
| `rAdjustParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rAdjustParam`

No data members.

### Nested types

#### `rAdjustParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAdjustParam` | 1 | 16 | [`cAdjustParam`](../../data-classes/game-data-tables/cAdjustParam.md) |

### Readers

- `cpJobBase::setJobParam` (`recompilation/src/DD_ONLINE/prog/cpJobBase.cpp`)
- `sEnemyManager::createResource` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getEmAdjustParam` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getShakeChanceAdjust` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sGame::createHumanParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getBaseParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getPawnConstantParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getSystemParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sPlayerManager::getHpAbilityHighBorder` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::getHumanAdjustParam` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::getStaminaAbilityHighBorder` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::getWeightMax` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::loadResource` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAdjustParam`, which the export leaves out
- `uHuman::callbackDamageAfter` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::callbackDamageAfter_calcEnd` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::getComAdjustParam` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::getJobAdjustParam` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::isCanCsChangeAction` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::setJobParam` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uOfsMotionCamera::cAdjustParam::~cAdjustParam` (`recompilation/src/DD_ONLINE/prog/uOfsMotionCamera.cpp`)
- `uOfsMotionCamera::calcAdjustVector` (`recompilation/src/DD_ONLINE/prog/uOfsMotionCamera.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,437 records of `cAdjustParam` in 98 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 1,437 values compared in 98 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 98 | 1,437 | 1 | 1 | 172 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/job#_cs#/obj/pl/pl#/param/arcdummy/*.ajp` | 75 | 75 |
| `nativePC/rom/job#/obj/pl/pl#/param/adjustparam/*.ajp` | 10 | 763 |
| `nativePC/rom/job#_cs#/obj/pl/pl#/param/adjustparam/*.ajp` | 5 | 350 |
| `nativePC/rom/em_common/obj/em/emParams/*.ajp` | 2 | 23 |
| `nativePC/rom/game_common/etc/*.ajp` | 2 | 39 |
| `nativePC/rom/Human/obj/pl/pl#/param/adjustparam/*.ajp` | 1 | 172 |
| `nativePC/rom/base/obj/pl/pl#/param/jobleveluptbl/*.ajp` | 1 | 6 |
| `nativePC/rom/game_common/obj/pl/pl#/param/etc/*.ajp` | 1 | 8 |
| `nativePC/rom/job#_cs#_em#/obj/pl/pl#/param/arcdummy/*.ajp` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mParam` | 0x8 | 1,437 | 251 | `-200` | `90000` | `1` (156), `5` (50), `2` (43) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 98 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 10 hits in 6 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 13 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row: a `u32` version compared with `getDataVersion()` in `rTbl2<T>::loadRoot`, a `u32` record count, then the records, each read field by field by `loadData`. [MT](../../glossary.md#mt)'s own format, the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp` | 696 | `Human/obj/pl/pl000000/param/adjustparam` |
| `nativePC/rom/job04_cs04/obj/pl/pl000000/param/arcdummy/dummy.ajp` | 12 | `job04_cs04/obj/pl/pl000000/param/arcdummy` |
| `Human.arc:obj\pl\pl000000\param\adjustparam\hm_com` | 376 packed, 696 unpacked | rom root |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md), [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/adjustparam/hm_com.ajp.json).
