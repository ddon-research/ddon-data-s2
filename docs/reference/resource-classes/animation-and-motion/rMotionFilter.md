---
status: reconstructed
---

# rMotionFilter

The player model's one motion filter table: per entry a minimum, middle and maximum value *([inferred](../../glossary.md#inferred) from the record fields `mMin`, `mMiddle`, `mMax` and the file name `motion_filter`; what is filtered is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mot_filter` |
| Version | 2 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x5349c868` |
| [Base chain](../../glossary.md#base-chain) | `rMotionFilter : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rMotionFilter.h`](/recompilation/src/DD_ONLINE/prog/rMotionFilter.h) |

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

An [rTbl2](../../formats/rtbl2.md) table of `cMotionFilter` records, read by `rTbl2<cMotionFilter>::load` (0x1a9cc50) and `loadCore` (0x1a9cd60). `rMotionFilter::loadData` (0x6a4dd0) reads per record `mMin`, `mMiddle` and `mMax`.

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter` (44 bytes): 3 records of `cMotionFilter` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mMin` | `mMiddle` | `mMax` |
| --- | --- | --- |
| -1 | 0 | 0.5 |
| -1 | -0.5 | 0.25 |
| -0.25 | 0 | 0.5 |

## Data model

The player model's one motion filter holds three bands, each a lowest, middle and highest value (-1, 0 and 0.5 in two of them, -0.25, -0.5 and 0.25 in the third). What is filtered is not in the evidence.

<!-- data-model:generated begin -->
The classes `rMotionFilter` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMotionFilter.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cMotionFilter`](../../data-classes/animation-and-motion/cMotionFilter.md) | One band of a value, with its lowest, middle and highest point; 3 in the one file. | `MtObject` | 3 |
| `rMotionFilter::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rMotionFilter`

No data members.

### Nested types

#### `rMotionFilter::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cMotionFilter` | 3 | 24 | [`cMotionFilter`](../../data-classes/animation-and-motion/cMotionFilter.md) |

### Readers

- `cpMotionFilter::setResource` (`recompilation/src/DD_ONLINE/prog/cpMotionFilter.cpp`)
- `cpMotionFilter::update` (`recompilation/src/DD_ONLINE/prog/cpMotionFilter.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionFilter`, which the export leaves out
- `uHuman::initCharacterEditCommon` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uMockUpModel::updateBody` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 3 records of `cMotionFilter` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 3 | 3 | 3 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl#/param/etc/*.mot_filter` | 1 | 3 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMin` | 0x8 | 3 | 2 | `-1` | `-0.25` | `-1` (2), `-0.25` (1) |
| `mMiddle` | 0xc | 3 | 2 | `-0.5` | `0` | `0` (2), `-0.5` (1) |
| `mMax` | 0x10 | 3 | 2 | `0.25` | `0.5` | `0.5` (2), `0.25` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter` | 44 | `Human/obj/pl/pl000000/param/etc` |
| `Human.arc:obj\pl\pl000000\param\etc\motion_filter` | 32 packed, 44 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter.json).
