---
status: reconstructed
---

# rStatusGainTable

Stat gains bought with dogma: each record gives the dogma needed and the amount a status rises by, one file per status (ability, HP, lost timer and one more) *(the purpose is [inferred](../../glossary.md#inferred) from the member and file names, `ability_gain_table`, `hp_gain_table`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sg_tbl` |
| Version | `u32` at 0x0 = 257 (`getDataVersion()`; `cStatusGain::DATA_VERSION` is a `u16` 257) |
| [DTI](../../glossary.md#dti) id | `0x3a2f1717` |
| [Base chain](../../glossary.md#base-chain) | `rStatusGainTable : rTbl2<cStatusGain> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rStatusGainTable.h`](/recompilation/src/DD_ONLINE/prog/rStatusGainTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 4 loose files; 4 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 4 of 4 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 4 of 4 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cStatusGain>::load` (0x1ab4030), the default `loadCore` (0x1ab4140), then `rStatusGainTable::loadData` (0x708720) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width, 8 bytes on disk (`hp_gain_table.sg_tbl`: 10 records, 88 bytes; `ability_gain_table.sg_tbl`: 5 records, 48 bytes):

| Field | Type | Offset in `cStatusGain` |
| --- | --- | --- |
| `mRequiedDogma` | `u32` | 0x8 |
| `mUpStatusValue` | `u32` | 0xc |

`mRequiedDogma` is DWARF's spelling. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/base/obj/pl/pl000000/param/etc/ability_gain_table.sg_tbl` (48 bytes): 5 records of `cStatusGain` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mRequiedDogma` | `mUpStatusValue` |
| --- | --- |
| 10 | 1 |
| 20 | 1 |
| 50 | 1 |
| 100 | 1 |
| 250 | 1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 5 values compared.

## Data model

Stats bought with dogma: [`cStatusGain`](../../data-classes/game-data-tables/cStatusGain.md) steps of the dogma needed and the rise, one file per status (ability, HP, lost timer and one more).

<!-- data-model:generated begin -->
The classes `rStatusGainTable` holds its data in, from the DWARF layout records: 2 types with 2 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rStatusGainTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cStatusGain`](../../data-classes/game-data-tables/cStatusGain.md) | The gain steps of one status, 4 files. | `MtObject` | 2 |
| `rStatusGainTable::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rStatusGainTable`

No data members.

### Nested types

#### `rStatusGainTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cStatusGain` | 2 | 16 | [`cStatusGain`](../../data-classes/game-data-tables/cStatusGain.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cStatusGain::MyDTI::newInstance` (`rStatusGainTable/rStatusGainTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStatusGainTable/rStatusGainTable.cpp`)
- `getDataNum` (`rStatusGainTable/rStatusGainTable.cpp`)
- `load` (`rStatusGainTable/rStatusGainTable.cpp`)
- `loadCore` (`rStatusGainTable/rStatusGainTable.cpp`)
- `save` (`derived/rStatusGainTable.save.cpp`)
- `~rTbl2` (`rStatusGainTable/rStatusGainTable.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 35 records of `cStatusGain` in 4 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 35 values compared in 4 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 4 | 35 | 5 | 10 | 10 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl#/param/etc/*.sg_tbl` | 4 | 35 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRequiedDogma` | 0x8 | 35 | 8 | `3` | `250` | `7` (10), `5` (9), `3` (8) |
| `mUpStatusValue` | 0xc | 35 | 4 | `1` | `150` | `150` (10), `30` (10), `80` (10) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/obj/pl/pl000000/param/etc/ability_gain_table.sg_tbl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 4 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 4 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/ability_gain_table.sg_tbl` | 48 | `base/obj/pl/pl000000/param/etc` |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/hp_gain_table.sg_tbl` | 88 | `base/obj/pl/pl000000/param/etc` |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/lostTimer_gain_table.sg_tbl` | 88 | `base/obj/pl/pl000000/param/etc` |
| `base.arc:obj\pl\pl000000\param\etc\ability_gain_table` | 32 packed, 48 unpacked | rom root |
