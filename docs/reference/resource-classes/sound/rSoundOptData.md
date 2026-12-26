---
status: reconstructed
---

# rSoundOptData

The sound options table: per option category and item, a value for each of 6 channels *([inferred](../../glossary.md#inferred) from the record fields `mCategory`, `mItem`, `mChannel[6]` and the file name `option.sot`; what the channels are is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sot` |
| Version | 1 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x6b3ced04` |
| [Base chain](../../glossary.md#base-chain) | `rSoundOptData : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundOptData.h`](/recompilation/src/DD_ONLINE/prog/rSoundOptData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1 of 1 file |
| Save | derived 1 of 1 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cSoundOptData` records, read by `rTbl2<cSoundOptData>::load` (0x1aa71a0) and `loadCore` (0x1aa72b0). `rSoundOptData::loadData` (0x6bd830) reads per record `mCategory`, `mItem` and `mChannel[0]` to `[5]`. The file holds 15 records.

## Sample values

`nativePC/rom/sound/sound_common/sound/set/option.sot` (488 bytes): 15 records of `cSoundOptData` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mCategory` | `mItem` | `mChannel` † |
| --- | --- | --- |
| 2 | 0 | [2, -1, -1, -1, …] (6) |
| 2 | 1 | [1, -1, -1, -1, …] (6) |
| 3 | 0 | [80, 81, -1, -1, …] (6) |
| 1 | 4 | [20, 40, 78, -1, …] (6) |
| 3 | 1 | [10, 30, 31, 70, …] (6) |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 30 values compared.

## Data model

`option.sot` maps the sound options to channels: each of its 15 records an option category (0 to 3) and item, and up to six channel numbers the item sets, the unused ones -1. Category 3 has five items and category 1 six; what the categories and the channel numbers name is not in the evidence.

<!-- data-model:generated begin -->
The classes `rSoundOptData` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundOptData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cSoundOptData`](../../data-classes/sound/cSoundOptData.md) | One item of the sound options: its category and item number and the up to 6 channel numbers it sets; 15 in the one file. | `MtObject` | 3 |
| `rSoundOptData::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundOptData`

No data members.

### Nested types

#### `rSoundOptData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cSoundOptData` | 3 | 40 | [`cSoundOptData`](../../data-classes/sound/cSoundOptData.md) |

### Readers

- `sSoundExt::loadCommonData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundOptData`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 15 records of `cSoundOptData` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 30 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 15 | 15 | 15 | 15 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/*.sot` | 1 | 15 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCategory` | 0x8 | 15 | 4 | `0` | `3` | `1` (6), `3` (5), `0` (2) |
| `mItem` | 0xc | 15 | 6 | `0` | `5` | `0` (4), `1` (3), `2` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/sound/sound_common/sound/set/option.sot`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `sound/sound_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/option.sot` | 488 | `sound/sound_common/sound/set` |
| `sound/sound_common.arc:sound\set\option` | 152 packed, 488 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/option.sot.json`](/client/02030004-v2/sound/sound_common/sound/set/option.sot.json).
