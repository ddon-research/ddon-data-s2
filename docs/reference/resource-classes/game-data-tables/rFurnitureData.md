---
status: reconstructed
---

# rFurnitureData

Where the furniture of the player's room stands: each record places one object (`mOmId`) at a position with an angle. One file, `st0211.fnd`, for the room [stage](../../glossary.md#stage) `st0211` *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.fnd` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cFurnitureData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x3093161c` |
| [Base chain](../../glossary.md#base-chain) | `rFurnitureData : rTbl2<cFurnitureData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rFurnitureData.h`](/recompilation/src/DD_ONLINE/prog/rFurnitureData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), read by the class's own `rFurnitureData::load` (0x67a400, recorded) in place of `rTbl2<cFurnitureData>::load`: it opens an `MtDataReader` with a 4,096-byte buffer, reads the `u32` version and returns false unless it equals `getDataVersion()`, reads the `u32` count, calls `allocData`, then `loadData` per record, stopping with false at the first record that fails.

`rFurnitureData::loadData` (0x67a390) returns false for a null record; otherwise it reads 28 bytes (the one file: 114 records, 3,200 bytes):

| Field | Type | Offset in `cFurnitureData` |
| --- | --- | --- |
| `mOmId` | `u32` (`readU32`) | 0x8 |
| `mPos` | `MtVector3` (`readV3`, 12 bytes) | 0x10 |
| `mAngle` | `MtVector3` (`readV3`, 12 bytes) | 0x20 |

The default `rTbl2<cFurnitureData>::loadCore` (0x1a91550) is also in the [ELF](../../glossary.md#elf). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` (3,200 bytes): 114 records of `cFurnitureData` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mOmId` |
| --- |
| 502930 |
| 502931 |
| 502932 |
| 502933 |
| 502934 |

The 2 members the dump does not print (`mPos`, `mAngle`) are left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON disagrees on all 114 `mOmId` values, and the reconstruction's load decides: the extractor reads each record one `u32` early, so its `OmId` is 0 and its `Pos.X` is 7.04755e-40, the `f32` whose bits are 502930, this load's `mOmId`. Its `Pos` and `Angle` are shifted the same way and are not shown.

## Data model

What stands in the player's room: each [`cFurnitureData`](../../data-classes/game-data-tables/cFurnitureData.md) places one object at a position and angle in the room stage `st0211`, 114 in all. The furniture system's other tables are in [My room data](../../../explanation/resources/my-room-data.md).

<!-- data-model:generated begin -->
The classes `rFurnitureData` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rFurnitureData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cFurnitureData`](../../data-classes/game-data-tables/cFurnitureData.md) | The pieces standing in the room stage `st0211`. | `MtObject` | 3 |
| `rFurnitureData::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rFurnitureData`

No data members.

### Nested types

#### `rFurnitureData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cFurnitureData` | 3 | 48 | [`cFurnitureData`](../../data-classes/game-data-tables/cFurnitureData.md) |

### Readers

- `cFurniture::init` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `cFurniture::setFurnitureLayout` (`recompilation/src/DD_ONLINE/prog/cFurniture.cpp`)
- `rTbl2<cFurnitureData>::allocData` (`recompilation/src/DD_ONLINE/prog/rFurnitureData.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFurnitureData`, which the export leaves out
- `uStageMyRoom::initFurniture` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)
- `uStageMyRoom::uStageMyRoom` (`recompilation/src/DD_ONLINE/prog/uStageMyRoom.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 114 records of `cFurnitureData` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON differs on 114 of 114 values compared in 1 file; the dump's values stand (the first 10 listed):

| File | Record | Field | Key | Dump | Extractor |
| --- | --- | --- | --- | --- | --- |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 0 | `mOmId` | `OmId` | `502930` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 1 | `mOmId` | `OmId` | `502931` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 2 | `mOmId` | `OmId` | `502932` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 3 | `mOmId` | `OmId` | `502933` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 4 | `mOmId` | `OmId` | `502934` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 5 | `mOmId` | `OmId` | `502935` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 6 | `mOmId` | `OmId` | `502936` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 7 | `mOmId` | `OmId` | `502940` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 8 | `mOmId` | `OmId` | `502937` | `0` |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 9 | `mOmId` | `OmId` | `502938` | `0` |

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 114 | 114 | 114 | 114 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/scr/st#/etc/*.fnd` | 1 | 114 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOmId` | 0x8 | 114 | 114 | `502930` | `525120` | `502930` (1), `502931` (1), `502932` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

The room's other tables: [rFurnitureGroup](rFurnitureGroup.md), [rFurnitureItem](rFurnitureItem.md), [rFurnitureLayout](rFurnitureLayout.md) and [rAnimalData](rAnimalData.md) (no edge in the graph links them).

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/scr/st0211/etc/st0211.fnd` | 3,200 | `MyRoom/scr/st0211/etc` |
| `MyRoom.arc:scr\st0211\etc\st0211` | 840 packed, 3,200 unpacked | `.` |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/scr/st0211/etc/st0211.fnd.json`](/client/02030004-v2/MyRoom/scr/st0211/etc/st0211.fnd.json).
