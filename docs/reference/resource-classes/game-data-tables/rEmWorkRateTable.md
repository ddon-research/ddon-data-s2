---
status: reconstructed
---

# rEmWorkRateTable

An enemy's work rates: each record pairs a rate with the status it applies in *([inferred](../../glossary.md#inferred) from the member names)*. Most sampled files hold two records.

## At a glance

| | |
| --- | --- |
| Extension | `.ewk` |
| Version | `u32` at 0x0 = 258 (`getDataVersion()`, `cEmWorkRateTable::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x599e3aea` |
| [Base chain](../../glossary.md#base-chain) | `rEmWorkRateTable : rTbl2<cEmWorkRateTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmWorkRateTable.h`](/recompilation/src/DD_ONLINE/prog/rEmWorkRateTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 165 loose files; 165 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 165 of 165 files |
| Save | own 0; derived 165 of 165 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmWorkRateTable>::load` (0x1a89d40), the default `loadCore` (0x1a89e50), then `rEmWorkRateTable::loadData` (0x66aab0) per record, 8 bytes on disk (`em010211.ewk`: 2 records, 24 bytes), both fields through `nDDOIO::readData`:

| Field | Type | Offset in `cEmWorkRateTable` |
| --- | --- | --- |
| `mWorkRate` | `f32` | 0x8 |
| `mWorkRateStatus` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.ewk` (24 bytes): 2 records of `cEmWorkRateTable` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mWorkRate` | `mWorkRateStatus` |
| --- | --- |
| 0.97 | 2 |
| 1.05 | 2 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 4 values compared.

## Data model

An `rEmWorkRateTable` (`.ewk`, 165 files) holds an enemy's speed multiplier per status: `cEmWorkRateCtrl::changeWorkRateNo(statusNo)` takes row `statusNo` and sets the work rate (`cpWorkRate::setSpeed`), the row's status type one of script, normal or rage.

<!-- data-model:generated begin -->
The classes `rEmWorkRateTable` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmWorkRateTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEmWorkRateTable`](../../data-classes/game-data-tables/cEmWorkRateTable.md) | An enemy's speed in one status. | `MtObject` | 2 |
| `rEmWorkRateTable::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmWorkRateTable`

No data members.

### Nested types

#### `rEmWorkRateTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEmWorkRateTable` | 2 | 16 | [`cEmWorkRateTable`](../../data-classes/game-data-tables/cEmWorkRateTable.md) |

### Readers

- `cEmWorkRateCtrl::changeWorkRateNo` (`recompilation/src/DD_ONLINE/prog/cEmWorkRateCtrl.cpp`)
- `cEmWorkRateCtrl::setEmWorkRateRes` (`recompilation/src/DD_ONLINE/prog/cEmWorkRateCtrl.cpp`)
- `cEmWorkRateCtrl::updateEmWorkRate` (`recompilation/src/DD_ONLINE/prog/cEmWorkRateCtrl.cpp`)
- `cpStatusChange::setWorkRateTable` (`recompilation/src/DD_ONLINE/prog/cpStatusChange.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmWorkRateTable`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 329 records of `cEmWorkRateTable` in 165 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 658 values compared in 165 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 165 | 329 | 1 | 2 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.ewk` | 164 | 325 |
| `nativePC/rom/EM/EM#/obj/em/em#/param/*.ewk` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWorkRate` | 0x8 | 329 | 16 | `0.5` | `1.5` | `1` (132), `1.2` (76), `1.1` (43) |
| `mWorkRateStatus` | 0xc | 329 | 3 | `2` | `4` | `2` (311), `3` (12), `4` (6) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.ewk`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 165 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 20 hits in 11 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 141 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010211/obj/em/em010211/params/em010211.ewk` | 24 | `EM/EM010211/obj/em/em010211/params` |
| `nativePC/rom/EM/EM015502/obj/em/em015502/params/em015502.ewk` | 24 | `EM/EM015502/obj/em/em015502/params` |
| `EM/EM010211.arc:obj\em\em010211\params\em010211` | 32 packed, 24 unpacked | `EM` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010211/obj/em/em010211/params/em010211.ewk.json`](/client/02030004-v2/EM/EM010211/obj/em/em010211/params/em010211.ewk.json).
