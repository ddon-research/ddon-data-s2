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
| Header | [`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h`](/recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 374 loose files; 374 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 374 of 374 files |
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

**The nested break info.** The record's constructor allocates `mpBreakInfo = new (16u) rRegionBreakInfo()` ([rRegionBreakInfo](rRegionBreakInfo.md)), an `rTbl2<cRegionBreakInfo>` ([extension](../../glossary.md#extension) `erb`, version 2) that has no root files of its own. Its `loadRoot` reads its own `u32` version and count from the same stream, then `rRegionBreakInfo::loadData` (0x6b99f0) reads 12 bytes per record: `mLockOffJointID`, `mLockOnJointID` and `mSoundJointNo` (`s32` each; offsets 0xc, 0x8, 0x10, so the first two are read in reverse member order). `loadData` returns that `loadRoot`'s result. With an empty break table a record is 98 bytes: `em010100.prs` is 8 + 98 = 106 bytes, and `em015710.prs` (792 bytes) fits 8 such records.

No `save` of its own; the reconstruction writes a derived save for this class, nested table included.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.prs` (106 bytes): 1 record of `cParentRegionStatusParam` (128 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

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
The classes `rParentRegionStatusParam` holds its data in: 2 types with 22 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- [`rRegionBreakInfo`](rRegionBreakInfo.md)

### Readers

- `cParentRegionStatus::setParamFromRes` (`recompilation/src/DD_ONLINE/prog/cParentRegionStatus.cpp`)
- `cpEmParamCtrl::calcBlpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcDownMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcHpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcRageShrinkMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcShakeMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcShpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpHpDamageCtrl::initParentRegion` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::setResParentRegion` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `rTbl2<cParentRegionStatusParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rParentRegionStatusParam`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rParentRegionStatusParam`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHuman::setupBeforeContext` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 942 records of `cParentRegionStatusParam` in 374 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 16,956 values compared in 374 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 374 | 942 | 1 | 1 | 10 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.prs` | 304 | 869 |
| `nativePC/rom/EM/EM#/obj/hmem/region/*.prs` | 56 | 56 |
| `nativePC/rom/EM/EM#/obj/em/emEnvCommon/params/*.prs` | 13 | 13 |
| `nativePC/rom/Human/obj/pl/pl#/param/region/*.prs` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNo` | 0x8 | 942 | 10 | `0` | `9` | `0` (374), `1` (135), `2` (95) |
| `mRegionCategory` | 0xc | 942 | 5 | `0` | `4` | `0` (915), `1` (8), `2` (8) |
| `mIsReGenerate` | 0x10 | 942 | 2 |  |  | `false` (891), `true` (51) |
| `mRegenerateProprirty` | 0x14 | 942 | 4 | `25` | `100` | `25` (908), `50` (22), `100` (7) |
| `mHpMax` | 0x18 | 942 | 80 | `0` | `70000` | `0` (267), `300` (76), `100` (75) |
| `mShPMax` | 0x20 | 942 | 48 | `0` | `9999` | `900` (141), `1200` (103), `100` (71) |
| `mShPSpeed` | 0x24 | 942 | 9 | `0` | `9999` | `0.01` (771), `1` (133), `2` (17) |
| `mShPResetTimerMax` | 0x28 | 942 | 9 | `0` | `5000` | `0` (635), `60` (109), `30` (90) |
| `mBlPMax` | 0x2c | 942 | 49 | `0` | `99999` | `900` (148), `1200` (93), `100` (80) |
| `mBlPSpeed` | 0x30 | 942 | 11 | `0` | `9999` | `0.01` (736), `1` (120), `9999` (25) |
| `mBlResetTimerMax` | 0x34 | 942 | 9 | `0` | `5000` | `0` (666), `60` (132), `120` (46) |
| `mDownPMax` | 0x38 | 942 | 25 | `0` | `9999` | `100` (507), `0` (241), `800` (68) |
| `mDownPSpeed` | 0x3c | 942 | 13 | `0` | `9999` | `1` (412), `0` (273), `0.01` (201) |
| `mDownPResetTimerMax` | 0x40 | 942 | 3 | `0` | `5000` | `60` (495), `0` (443), `5000` (4) |
| `mShakePMax` | 0x44 | 942 | 19 | `0` | `9999` | `100` (534), `0` (221), `9999` (58) |
| `mShakePSpeed` | 0x48 | 942 | 8 | `0` | `9999` | `1` (473), `0` (242), `0.01` (109) |
| `mShakeResetTimerMax` | 0x4c | 942 | 2 | `0` | `60` | `60` (544), `0` (398) |
| `mRageShrinkMax` | 0x50 | 942 | 34 | `3` | `5000` | `100` (591), `50` (67), `1500` (63) |
| `mIsDamageToMain` | 0x54 | 942 | 2 |  |  | `true` (909), `false` (33) |
| `mBreakReactionNo` | 0x58 | 942 | 3 | `1` | `4294967295` | `4294967295` (759), `1` (168), `2` (15) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.prs`.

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

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md), [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.prs.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.prs.json).
