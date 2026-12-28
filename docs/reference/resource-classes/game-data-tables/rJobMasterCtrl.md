---
status: reconstructed
---

# rJobMasterCtrl

The job masters, one per job: each record names the job, the job level they start at, the talk groups of the first meeting, training and first order, the job's tutorial [quest](../../glossary.md#quest) and the job master's tutorial quest, and the area and area rank they require *([inferred](../../glossary.md#inferred) from the member names; `Traning` is [DWARF](../../glossary.md#dwarf)'s spelling)*. One file, `game_common/etc/jobMasterCtrl.jmc`.

## At a glance

| | |
| --- | --- |
| Extension | `.jmc` (`getExt()`, 0x1a95f90) |
| Version | `u32` at 0x0 = 256 (`getDataVersion()`, `rJobMasterCtrl::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x32328d7f` |
| [Base chain](../../glossary.md#base-chain) | `rJobMasterCtrl : rTbl2<cJobMasterCtrl> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rJobMasterCtrl.h`](/recompilation/src/DD_ONLINE/prog/rJobMasterCtrl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line (`saveData`) |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cJobMasterCtrl>::load` (0x1a95fa0), the default `loadCore` (0x1a960b0), then `rJobMasterCtrl::loadData` (0x68e610) per record, 36 bytes on disk (the one file: 10 records, 368 bytes): nine `u32` through `nDDOIO::readData`, in member order:

| Field | Offset in `cJobMasterCtrl` |
| --- | --- |
| `mJobId` | 0x8 |
| `mStartJobLevel` | 0xc |
| `mFirstTalkGrpSerial`, `mTraningTalkGrpSerial`, `mFirstOrderTalkGrpSerial` | 0x10, 0x14, 0x18 |
| `mJobTutorialQuestId`, `mJobMasterTutorialQuestId` | 0x1c, 0x20 |
| `mAreaId`, `mAreaRank` | 0x24, 0x28 |

The class keeps its per-record writer: `rJobMasterCtrl::saveData` (0x68e6a0, [vtable slot](../../glossary.md#vtable-slot) 22, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches) writes the nine fields back through `nDDOIO::writeData` in the same order. The class has no `save` of its own, so the census counts no own round trip; the reconstruction's derived save writes the same layout.

## Sample values

`nativePC/rom/game_common/etc/jobMasterCtrl.jmc` (368 bytes): 10 records of `cJobMasterCtrl` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mJobId` | 1 | 2 | 3 | 4 | 5 |
| `mStartJobLevel` | 18 | 18 | 18 | 18 | 18 |
| `mFirstTalkGrpSerial` | 13960 | 13968 | 13967 | 13963 | 13964 |
| `mTraningTalkGrpSerial` | 14055 | 14066 | 14060 | 14059 | 14057 |
| `mFirstOrderTalkGrpSerial` | 0 | 14065 | 0 | 0 | 0 |
| `mJobTutorialQuestId` | 60000003 | 60000005 | 60000007 | 60000004 | 60000006 |
| `mJobMasterTutorialQuestId` | 60000050 | 60000054 | 60000052 | 60000051 | 60000053 |
| `mAreaId` | 1 | 5 | 4 | 3 | 2 |

The first 8 of 9 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 90 values compared.

## Data model

The job masters: ten [`cJobMasterCtrl`](../../data-classes/game-data-tables/cJobMasterCtrl.md) records, one per job (Fighter, Seeker, Hunter, Priest, Shield Sage, Sorcerer, Warrior, Element Archer, ...), each with the level it opens at (18), the talk groups, the job's tactics trial ("Fighter Tactics Trial: A Stubborn Shield"), the quest that leads to the master ("Seeking the Master: Fighter") and the area it waits in (Hidell Plains, Mysree Forest, ...). The game's names come from its quest and area tables through ddon-extractor. See [Jobs](../../../explanation/features/jobs.md).

<!-- data-model:generated begin -->
The classes `rJobMasterCtrl` holds its data in: 2 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rJobMasterCtrl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cJobMasterCtrl`](../../data-classes/game-data-tables/cJobMasterCtrl.md) | The ten job masters. | `MtObject` | 9 |
| `rJobMasterCtrl::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rJobMasterCtrl`

No data members.

### Nested types

#### `rJobMasterCtrl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cJobMasterCtrl` | 9 | 48 | [`cJobMasterCtrl`](../../data-classes/game-data-tables/cJobMasterCtrl.md) |

### Readers

- `cQuestResourceManager::getJobMasterCtrlData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cQuestResourceManager::initGame` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_AREA_RANK_UP_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `sNpcManager::getJobMasterState` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sQuestManagerExt::getJobMasterCtrlData` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJobMasterCtrl`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 10 records of `cJobMasterCtrl` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 90 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 10 | 10 | 10 | 10 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.jmc` | 1 | 10 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJobId` | 0x8 | 10 | 10 | `1` | `10` | `1` (1), `10` (1), `2` (1) |
| `mStartJobLevel` | 0xc | 10 | 1 | `18` | `18` | `18` (10) |
| `mFirstTalkGrpSerial` | 0x10 | 10 | 10 | `13960` | `16886` | `13960` (1), `13961` (1), `13962` (1) |
| `mTraningTalkGrpSerial` | 0x14 | 10 | 10 | `14055` | `16888` | `14055` (1), `14057` (1), `14059` (1) |
| `mFirstOrderTalkGrpSerial` | 0x18 | 10 | 7 | `0` | `16889` | `0` (4), `14062` (1), `14065` (1) |
| `mJobTutorialQuestId` | 0x1c | 10 | 10 | `60000003` | `60200050` | `60000003` (1), `60000004` (1), `60000005` (1) |
| `mJobMasterTutorialQuestId` | 0x20 | 10 | 10 | `60000050` | `60200051` | `60000050` (1), `60000051` (1), `60000052` (1) |
| `mAreaId` | 0x24 | 10 | 9 | `1` | `15` | `3` (2), `1` (1), `11` (1) |
| `mAreaRank` | 0x28 | 10 | 4 | `0` | `6` | `0` (5), `5` (3), `3` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/jobMasterCtrl.jmc`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/jobMasterCtrl.jmc` | 368 | `game_common/etc` |
| `game_common.arc:etc\jobMasterCtrl` | 176 packed, 368 unpacked | `.` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md) and [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/jobMasterCtrl.jmc.json`](/client/02030004-v2/game_common/etc/jobMasterCtrl.jmc.json).
