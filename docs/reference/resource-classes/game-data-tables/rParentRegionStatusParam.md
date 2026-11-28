---
status: reconstructed
---

# rParentRegionStatusParam

The large body parts ("parent regions") of an enemy or human: per region, its category, whether it regenerates, its HP, its shrink, blow, down and shake gauges with their speeds and reset timers, a rage threshold, whether damage passes to the main body, a break reaction, and a nested table of the joints that lock on and off when it breaks *(the purpose is [inferred](../../glossary.md#inferred) from the member names)*. The finer hit regions are [rChildRegionStatusParam](rChildRegionStatusParam.md)'s.

## At a glance

| | |
| --- | --- |
| Extension | `.prs` |
| Version | `u32` at 0x0 = 65 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x25f75acf` |
| [Base chain](../../glossary.md#base-chain) | `rParentRegionStatusParam : rTbl2<cParentRegionStatusParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 374 loose files; 374 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 374 of 374 files (all-roots run t649) |
| Save | own 0; derived 374 of 374 [round trips](../../glossary.md#round-trip) (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cParentRegionStatusParam>::load` (0x1aafad0), the default `loadCore` (0x1aafbe0, a proven instance), then `rParentRegionStatusParam::loadData` (0x6e3530, a [recorded body](../../glossary.md#recorded-body)) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width. Of 64 sampled files, 40 hold one record and 8 hold two.

| Order | Field | Type | Offset in `cParentRegionStatusParam` |
| --- | --- | --- | --- |
| 1 | `mNo` | `u32` | 0x8 |
| 2 | `mRegionCategory` | `u32` | 0xc |
| 3 | `mIsReGenerate` | `bool` | 0x10 |
| 4 | `mRegenerateProprirty` | `u32` | 0x14 |
| 5 | `mHPForEdit[5]` | `u32` each | 0x68 |
| 6 | `mShPMax`, `mShPSpeed`, `mShPResetTimerMax` | `f32` | 0x20 to 0x28 |
| 7 | `mBlPMax`, `mBlPSpeed`, `mBlResetTimerMax` | `f32` | 0x2c to 0x34 |
| 8 | `mDownPMax`, `mDownPSpeed`, `mDownPResetTimerMax` | `f32` | 0x38 to 0x40 |
| 9 | `mShakePMax`, `mShakePSpeed`, `mShakeResetTimerMax` | `f32` | 0x44 to 0x4c |
| 10 | `mRageShrinkMax` | `f32` | 0x50 |
| 11 | `mIsDamageToMain` | `bool` | 0x54 |
| 12 | `mBreakReactionNo` | `u32` | 0x58 |
| 13 | `mpBreakInfo->loadRoot(in)` | a nested [rTbl2](../../glossary.md#rtbl2) | 0x60 (pointer) |

That is 90 bytes of fields, then the nested table. The HP is stored as five base-10,000 digit groups: after reading them, `loadData` sets `mHpMax` (`HP_DATATYPE`, 0x18) from `getHpMaxFromHpEdit()`, which sums `mHPForEdit[DIGIT_ZERO]` + `[DIGIT_MAN]` x 10^4 + `[DIGIT_OKU]` x 10^8 + `[DIGIT_THOU]` x 10^12 + `[DIGIT_KEI]` x 10^16. `mRegenerateProprirty` is DWARF's spelling.

**The nested break info.** The record's constructor allocates `mpBreakInfo = new (16u) rRegionBreakInfo()`, an `rTbl2<cRegionBreakInfo>` ([extension](../../glossary.md#extension) `erb`, version 2) that has no root files of its own. Its `loadRoot` reads its own `u32` version and count from the same stream, then `rRegionBreakInfo::loadData` (0x6b99f0) reads 12 bytes per record: `mLockOffJointID`, `mLockOnJointID` and `mSoundJointNo` (`s32` each; offsets 0xc, 0x8, 0x10, so the first two are read in reverse member order). `loadData` returns that `loadRoot`'s result. With an empty break table a record is 98 bytes: `em010100.prs` is 8 + 98 = 106 bytes, and `em015710.prs` (792 bytes) fits 8 such records.

No `save` of its own; the reconstruction writes a derived save for this class, nested table included.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.prs` (106 bytes): 1 record of `cParentRegionStatusParam` (128 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mNo` | 0 |
| `mRegionCategory` | 0 |
| `mIsReGenerate` | false |
| `mRegenerateProprirty` | 25 |
| `mHpMax` | 180 |
| `mShPMax` | 10 |
| `mShPSpeed` | 2 |
| `mShPResetTimerMax` | 30 |

The first 8 of 21 members. 1 member the dump does not print and the extractor does not name is left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 18 values compared.

## Data model

The large body parts of an enemy: each [`cParentRegionStatusParam`](../../data-classes/game-data-tables/cParentRegionStatusParam.md) is a part with its HP (written as five Japanese-unit digits), its flinch, knock-back, down and shake gauges, whether it regrows and passes damage to the body, and its break table. 374 files, 942 parts; the finer hit regions are [rChildRegionStatusParam](rChildRegionStatusParam.md)'s. See [Enemy behaviour tables](../../../explanation/resources/enemy-behaviour-tables.md).

<!-- data-model:generated begin -->
The classes `rParentRegionStatusParam` holds its data in, from the DWARF layout records: 2 types with 22 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rParentRegionStatusParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cParentRegionStatusParam`](../../data-classes/game-data-tables/cParentRegionStatusParam.md) | The body parts of one enemy or human, 374 files. | `MtObject` | 22 |
| `rParentRegionStatusParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rParentRegionStatusParam`

No data members.

### Nested types

#### `rParentRegionStatusParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cParentRegionStatusParam` | 22 | 128 | [`cParentRegionStatusParam`](../../data-classes/game-data-tables/cParentRegionStatusParam.md) |

### Other resources it names

- `rRegionBreakInfo`

### Readers

- `allocData` (`shared/rRegionStatusParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cParentRegionStatus::setParamFromRes` (`shared/cParentRegionStatus.cpp`)
- `cParentRegionStatusParam::MyDTI::newInstance` (`shared/rRegionStatusParam.cpp`)
- `cpHpDamageCtrl::initParentRegion` (`shared/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::setResParentRegion` (`shared/cpHpDamageCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rRegionStatusParam.cpp`)
- `getDataNum` (`shared/rRegionStatusParam.cpp`)
- `load` (`shared/rRegionStatusParam.cpp`)
- `loadCore` (`shared/rRegionStatusParam.cpp`)
- `save` (`derived/rParentRegionStatusParam.save.cpp`)
- `table_rParentRegionStatusParam` (`derived/rParentRegionStatusParam.save.cpp`)
- `uHuman::setupBeforeContext` (`shared/uHuman.cpp`)
- `~rTbl2` (`shared/rRegionStatusParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 374 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 37 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 186 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.prs` | 106 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015710/obj/em/em015710/params/em015710.prs` | 792 | `EM/EM015710/obj/em/em015710/params` |
| `Human.arc:obj\pl\pl000000\param\region\HumanParentRegionParam` | 88 packed, 400 unpacked | rom root |
