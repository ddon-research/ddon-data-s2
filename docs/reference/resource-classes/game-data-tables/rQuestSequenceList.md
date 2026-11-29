---
status: reconstructed
---

# rQuestSequenceList

The order of [quests](../../glossary.md#quest): each record pairs a sequence number with a quest id *(the purpose is [inferred](../../glossary.md#inferred) from the member and file names, `QuestSequence`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.qsq` |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x317ba376` |
| [Base chain](../../glossary.md#base-chain) | `rQuestSequenceList : rTbl2<cQuestSequence> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rQuestSequenceList.h`](/recompilation/src/DD_ONLINE/prog/rQuestSequenceList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line (`saveData` per record only) |
| Load | 1 of 1 files (all-roots run t649) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cQuestSequence>::load` (0x1aa3500), the default `loadCore` (0x1aa3610), then `rQuestSequenceList::loadData` (0x6b83f0) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width, 8 bytes on disk (`QuestSequence.qsq`: 331 records, 2,656 bytes):

| Field | Type | Offset in `cQuestSequence` |
| --- | --- | --- |
| `mSeqNo` | `u32` | 0x8 |
| `mQstId` | `u32` | 0xc |

The class has an out-of-line `saveData(MtDataWriter&, cQuestSequence*)` (0x6b8420, a [proven body](../../glossary.md#body), [vtable slot](../../glossary.md#vtable-slot) 22, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches) that writes `mSeqNo` and `mQstId` with `nDDOIO::writeData`, but no table-level `save` in the [ELF](../../glossary.md#elf), so the census counts no own round trip; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/quest/QuestSequence.qsq` (2,656 bytes): 331 records of `cQuestSequence` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mSeqNo` | `mQstId` |
| --- | --- |
| 0 | 1 |
| 1 | 2 |
| 2 | 3 |
| 3 | 4 |
| 4 | 5 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 331 values compared.

## Data model

The order of the quests: 331 [`cQuestSequence`](../../data-classes/game-data-tables/cQuestSequence.md) pairs of a sequence number and a quest ("Resolutions and Omens", "The Slumbering God", ...). See [Quests](../../../explanation/features/quests.md).

<!-- data-model:generated begin -->
The classes `rQuestSequenceList` holds its data in, from the DWARF layout records: 2 types with 2 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rQuestSequenceList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cQuestSequence`](../../data-classes/game-data-tables/cQuestSequence.md) | The order of 331 quests. | `MtObject` | 2 |
| `rQuestSequenceList::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rQuestSequenceList`

No data members.

### Nested types

#### `rQuestSequenceList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cQuestSequence` | 2 | 16 | [`cQuestSequence`](../../data-classes/game-data-tables/cQuestSequence.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cQuestResourceManager::initGame` (`shared/cQuestResourceManager.cpp`)
- `cQuestSequence::MyDTI::newInstance` (`rQuestSequenceList/rQuestSequenceList.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rQuestSequenceList/rQuestSequenceList.cpp`)
- `getDataNum` (`rQuestSequenceList/rQuestSequenceList.cpp`)
- `load` (`rQuestSequenceList/rQuestSequenceList.cpp`)
- `loadCore` (`rQuestSequenceList/rQuestSequenceList.cpp`)
- `save` (`derived/rQuestSequenceList.save.cpp`)
- `~rTbl2` (`rQuestSequenceList/rQuestSequenceList.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 331 records of `cQuestSequence` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 331 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 331 | 331 | 331 | 331 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/quest/*.qsq` | 1 | 331 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSeqNo` | 0x8 | 331 | 331 | `0` | `330` | `0` (1), `1` (1), `10` (1) |
| `mQstId` | 0xc | 331 | 331 | `1` | `90020401` | `1` (1), `10` (1), `11` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/quest/QuestSequence.qsq`.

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
| `nativePC/rom/game_common/quest/QuestSequence.qsq` | 2,656 | `game_common/quest` |
| `game_common.arc:quest\QuestSequence` | 1,264 packed, 2,656 unpacked | rom root |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md).
