---
status: reconstructed
---

# rHumanEnemyCustomSkill

The custom-skill lists of human enemies: each list has an id and four custom skills, each with its level *([inferred](../../glossary.md#inferred) from the member and file names)*. A [rHumanEnemyPreset](rHumanEnemyPreset.md) names a list by `mCustomSkillListId`. One file, `game_common/param/hmem/customlist.hmcs`.

## At a glance

| | |
| --- | --- |
| Extension | `.hmcs` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cHumanEnemyCustomSkill::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x6c98b385` |
| [Base chain](../../glossary.md#base-chain) | `rHumanEnemyCustomSkill : rTbl2<cHumanEnemyCustomSkill> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rHumanEnemyCustomSkill.h`](/recompilation/src/DD_ONLINE/prog/rHumanEnemyCustomSkill.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cHumanEnemyCustomSkill>::load` (0x1a93e20), the default `loadCore` (0x1a93f30), then `rHumanEnemyCustomSkill::loadData` (0x67e5b0) per record, 36 bytes on disk (the one file: 56 records, 2,024 bytes): nine `u32` through `nDDOIO::readData`, in member order:

| Field | Offset in `cHumanEnemyCustomSkill` |
| --- | --- |
| `mId` | 0x8 |
| `mCustomSkill0` to `mCustomSkill3` | 0xc to 0x18 |
| `mCustomLevel0` to `mCustomLevel3` | 0x1c to 0x28 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/hmem/customlist.hmcs` (2,024 bytes): 56 records of `cHumanEnemyCustomSkill` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mId` | 1 | 2 | 4 | 5 | 6 |
| `mCustomSkill0` | 2 | 2 | 2 | 0 | 1 |
| `mCustomSkill1` | 1 | 4 | 1 | 0 | 0 |
| `mCustomSkill2` | 8 | 0 | 0 | 0 | 5 |
| `mCustomSkill3` | 0 | 0 | 0 | 0 | 4 |
| `mCustomLevel0` | 3 | 3 | 3 | 0 | 3 |
| `mCustomLevel1` | 3 | 3 | 3 | 0 | 0 |
| `mCustomLevel2` | 3 | 0 | 0 | 0 | 3 |

The first 8 of 9 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 504 values compared.

## Data model

The custom skills human enemies fight with: 56 [`cHumanEnemyCustomSkill`](../../data-classes/game-data-tables/cHumanEnemyCustomSkill.md) lists of four skills and their levels, which a [preset](rHumanEnemyPreset.md) names. How a human enemy is assembled: [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rHumanEnemyCustomSkill` holds its data in: 2 types with 9 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rHumanEnemyCustomSkill.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cHumanEnemyCustomSkill`](../../data-classes/game-data-tables/cHumanEnemyCustomSkill.md) | 56 skill lists that presets name. | `MtObject` | 9 |
| `rHumanEnemyCustomSkill::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rHumanEnemyCustomSkill`

No data members.

### Nested types

#### `rHumanEnemyCustomSkill::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cHumanEnemyCustomSkill` | 9 | 48 | [`cHumanEnemyCustomSkill`](../../data-classes/game-data-tables/cHumanEnemyCustomSkill.md) |

### Readers

- `cContextPlayerInfo::setHumanEnemyCustomSkill` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `sEnemyManager::createResource` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyCustomSkill` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyCustomSkill`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 56 records of `cHumanEnemyCustomSkill` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 504 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 56 | 56 | 56 | 56 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/*.hmcs` | 1 | 56 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 56 | 56 | `1` | `57` | `1` (1), `10` (1), `11` (1) |
| `mCustomSkill0` | 0xc | 56 | 11 | `0` | `12` | `1` (15), `2` (11), `4` (7) |
| `mCustomSkill1` | 0x10 | 56 | 10 | `0` | `10` | `1` (9), `8` (9), `0` (8) |
| `mCustomSkill2` | 0x14 | 56 | 9 | `0` | `11` | `0` (21), `8` (10), `5` (8) |
| `mCustomSkill3` | 0x18 | 56 | 7 | `0` | `8` | `0` (34), `5` (7), `4` (6) |
| `mCustomLevel0` | 0x1c | 56 | 5 | `0` | `10` | `3` (19), `5` (15), `7` (13) |
| `mCustomLevel1` | 0x20 | 56 | 5 | `0` | `10` | `3` (17), `5` (14), `7` (13) |
| `mCustomLevel2` | 0x24 | 56 | 5 | `0` | `10` | `0` (21), `5` (11), `3` (10) |
| `mCustomLevel3` | 0x28 | 56 | 5 | `0` | `10` | `0` (35), `7` (9), `5` (5) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/hmem/customlist.hmcs`.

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
| `nativePC/rom/game_common/param/hmem/customlist.hmcs` | 2,024 | `game_common/param/hmem` |
| `game_common.arc:param\hmem\customlist` | 368 packed, 2,024 unpacked | `.` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/hmem/customlist.hmcs.json`](/client/02030004-v2/game_common/param/hmem/customlist.hmcs.json).
