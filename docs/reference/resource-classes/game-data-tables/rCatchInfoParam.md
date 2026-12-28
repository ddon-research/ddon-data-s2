---
status: reconstructed
---

# rCatchInfoParam

How a character catches or grabs: the catch type, the catch-action table to use, whether the hold is fixed to a joint, a loop timer and the lever-mash points needed to break free, one file per enemy or player model under `obj/catchparam` *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cip` |
| Version | `u32` at 0x0 = 18 (`getDataVersion()`, `cCatchInfoParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x418c2ff7` |
| [Base chain](../../glossary.md#base-chain) | `rCatchInfoParam : rTbl2<cCatchInfoParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCatchInfoParam.h`](/recompilation/src/DD_ONLINE/prog/rCatchInfoParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 80 loose files; 80 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 80 of 80 files |
| Save | own 0; derived 80 of 80 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCatchInfoParam>::load` (0x1a7afc0), the default `loadCore` (0x1a7b0d0), then `rCatchInfoParam::loadData` (0x650ce0, recorded) per record, 28 bytes on disk with no padding. The read order differs from the member order:

| Order | Field | Type | Offset in `cCatchInfoParam` |
| --- | --- | --- | --- |
| 1 | `mCatchType` | `u32` | 0x8 |
| 2 | `mCatchActionTblNo` | `u32` | 0xc |
| 3 | `mIsConst` | `bool` | 0x10 |
| 4 | `mRevAdjust` | `bool` | 0x11 |
| 5 | `mConstScaleOff` | `bool` | 0x12 |
| 6 | `mConstJointNo` | `u32` | 0x18 |
| 7 | `mLoopTimer` | `f32` | 0x1c |
| 8 | `mLeverGachaPoint` | `s32` | 0x20 |
| 9 | `mIsCheckSlaveDist` | `bool` | 0x13 |
| 10 | `mCheckSlaveDist` | `f32` | 0x14 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010310/obj/catchparam/em010310.cip` (36 bytes): 1 record of `cCatchInfoParam` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mCatchType` | 9 |
| `mCatchActionTblNo` | 2 |
| `mIsConst` | true |
| `mRevAdjust` | false |
| `mConstScaleOff` | true |
| `mIsCheckSlaveDist` | false |
| `mCheckSlaveDist` | 200 |
| `mConstJointNo` | 255 |

The first 8 of 10 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 9 values compared.

## Data model

An `rCatchInfoParam` (`.cip`, 80 files: one per catching enemy, such as `em015000.cip`, and `humanenemy.cip`) lists the catches a unit makes. Each record names the catch (`nCatch::CATCH_TYPE`, from `HUMAN_BEARDOWN` to `BLACK_KNIGHT`), the action table it plays, how the caught unit is held (fixed at a joint, reversed, scale ignored, a distance check), how long the hold loops, and how many struggle points free the caught player (50 to 999,999).

<!-- data-model:generated begin -->
The classes `rCatchInfoParam` holds its data in: 2 types with 10 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCatchInfoParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCatchInfoParam`](../../data-classes/game-data-tables/cCatchInfoParam.md) | One catch a unit can make: the catch type, its action table, the holding joint, the loop time and the struggle points to escape. | `MtObject` | 10 |
| `rCatchInfoParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCatchInfoParam`

No data members.

### Nested types

#### `rCatchInfoParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCatchInfoParam` | 10 | 40 | [`cCatchInfoParam`](../../data-classes/game-data-tables/cCatchInfoParam.md) |

### Readers

- `cpCatchCtrl::catchHitGroupOther` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::catchHitGroupPlayer` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::checkClutched` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::getActNoRelease` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::getCatchLoopTimer` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setCancel` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setCatch` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setConstrain` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setLeverGachaPoint` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCatchInfoParam`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 83 records of `cCatchInfoParam` in 80 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 747 values compared in 80 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 80 | 83 | 1 | 1 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/catchparam/*.cip` | 79 | 79 |
| `nativePC/rom/Human/obj/catchparam/*.cip` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCatchType` | 0x8 | 83 | 20 | `1` | `21` | `2` (19), `3` (10), `13` (9) |
| `mCatchActionTblNo` | 0xc | 83 | 9 | `1` | `9` | `2` (56), `3` (11), `5` (6) |
| `mIsConst` | 0x10 | 83 | 2 |  |  | `true` (72), `false` (11) |
| `mRevAdjust` | 0x11 | 83 | 2 |  |  | `false` (71), `true` (12) |
| `mConstScaleOff` | 0x12 | 83 | 2 |  |  | `false` (69), `true` (14) |
| `mIsCheckSlaveDist` | 0x13 | 83 | 2 |  |  | `false` (64), `true` (19) |
| `mCheckSlaveDist` | 0x14 | 83 | 1 | `200` | `200` | `200` (83) |
| `mConstJointNo` | 0x18 | 83 | 5 | `2` | `255` | `255` (39), `8` (32), `12` (10) |
| `mLoopTimer` | 0x1c | 83 | 10 | `0` | `452` | `150` (39), `90` (12), `120` (9) |
| `mLeverGachaPoint` | 0x20 | 83 | 12 | `50` | `999999` | `150` (23), `220` (10), `100` (9) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010310/obj/catchparam/em010310.cip`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 80 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 12 hits in 6 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 13 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010310/obj/catchparam/em010310.cip` | 36 | `EM/EM010310/obj/catchparam` |
| `nativePC/rom/EM/EM015030/obj/catchparam/em015000.cip` | 36 | `EM/EM015030/obj/catchparam` |
| `Human.arc:obj\catchparam\pl000000` | 48 packed, 120 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010310/obj/catchparam/em010310.cip.json`](/client/02030004-v2/EM/EM010310/obj/catchparam/em010310.cip.json).
