---
status: reconstructed
---

# rMapSpotStageList

The list of [stage](../../glossary.md#stage) numbers that have map-spot data ([rMapSpotData](rMapSpotData.md)) *([inferred](../../glossary.md#inferred) from the name and its one member, `mStageNo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.msl` |
| Version | `DATA_VERSION` 0 (`u32` at 0x4, after the magic `msl\0`) |
| [DTI](../../glossary.md#dti) id | `0x531bbe21` |
| [Base chain](../../glossary.md#base-chain) | `rMapSpotStageList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rMapSpotStageList.h`](/recompilation/src/DD_ONLINE/prog/rMapSpotStageList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rMapSpotStageList::load` (0x6a4a50, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic, 0x6c736d (`msl\0`).
2. `u32` version, 0.
3. A `u32` count, then that many `Data` records, each by `Data::load`: one `s32` `mStageNo`.

The game cannot write the file: the class inherits `cResource::save`.

## Sample values

`nativePC/rom/ui/gui_cmn/scr/msd/mapSpotStageList.msl` (64 bytes): 13 records of `rMapSpotStageList::Data` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mStageNo` |
| --- |
| 200 |
| 407 |
| 408 |
| 410 |
| 412 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 13 values compared.

## Data model

The map spot stage list names the 13 stages that have an [rMapSpotData](rMapSpotData.md) file, from 200 (The White Dragon Temple) to 905.

<!-- data-model:generated begin -->
The classes `rMapSpotStageList` holds its data in: 3 types with 1 field; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rMapSpotStageList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rMapSpotStageList::Data` | A stage that has map spots. | `MtObject` | 1 |
| `rMapSpotStageList::Data::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rMapSpotStageList::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rMapSpotStageList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rMapSpotStageList::Data*` |  | The stages, 13 in the one file. |
| 0x78 | `mArrayNum` | `u32` |  | Their count. |

### Nested types

#### `rMapSpotStageList::Data`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `s32` |  | The stage, 200 (The White Dragon Temple) to 905; each has an `rMapSpotData` file *(inferred: 13 stages here, 13 `rMapSpotData` files)*. |

#### `rMapSpotStageList::Data::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rMapSpotStageList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sGUIExt::loadResidentResource` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMapSpotStageList`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 13 records of `rMapSpotStageList::Data` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 13 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 13 | 13 | 13 | 13 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/scr/msd/*.msl` | 1 | 13 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 13 | 13 | `200` | `905` | `200` (1), `407` (1), `408` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/ui/gui_cmn/scr/msd/mapSpotStageList.msl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `ui/gui_cmn.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/scr/msd/mapSpotStageList.msl` | 64 | `ui/gui_cmn/scr/msd` |
| `ui/gui_cmn.arc:scr\msd\mapSpotStageList` | 56 packed, 64 unpacked | `nativePC/rom/ui` |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/scr/msd/mapSpotStageList.msl.json`](/client/02030004-v2/ui/gui_cmn/scr/msd/mapSpotStageList.msl.json).
