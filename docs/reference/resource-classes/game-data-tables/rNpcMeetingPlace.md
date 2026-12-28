---
status: reconstructed
---

# rNpcMeetingPlace

Where an NPC is met: each record gives an NPC id, a [stage](../../glossary.md#stage) and a start-position number *(the purpose is [inferred](../../glossary.md#inferred) from the member and class names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nmp` |
| Version | `u32` at 0x0 = 0 (`getDataVersion()`, `cNpcMeetingPlace::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x52b0ad9a` |
| [Base chain](../../glossary.md#base-chain) | `rNpcMeetingPlace : rTbl2<cNpcMeetingPlace> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNpcMeetingPlace.h`](/recompilation/src/DD_ONLINE/prog/rNpcMeetingPlace.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcMeetingPlace>::load` (0x1a9ff90), the default `loadCore` (0x1aa00a0), then `rNpcMeetingPlace::loadData` (0x6ae320) per record, 12 bytes on disk (`NpcMeetingPlace.nmp`: 13 records, 164 bytes):

| Field | Type | Offset in `cNpcMeetingPlace` |
| --- | --- | --- |
| `mNpcId` | `u32` | 0x8 |
| `mStageNo` | `s32` | 0xc |
| `mStartPosNo` | `u32` | 0x10 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/NpcMeetingPlace.nmp` (164 bytes): 13 records of `cNpcMeetingPlace` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mNpcId` | `mStageNo` | `mStartPosNo` |
| --- | --- | --- |
| 1027 | 200 | 51 |
| 1035 | 203 | 6 |
| 1017 | 200 | 52 |
| 1020 | 200 | 54 |
| 1025 | 200 | 53 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 39 values compared.

## Data model

Where 13 NPCs are met: each [`cNpcMeetingPlace`](../../data-classes/game-data-tables/cNpcMeetingPlace.md) names an NPC (Alan, Zerkin, Logan, Hancock, Cornelia, ...), a stage (The White Dragon Temple, Cave Harbor, Dana Centrum, Clan Hall) and a start position. See [NPCs](../../../explanation/features/npcs.md).

<!-- data-model:generated begin -->
The classes `rNpcMeetingPlace` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNpcMeetingPlace.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cNpcMeetingPlace`](../../data-classes/game-data-tables/cNpcMeetingPlace.md) | 13 NPCs and where they are met. | `MtObject` | 3 |
| `rNpcMeetingPlace::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rNpcMeetingPlace`

No data members.

### Nested types

#### `rNpcMeetingPlace::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cNpcMeetingPlace` | 3 | 24 | [`cNpcMeetingPlace`](../../data-classes/game-data-tables/cNpcMeetingPlace.md) |

### Readers

- `sNpcManager::createResource` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getMeetingPlace` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sQuestManagerExt::getCycleContentEntryStage` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sQuestManagerExt::getCycleContentEntryStartPos` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sQuestManagerExt::getEndContentEntryStage` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- `sQuestManagerExt::getEndContentEntryStartPos` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcMeetingPlace`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 13 records of `cNpcMeetingPlace` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 39 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 13 | 13 | 13 | 13 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/*.nmp` | 1 | 13 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNpcId` | 0x8 | 13 | 13 | `503` | `2513` | `1013` (1), `1016` (1), `1017` (1) |
| `mStageNo` | 0xc | 13 | 4 | `200` | `930` | `200` (8), `203` (2), `930` (2) |
| `mStartPosNo` | 0x10 | 13 | 12 | `1` | `71` | `6` (2), `1` (1), `2` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/npc/npc_common/etc/npc/NpcMeetingPlace.nmp`.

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
| `nativePC/rom/npc/npc_common/etc/npc/NpcMeetingPlace.nmp` | 164 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\NpcMeetingPlace` | 104 packed, 164 unpacked | `npc` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/NpcMeetingPlace.nmp.json`](/client/02030004-v2/npc/npc_common/etc/npc/NpcMeetingPlace.nmp.json).
