---
status: reconstructed
---

# rEmLvUpParam

How an enemy's stats grow with its level: per level, corrections to HP, shrink and blow points (ten each), ailment, attack, defence, power, guard, down and shake values. Files are named for a growth profile (`s_phy_b_ma_c`: small, physical rank b, magic rank c) under `obj/em/EmLvUp` *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lup` |
| Version | `u32` at 0x0 = 7 (`getDataVersion()`, `cEmLvUpParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x44121bd3` |
| [Base chain](../../glossary.md#base-chain) | `rEmLvUpParam : rTbl2<cEmLvUpParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmLvUpParam.h`](/recompilation/src/DD_ONLINE/prog/rEmLvUpParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 316 loose files; 316 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 316 of 316 files |
| Save | own 0; derived 316 of 316 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmLvUpParam>::load` (0x1a86fc0), the default `loadCore` (0x1a870d0), then `rEmLvUpParam::loadData` (0x667660, recorded) per record, 180 bytes on disk (`s_phy_b_ma_c`: 21 records, 3,788 bytes):

1. `mLv` (`u32`, 0x8);
2. ten times, for i = 0 to 9: `mHp_Cor[i]`, `mShP_Cor[i]`, `mBlP_Cor[i]` (`f32`; the arrays sit at 0xc, 0x34 and 0x5c), so the three arrays are interleaved on disk;
3. fourteen `f32`, in member order from 0x84 to 0xb8: `mOcd_Cor`, `mAttackWepPhys_Cor`, `mAttackWepMagic_Cor`, `mDefenceWepPhys_Cor`, `mDefenceWepMagic_Cor`, `mAttackBasePhys_Cor`, `mAttackBaseMagic_Cor`, `mDefenceBasePhys_Cor`, `mDefenceBaseMagic_Cor`, `mPower_Cor`, `mGuardDefBase_Cor`, `mGuardDefWep_Cor`, `mDownP_Cor`, `mShakeP_Cor`.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/EmLvUp/s_phy_b_ma_c.lup` (3,788 bytes): 21 records of `cEmLvUpParam` (192 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mLv` | 1 | 5 | 10 | 20 | 30 |
| `mHp_Cor` † | [1, 1, 1, 1, …] (10) | [1.5, 1.35, 1.35, 1, …] (10) | [2, 1.7, 1.7, 1, …] (10) | [3, 2.4, 2.4, 1, …] (10) | [4, 3.1, 3.1, 1, …] (10) |
| `mShP_Cor` † | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) |
| `mBlP_Cor` † | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) | [1, 1, 1, 1, …] (10) |
| `mOcd_Cor` | 1 | 1 | 1 | 1 | 1 |
| `mAttackWepPhys_Cor` | 1 | 1.4 | 1.92 | 3.1 | 4.44 |
| `mAttackWepMagic_Cor` | 1 | 1.4 | 1.92 | 3.1 | 4.44 |
| `mDefenceWepPhys_Cor` | 1 | 1 | 1 | 1 | 1 |

The first 8 of 18 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 315 values compared.

## Data model

An `rEmLvUpParam` (`.lup`, 316 files) is an enemy growth curve: 21 rows at levels 1, 5, 10, 20 ... 100, each with multipliers on HP, stagger and knock-back resistance (per region kind), conditions, attack and defence (base and weapon, physical and magic) and power. The file names say the curve's shape, by size and grade: `s_phy_b_ma_c` (small, physical grade b, magic grade c), `l_phy_a_ma_b` *(inferred from the names and the values)*. `cpEmLvUpCtrl` holds one row (`mpLvUpParam`).

<!-- data-model:generated begin -->
The classes `rEmLvUpParam` holds its data in: 2 types with 18 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmLvUpParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmLvUpParam`](../../data-classes/game-data-tables/cEmLvUpParam.md) | An enemy's stat multipliers at one level. | `MtObject` | 18 |
| `rEmLvUpParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmLvUpParam`

No data members.

### Nested types

#### `rEmLvUpParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmLvUpParam` | 18 | 192 | [`cEmLvUpParam`](../../data-classes/game-data-tables/cEmLvUpParam.md) |

### Readers

- `cpEmLvUpCtrl::calcEmLvUpParam` (`recompilation/src/DD_ONLINE/prog/cpEmLvUpCtrl.cpp`)
- `cpEmLvUpCtrl::cpEmLvUpCtrl` (`recompilation/src/DD_ONLINE/prog/cpEmLvUpCtrl.cpp`)
- `cpEmLvUpCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpEmLvUpCtrl.cpp`)
- `rTbl2<cEmLvUpParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rEmLvUpParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmLvUpParam`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 6,513 records of `cEmLvUpParam` in 316 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 97,695 values compared in 316 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 316 | 6,513 | 20 | 21 | 21 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/EmLvUp/*.lup` | 316 | 6,513 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv` | 0x8 | 6,513 | 21 | `1` | `100` | `1` (316), `10` (316), `100` (316) |
| `mOcd_Cor` | 0x84 | 6,513 | 3 | `1` | `1.5` | `1` (4,776), `1.5` (1,544), `1.1` (193) |
| `mAttackWepPhys_Cor` | 0x88 | 6,513 | 21 | `1` | `27.66` | `1` (316), `1.4` (316), `1.92` (316) |
| `mAttackWepMagic_Cor` | 0x8c | 6,513 | 21 | `1` | `27.66` | `1` (316), `1.4` (316), `1.92` (316) |
| `mDefenceWepPhys_Cor` | 0x90 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mDefenceWepMagic_Cor` | 0x94 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mAttackBasePhys_Cor` | 0x98 | 6,513 | 21 | `1` | `5` | `1` (316), `1.22` (316), `1.45` (316) |
| `mAttackBaseMagic_Cor` | 0x9c | 6,513 | 21 | `1` | `5` | `1` (316), `1.22` (316), `1.45` (316) |
| `mDefenceBasePhys_Cor` | 0xa0 | 6,513 | 61 | `1` | `36.22` | `1` (316), `1.4` (175), `1.92` (175) |
| `mDefenceBaseMagic_Cor` | 0xa4 | 6,513 | 61 | `1` | `36.22` | `1` (316), `1.51` (166), `11.33` (166) |
| `mPower_Cor` | 0xa8 | 6,513 | 21 | `1` | `6.3` | `1` (316), `1.22` (316), `1.44` (316) |
| `mGuardDefBase_Cor` | 0xac | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mGuardDefWep_Cor` | 0xb0 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mDownP_Cor` | 0xb4 | 6,513 | 1 | `1` | `1` | `1` (6,513) |
| `mShakeP_Cor` | 0xb8 | 6,513 | 1 | `1` | `1` | `1` (6,513) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/EmLvUp/s_phy_b_ma_c.lup`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 316 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 33 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 15 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/EmLvUp/s_phy_b_ma_c.lup` | 3,788 | `EM/EM010100/obj/em/EmLvUp` |
| `nativePC/rom/EM/EM010904/obj/em/EmLvUp/s_phy_c_ma_c_ver2.lup` | 3,608 | `EM/EM010904/obj/em/EmLvUp` |
| `EM/EM010100.arc:obj\em\EmLvUp\s_phy_b_ma_c` | 632 packed, 3,788 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/EmLvUp/s_phy_b_ma_c.lup.json`](/client/02030004-v2/EM/EM010100/obj/em/EmLvUp/s_phy_b_ma_c.lup.json).
