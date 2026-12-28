---
status: reconstructed
---

# rEnemyMaterialTable

An enemy's material changes: each record sets a material type and number on a weak point, with an animation type and whether the change is skipped on death *([inferred](../../glossary.md#inferred) from the member names)*. Most sampled files hold three records.

## At a glance

| | |
| --- | --- |
| Extension | `.ema` |
| Version | `u32` at 0x0 = 260 (`getDataVersion()`, `cEnemyMaterialTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x7e85b428` |
| [Base chain](../../glossary.md#base-chain) | `rEnemyMaterialTable : rTbl2<cEnemyMaterialTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEnemyMaterialTable.h`](/recompilation/src/DD_ONLINE/prog/rEnemyMaterialTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 203 loose files; 203 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 203 of 203 files |
| Save | own 0; derived 203 of 203 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyMaterialTable>::load` (0x1a8b6f0), the default `loadCore` (0x1a8b800), then `rEnemyMaterialTable::loadData` (0x66d1e0) per record, 21 bytes on disk (`em010100.ema`: 3 records, 71 bytes). The fields are read through `nDDOIO::readData` in member order:

| Field | Type | Offset in `cEnemyMaterialTable` |
| --- | --- | --- |
| `mIdx` | `u32` | 0x8 |
| `mMaterialType` | `u32` | 0xc |
| `mMaterialNo` | `s32` | 0x10 |
| `mMaterialWeakPointNo` | `u32` | 0x14 |
| `mMaterialAnimationType` | `u32` | 0x18 |
| `mDieIsNoCall` | `bool`, one byte | 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ema` (71 bytes): 3 records of `cEnemyMaterialTable` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mIdx` | `mMaterialType` | `mMaterialNo` | `mMaterialWeakPointNo` | `mMaterialAnimationType` | `mDieIsNoCall` |
| --- | --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 0 | 0 | false |
| 2 | 1 | 2 | 0 | 0 | false |
| 3 | 1 | 3 | 0 | 0 | false |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 18 values compared.

## Data model

An `rEnemyMaterialTable` (`.ema`, 203 files) lists material changes of an enemy's model: which material, how and with which animation *(inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rEnemyMaterialTable` holds its data in: 2 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEnemyMaterialTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEnemyMaterialTable`](../../data-classes/game-data-tables/cEnemyMaterialTable.md) | One material change of an enemy. | `MtObject` | 6 |
| `rEnemyMaterialTable::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEnemyMaterialTable`

No data members.

### Nested types

#### `rEnemyMaterialTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEnemyMaterialTable` | 6 | 32 | [`cEnemyMaterialTable`](../../data-classes/game-data-tables/cEnemyMaterialTable.md) |

### Readers

- `cpEnemyMaterial::playResTableIdx` (`recompilation/src/DD_ONLINE/prog/cpEnemyMaterial.cpp`)
- `cpEnemyMaterial::setResource` (`recompilation/src/DD_ONLINE/prog/cpEnemyMaterial.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyMaterialTable`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 608 records of `cEnemyMaterialTable` in 201 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 3,648 values compared in 201 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 201 | 608 | 2 | 3 | 5 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.ema` | 201 | 608 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIdx` | 0x8 | 608 | 5 | `1` | `5` | `1` (213), `2` (195), `3` (194) |
| `mMaterialType` | 0xc | 608 | 3 | `1` | `3` | `1` (591), `3` (13), `2` (4) |
| `mMaterialNo` | 0x10 | 608 | 5 | `1` | `5` | `1` (201), `2` (201), `3` (200) |
| `mMaterialWeakPointNo` | 0x14 | 608 | 3 | `0` | `2` | `0` (604), `1` (2), `2` (2) |
| `mMaterialAnimationType` | 0x18 | 608 | 5 | `0` | `10` | `0` (595), `8` (4), `9` (4) |
| `mDieIsNoCall` | 0x1c | 608 | 2 |  |  | `false` (606), `true` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ema`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 203 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 22 hits in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 126 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.ema` | 71 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM011122/obj/em/em011122/params/em011122.ema` | 71 | `EM/EM011122/obj/em/em011122/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 32 packed, 71 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.ema.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.ema.json).
