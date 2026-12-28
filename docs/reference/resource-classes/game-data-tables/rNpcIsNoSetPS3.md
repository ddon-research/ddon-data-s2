---
status: reconstructed
---

# rNpcIsNoSetPS3

A list of NPC placements, each a [stage](../../glossary.md#stage), a set group, a unit and a [quest](../../glossary.md#quest), that the class name says are not set on the PS3 client *(the purpose is [inferred](../../glossary.md#inferred) from the class and member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nsp` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cNpcIsNoSetPS3::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x1855d631` |
| [Base chain](../../glossary.md#base-chain) | `rNpcIsNoSetPS3 : rTbl2<cNpcIsNoSetPS3> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNpcIsNoSetPS3.h`](/recompilation/src/DD_ONLINE/prog/rNpcIsNoSetPS3.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcIsNoSetPS3>::load` (0x1a9ef90), the default `loadCore` (0x1a9f0a0), then `rNpcIsNoSetPS3::loadData` (0x6ab7b0) per record, 9 bytes on disk with no padding (`NPCIsNoSetPS3.nsp`: 4 records, 44 bytes):

| Field | Type | Offset in `cNpcIsNoSetPS3` |
| --- | --- | --- |
| `mStageNo` | `u16` | 0x8 |
| `mGroupNo` | `u16` | 0xa |
| `mUnitNo` | `u8` | 0xc |
| `mQuestId` | `u32` | 0x10 |

The record has the same fields as [rNpcIsUseJobParamEx](rNpcIsUseJobParamEx.md)'s. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/NPCIsNoSetPS3.nsp` (44 bytes): 4 records of `cNpcIsNoSetPS3` (24 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mStageNo` | `mGroupNo` | `mUnitNo` | `mQuestId` |
| --- | --- | --- | --- |
| 120 | 5 | 13 | 0 |
| 120 | 5 | 11 | 0 |
| 120 | 5 | 8 | 0 |
| 120 | 5 | 7 | 0 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 16 values compared.

## Data model

Four NPC placements the PS3 client leaves out: each [`cNpcIsNoSetPS3`](../../data-classes/game-data-tables/cNpcIsNoSetPS3.md) names a stage (120, Farana Plains), a layout set group and a unit. The stage names come from the stage list.

<!-- data-model:generated begin -->
The classes `rNpcIsNoSetPS3` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNpcIsNoSetPS3.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cNpcIsNoSetPS3`](../../data-classes/game-data-tables/cNpcIsNoSetPS3.md) | Four NPC placements in Farana Plains. | `MtObject` | 4 |
| `rNpcIsNoSetPS3::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rNpcIsNoSetPS3`

No data members.

### Nested types

#### `rNpcIsNoSetPS3::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cNpcIsNoSetPS3` | 4 | 24 | [`cNpcIsNoSetPS3`](../../data-classes/game-data-tables/cNpcIsNoSetPS3.md) |

### Readers

- `sNpcManager::createResource` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcIsNoSetPS3`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 4 records of `cNpcIsNoSetPS3` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 16 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 4 | 4 | 4 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/*.nsp` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 4 | 1 | `120` | `120` | `120` (4) |
| `mGroupNo` | 0xa | 4 | 1 | `5` | `5` | `5` (4) |
| `mUnitNo` | 0xc | 4 | 4 | `7` | `13` | `11` (1), `13` (1), `7` (1) |
| `mQuestId` | 0x10 | 4 | 1 | `0` | `0` | `0` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/npc/npc_common/etc/npc/NPCIsNoSetPS3.nsp`.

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
| `nativePC/rom/npc/npc_common/etc/npc/NPCIsNoSetPS3.nsp` | 44 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\NPCIsNoSetPS3` | 32 packed, 44 unpacked | `npc` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/NPCIsNoSetPS3.nsp.json`](/client/02030004-v2/npc/npc_common/etc/npc/NPCIsNoSetPS3.nsp.json).
