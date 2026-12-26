---
status: reconstructed
---

# rAnimalData

The positions and orientations at which animals are placed in the player's room (`MyRoom`, [stage](../../glossary.md#stage) `st0211`) *([inferred](../../glossary.md#inferred) from the members and the one file's folder)*.

## At a glance

| | |
| --- | --- |
| Extension | `.aml` |
| Version | `u32` at 0x0 = 0 (`getDataVersion()`, `cAnimalData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x41c5c0ce` |
| [Base chain](../../glossary.md#base-chain) | `rAnimalData : rTbl2<cAnimalData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAnimalData.h`](/recompilation/src/DD_ONLINE/prog/rAnimalData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole; every load method proven |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cAnimalData>::load` (0x1a73950), the default `loadCore` (0x1a73a60), then `rAnimalData::loadData` (0x6418b0) per record, which returns false for a null record:

| Field | Type | Offset in `cAnimalData` |
| --- | --- | --- |
| `mPos` | `MtVector3` (`readV3`) | 0x10 |
| `mAngle` | `MtVector3` (`readV3`) | 0x20 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/scr/st0211/etc/st0211.aml` (344 bytes): 14 records of `cAnimalData` (48 bytes each), the first 5 shown. Decoded by the reconstruction's own load (the [harness](../../glossary.md#harness)'s field dump), at [DWARF](../../glossary.md#dwarf)'s offsets and widths.

| `mPos` † | `mAngle` † |
| --- | --- |
| {X: 3292.94, Y: -112.087, Z: -736.425} | {X: -0, Y: -0.628993, Z: 0} |
| {X: 4964.29, Y: -191.205, Z: -970.687} | {X: -0, Y: -1.42133, Z: 0} |
| {X: 3895.91, Y: -85.7779, Z: -433.066} | {X: -0, Y: -0.913587, Z: 0} |
| {X: 3907.75, Y: -114.231, Z: -1084.55} | {X: -0, Y: -0.787052, Z: 0} |
| {X: 3425.17, Y: -81.1031, Z: 244.211} | {X: -0, Y: -2.47517, Z: 0} |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON names none of the printed members: not compared.

## Data model

An `rAnimalData` lists positions and rotations of animals placed in a stage. The one file, `st0211.aml`, holds 14 records for stage 211, "Arisen's Room" (`stage_list.slt`); which animal stands there the file does not say *(inferred from the members' names)*.

<!-- data-model:generated begin -->
The classes `rAnimalData` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAnimalData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAnimalData`](../../data-classes/game-data-tables/cAnimalData.md) | Where an ambient animal stands and which way it faces. | `MtObject` | 2 |
| `rAnimalData::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rAnimalData`

No data members.

### Nested types

#### `rAnimalData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAnimalData` | 2 | 48 | [`cAnimalData`](../../data-classes/game-data-tables/cAnimalData.md) |

### Readers

- `rTbl2<cAnimalData>::allocData` (`recompilation/src/DD_ONLINE/prog/rAnimalData.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAnimalData`, which the export leaves out
- `uStageMyRoom::initAnimal` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)
- `uStageMyRoom::uStageMyRoom` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 14 records of `cAnimalData` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 0 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 14 | 14 | 14 | 14 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/scr/st#/etc/*.aml` | 1 | 14 |

#### Field values

No field holds a printed value.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/scr/st0211/etc/st0211.aml`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row: `u32` version, `u32` record count (14 in the sample), then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.aml` | 344 | `MyRoom/scr/st0211/etc` |
| `MyRoom.arc:scr\st0211\etc\st0211` | 296 packed, 344 unpacked | rom root |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/scr/st0211/etc/st0211.aml.json`](/client/02030004-v2/MyRoom/scr/st0211/etc/st0211.aml.json).
