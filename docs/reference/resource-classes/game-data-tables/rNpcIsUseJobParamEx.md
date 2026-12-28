---
status: reconstructed
---

# rNpcIsUseJobParamEx

A list of NPC placements, each a [stage](../../glossary.md#stage), a set group, a unit and a [quest](../../glossary.md#quest), whose NPC uses the extended job parameters *(the purpose is [inferred](../../glossary.md#inferred) from the class, member and file names, `NPCUseJobParam`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ujp` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cNpcIsUseJobParamEx::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x59c3614e` |
| [Base chain](../../glossary.md#base-chain) | `rNpcIsUseJobParamEx : rTbl2<cNpcIsUseJobParamEx> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNpcIsUseJobParamEx.h`](/recompilation/src/DD_ONLINE/prog/rNpcIsUseJobParamEx.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cNpcIsUseJobParamEx>::load` (0x1a9f460), the default `loadCore` (0x1a9f570), then `rNpcIsUseJobParamEx::loadData` (0x6abdb0) per record, 9 bytes on disk with no padding (`NPCUseJobParam.ujp`: 44 records, 404 bytes):

| Field | Type | Offset in `cNpcIsUseJobParamEx` |
| --- | --- | --- |
| `mStageNo` | `u16` | 0x8 |
| `mGroupNo` | `u16` | 0xa |
| `mUnitNo` | `u8` | 0xc |
| `mQuestId` | `u32` | 0x10 |

The record has the same fields as [rNpcIsNoSetPS3](rNpcIsNoSetPS3.md)'s. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/npc/npc_common/etc/npc/NPCUseJobParam.ujp` (404 bytes): 44 records of `cNpcIsUseJobParamEx` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mStageNo` | `mGroupNo` | `mUnitNo` | `mQuestId` |
| --- | --- | --- | --- |
| 500 | 1 | 1 | 60200100 |
| 508 | 1 | 1 | 60200101 |
| 577 | 1 | 1 | 60200102 |
| 821 | 1 | 1 | 60200103 |
| 503 | 1 | 1 | 60200104 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 176 values compared.

## Data model

The NPCs that use the extended job parameters: 44 [`cNpcIsUseJobParamEx`](../../data-classes/game-data-tables/cNpcIsUseJobParamEx.md) placements, one per skill-augmentation trial ("Skill Augmentation: Fighter Trial 1" in Hidell Catacombs, ...), each a stage, set group, unit and quest. The NPC placements themselves are [Stage layouts](../../../explanation/resources/stage-layouts.md)'.

<!-- data-model:generated begin -->
The classes `rNpcIsUseJobParamEx` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNpcIsUseJobParamEx.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cNpcIsUseJobParamEx`](../../data-classes/game-data-tables/cNpcIsUseJobParamEx.md) | One NPC placement per skill-augmentation trial, 44. | `MtObject` | 4 |
| `rNpcIsUseJobParamEx::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rNpcIsUseJobParamEx`

No data members.

### Nested types

#### `rNpcIsUseJobParamEx::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cNpcIsUseJobParamEx` | 4 | 24 | [`cNpcIsUseJobParamEx`](../../data-classes/game-data-tables/cNpcIsUseJobParamEx.md) |

### Readers

- `sNpcManager::createResource` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isNpcUseJobParamEx` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcIsUseJobParamEx`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 44 records of `cNpcIsUseJobParamEx` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 176 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 44 | 44 | 44 | 44 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/npc/npc_common/etc/npc/*.ujp` | 1 | 44 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 44 | 44 | `121` | `872` | `121` (1), `123` (1), `401` (1) |
| `mGroupNo` | 0xa | 44 | 3 | `1` | `4` | `1` (40), `3` (3), `4` (1) |
| `mUnitNo` | 0xc | 44 | 2 | `0` | `1` | `1` (40), `0` (4) |
| `mQuestId` | 0x10 | 44 | 44 | `60200100` | `60217003` | `60200100` (1), `60200101` (1), `60200102` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/npc/npc_common/etc/npc/NPCUseJobParam.ujp`.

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
| `nativePC/rom/npc/npc_common/etc/npc/NPCUseJobParam.ujp` | 404 | `npc/npc_common/etc/npc` |
| `npc/npc_common.arc:etc\npc\NPCUseJobParam` | 240 packed, 404 unpacked | `npc` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/etc/npc/NPCUseJobParam.ujp.json`](/client/02030004-v2/npc/npc_common/etc/npc/NPCUseJobParam.ujp.json).
