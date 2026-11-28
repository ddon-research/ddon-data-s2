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
| Header | `recompilation/src/DD_ONLINE/prog/rCatchInfoParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 80 loose files; 80 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 80 of 80 files (all-roots run t649) |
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

`nativePC/rom/EM/EM010310/obj/catchparam/em010310.cip` (36 bytes): 1 record of `cCatchInfoParam` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rCatchInfoParam` holds its data in, from the DWARF layout records: 2 types with 10 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cCatchInfoParam::MyDTI::newInstance` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `cpCatchCtrl::setResource` (`shared/cpCatchCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `getDataNum` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `load` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `loadCore` (`rCatchInfoParam/rCatchInfoParam.cpp`)
- `save` (`derived/rCatchInfoParam.save.cpp`)
- `~rTbl2` (`rCatchInfoParam/rCatchInfoParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
