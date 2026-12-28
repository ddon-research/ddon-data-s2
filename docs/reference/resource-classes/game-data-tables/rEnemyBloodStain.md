---
status: reconstructed
---

# rEnemyBloodStain

When an enemy shows blood stains: a stain type, and for three stain levels the HP rate at which each appears and the body region it marks *([inferred](../../glossary.md#inferred) from the member and file names, `em<id>_blood.ebs`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ebs` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cEnemyBloodStain::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5e708c5e` |
| [Base chain](../../glossary.md#base-chain) | `rEnemyBloodStain : rTbl2<cEnemyBloodStain> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEnemyBloodStain.h`](/recompilation/src/DD_ONLINE/prog/rEnemyBloodStain.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 4 loose files; 4 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 4 of 4 files |
| Save | own 0; derived 4 of 4 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyBloodStain>::load` (0x1a8a260), the default `loadCore` (0x1a8a370), then `rEnemyBloodStain::loadData` (0x66ae20) per record, 28 bytes on disk (every sampled file: 1 record, 36 bytes). The seven fields are read through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cEnemyBloodStain` |
| --- | --- | --- |
| `mBloodStainType` | `s32` | 0x8 |
| `mHpRateLv1`, `mHpRateLv2`, `mHpRateLv3` | `f32` | 0xc, 0x10, 0x14 |
| `mRegionNoLv1`, `mRegionNoLv2`, `mRegionNoLv3` | `s32` | 0x18, 0x1c, 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs` (36 bytes): 1 record of `cEnemyBloodStain` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mBloodStainType` | 1 |
| `mHpRateLv1` | 0.7 |
| `mHpRateLv2` | 0.5 |
| `mHpRateLv3` | 0.3 |
| `mRegionNoLv1` | 7 |
| `mRegionNoLv2` | 8 |
| `mRegionNoLv3` | 9 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 7 values compared.

## Data model

An `rEnemyBloodStain` (`.ebs`, four files) holds the blood-stain levels: three HP fractions (0.7, 0.5, 0.3) and the regions that show each level *(inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rEnemyBloodStain` holds its data in: 2 types with 7 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEnemyBloodStain.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEnemyBloodStain`](../../data-classes/game-data-tables/cEnemyBloodStain.md) | When an enemy shows its three levels of blood stain, and on which regions. | `MtObject` | 7 |
| `rEnemyBloodStain::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEnemyBloodStain`

No data members.

### Nested types

#### `rEnemyBloodStain::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEnemyBloodStain` | 7 | 40 | [`cEnemyBloodStain`](../../data-classes/game-data-tables/cEnemyBloodStain.md) |

### Readers

- `cpEnemyBloodStain::setBloodStainRes` (`recompilation/src/DD_ONLINE/prog/cpEnemyBloodStain.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyBloodStain`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 4 records of `cEnemyBloodStain` in 4 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 28 values compared in 4 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 4 | 4 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.ebs` | 4 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBloodStainType` | 0x8 | 4 | 2 | `1` | `2` | `1` (3), `2` (1) |
| `mHpRateLv1` | 0xc | 4 | 1 | `0.7` | `0.7` | `0.7` (4) |
| `mHpRateLv2` | 0x10 | 4 | 1 | `0.5` | `0.5` | `0.5` (4) |
| `mHpRateLv3` | 0x14 | 4 | 1 | `0.3` | `0.3` | `0.3` (4) |
| `mRegionNoLv1` | 0x18 | 4 | 1 | `7` | `7` | `7` (4) |
| `mRegionNoLv2` | 0x1c | 4 | 1 | `8` | `8` | `8` (4) |
| `mRegionNoLv3` | 0x20 | 4 | 1 | `9` | `9` | `9` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 4 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs` | 36 | `EM/EM020402/obj/em/em020402/params` |
| `nativePC/rom/EM/EM021000/obj/em/em021000/params/em021000_blood.ebs` | 36 | `EM/EM021000/obj/em/em021000/params` |
| `EM/EM020402.arc:obj\em\em020402\params\em020402_blood` | 40 packed, 36 unpacked | `EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs.json`](/client/02030004-v2/EM/EM020402/obj/em/em020402/params/em020402_blood.ebs.json).
