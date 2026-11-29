---
status: reconstructed
---

# rPlayerExpTable

The player's level curve: one record per level, giving the experience needed and the job points gained *(the purpose is [inferred](../../glossary.md#inferred) from the member and file names; the file's 80 records suggest one per level)*.

## At a glance

| | |
| --- | --- |
| Extension | `.exp` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`; `cPlayerExpTable::DATA_VERSION` is a `u16` 2) |
| [DTI](../../glossary.md#dti) id | `0x2ea55f30` |
| [Base chain](../../glossary.md#base-chain) | `rPlayerExpTable : rTbl2<cPlayerExpTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPlayerExpTable.h`](/recompilation/src/DD_ONLINE/prog/rPlayerExpTable.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cPlayerExpTable>::load` (0x1aa2620), the default `loadCore` (0x1aa2730), then `rPlayerExpTable::loadData` (0x6b5ef0) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width, 8 bytes on disk (`PlayerExpTable.exp`: 80 records, 648 bytes):

| Field | Type | Offset in `cPlayerExpTable` |
| --- | --- | --- |
| `mNeedExp` | `u32` | 0x8 |
| `mGainJobPoint` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/PlayerExpTable.exp` (648 bytes): 80 records of `cPlayerExpTable` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mNeedExp` | `mGainJobPoint` |
| --- | --- |
| 0 | 0 |
| 300 | 200 |
| 800 | 200 |
| 1600 | 300 |
| 2800 | 300 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 160 values compared.

## Data model

The level curve: 80 [`cPlayerExpTable`](../../data-classes/game-data-tables/cPlayerExpTable.md) records, the total experience each level needs (0, 300, 800, 1600, ...) and the job points it gives. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rPlayerExpTable` holds its data in, from the DWARF layout records: 2 types with 2 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPlayerExpTable.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cPlayerExpTable`](../../data-classes/game-data-tables/cPlayerExpTable.md) | One record per level, 80. | `MtObject` | 2 |
| `rPlayerExpTable::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rPlayerExpTable`

No data members.

### Nested types

#### `rPlayerExpTable::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cPlayerExpTable` | 2 | 16 | [`cPlayerExpTable`](../../data-classes/game-data-tables/cPlayerExpTable.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cContextPlayerInfo::getNeedExp` (`shared/cContextPlayerInfo.cpp`)
- `cPlayerExpTable::MyDTI::newInstance` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `getDataNum` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `load` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `loadCore` (`rPlayerExpTable/rPlayerExpTable.cpp`)
- `sGame::LoadPlayerExpTable` (`shared/sGame.cpp`)
- `sGame::getPlayerExpTable` (`shared/sGame.cpp`)
- `save` (`derived/rPlayerExpTable.save.cpp`)
- `~rTbl2` (`rPlayerExpTable/rPlayerExpTable.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 80 records of `cPlayerExpTable` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 160 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 80 | 80 | 80 | 80 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.exp` | 1 | 80 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNeedExp` | 0x8 | 80 | 80 | `0` | `42539000` | `0` (1), `100300` (1), `10510900` (1) |
| `mGainJobPoint` | 0xc | 80 | 31 | `0` | `20000` | `20000` (20), `10000` (19), `200` (2) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/PlayerExpTable.exp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/PlayerExpTable.exp` | 648 | `game_common/param` |
| `game_common.arc:param\PlayerExpTable` | 424 packed, 648 unpacked | rom root |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).
