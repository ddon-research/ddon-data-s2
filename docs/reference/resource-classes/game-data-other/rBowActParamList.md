---
status: reconstructed
---

# rBowActParamList

The bow actions' parameters for one job, as a serialized list: per action its camera, shot, charge, stamina and lock-on settings, which movements it allows, its motions and its effects; one file per bow job (`job03_bow_param`, `job08_bow_param`) *(the grouping is [inferred](../../glossary.md#inferred) from the property names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.bap` |
| Version | [XFS](../../glossary.md#xfs) 15, minor version 20 (`DATA_VERSION = 20`); `u16` at 0x6 is 20 in 2 of 2 files |
| [DTI](../../glossary.md#dti) id | `0x5b334013` |
| [Base chain](../../glossary.md#base-chain) | `rBowActParamList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rBowActParamList.h`](/recompilation/src/DD_ONLINE/prog/rBowActParamList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 2 of 2 files |
| Save | own 2 of 2 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rBowActParamList::load` (0x648a00) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 20, this, MODE_STATE)`, which fills `mParamList` (0x70, `MtArray`) with the parameter objects the file holds; `rBowActParamList::save` (0x648a90) is its mirror, `serializeBinary(out, 20, this, MODE_STATE, &DTI)`.

The parameter objects are `nHumanBow::cBowActParam`. Its `createProperty` registers 130 properties through four helpers: `createPropertyCmn` (camera numbers and shots, `shootType`, critical distances, charge frames and levels, arrow counts, stamina ids, lock-on type and count, accuracy while walking, running, jumping and falling, the magic charge rates), `createPropertyAct` (flags for what the action allows: `isWalk`, `isRun`, `isMovingShot`, `isAirShot` and more), `createPropertyMotion` (`motBgn_Up` through `motChange_Low`) and `createPropertyEffect` (`epvIndex`, `epvNoCharge` and the other effect numbers). `shootCtrlList` (0xe0, an `MtArray`) holds the shot-control objects; the sample's class table names `nHumanBow::cShootCtrlParam`'s properties for them (`waitFrame`, `chargeLv`, `shlGroup`, `shlNo`, the shot angles and their random spread, `recoilPowX` and more). The first sample's class table names the same properties.

## Data model

The bow actions, a shot or a bow skill each: cameras, charge levels and their timing windows, arrows used, lock-on, the motions of the upper and lower body, effects and sounds; 2 files. The names are the evidence; no reader of these fields is examined.

<!-- data-model:generated begin -->
The classes `rBowActParamList` holds its data in: 2 types with 131 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rBowActParamList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`nHumanBow::cBowActParam`](../../data-classes/game-data-other/nHumanBow.cBowActParam.md) | One bow action (a shot or a bow skill): its cameras, charge levels, arrows, lock-on, motions, effects and sounds. 2 files. | `MtObject` | 131 |
| `rBowActParamList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rBowActParamList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mParamList` | `MtArray` | 32 | The bow actions. *(inferred: the name)* |

### Nested types

#### `rBowActParamList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `nHumanBow::cBowActParam` | 131 | 424 | [`nHumanBow::cBowActParam`](../../data-classes/game-data-other/nHumanBow.cBowActParam.md) |

### Enums

#### `nDDOGame::ELEMENT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ELEMENT_TYPE_INVALID` | 0 |  |
| `ELEMENT_TYPE_INIT` | 1 |  |
| `ELEMENT_TYPE_START_ELEMENT` | 2 |  |
| `ELEMENT_TYPE_NONE` | 1 |  |
| `ELEMENT_TYPE_FIRE` | 2 |  |
| `ELEMENT_TYPE_ICE` | 3 |  |
| `ELEMENT_TYPE_THUNDER` | 4 |  |
| `ELEMENT_TYPE_HOLY` | 5 |  |
| `ELEMENT_TYPE_DARK` | 6 |  |
| `ELEMENT_TYPE_NUM` | 7 |  |
| `ELEMENT_TYPE_ELEMENT_NUM` | 5 |  |

#### `nDDOModel::LOCKON_TARGET_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_COMMON` | 0 |  |
| `TYPE_ATTACK` | 1 |  |
| `TYPE_SUPPORT` | 2 |  |
| `TYPE_NO_EFF` | 3 |  |

### Readers

- `cPlActWpnBow::checkUp_Change` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::moveUp_Change` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::searchBowActParam` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::setUpperShotMotion` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `sPlayerManager::createBowActParamList` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)
- `sPlayerManager::getBowActParam` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 2 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 2 loaded by the [harness](../../glossary.md#harness) |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/obj/pl/pl000000/param/bowparam/job03_bow_param.bap` | 42,151 | `game_common/obj/pl/pl000000/param/bowparam` |
| `nativePC/rom/game_common/obj/pl/pl000000/param/bowparam/job08_bow_param.bap` | 48,223 | `game_common/obj/pl/pl000000/param/bowparam` |
| `game_common.arc:obj\pl\pl000000\param\bowparam\job03_bow_param` | 4,136 packed, 42,151 unpacked | `.` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/pl/pl000000/param/bowparam/job03_bow_param.bap.json`](/client/02030004-v2/game_common/obj/pl/pl000000/param/bowparam/job03_bow_param.bap.json).
