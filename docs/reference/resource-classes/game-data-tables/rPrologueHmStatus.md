---
status: reconstructed
---

# rPrologueHmStatus

Human ("Hm") character stats for the prologue: per job and level, physical and magic attack and defence, four custom skills with their levels and three normal skills *(the purpose is [inferred](../../glossary.md#inferred) from the member and file names, `prologue_status`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.phs` |
| Version | `u32` at 0x0 = 0 (`getDataVersion()`, `cPrologueHmStatus::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x56d164d4` |
| [Base chain](../../glossary.md#base-chain) | `rPrologueHmStatus : rTbl2<cPrologueHmStatus> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPrologueHmStatus.h`](/recompilation/src/DD_ONLINE/prog/rPrologueHmStatus.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cPrologueHmStatus>::load` (0x1aa2a90), the default `loadCore` (0x1aa2ba0), then `rPrologueHmStatus::loadData` (0x6b6170, a [recorded body](../../glossary.md#recorded-body)) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width, 21 bytes on disk with no padding (`prologue_status.phs`: 4 records, 92 bytes). The skills are read as id and level pairs, not in member order:

| Order | Field | Type | Offset in `cPrologueHmStatus` |
| --- | --- | --- | --- |
| 1 | `mJob`, `mLv` | `u8` | 0x8, 0x9 |
| 2 | `mAtk`, `mDef`, `mMAtk`, `mMDef` | `u16` | 0xa to 0x10 |
| 3 | `mCustomId1`, `mCustomId1Lv` | `u8` | 0x12, 0x16 |
| 4 | `mCustomId2`, `mCustomId2Lv` | `u8` | 0x13, 0x17 |
| 5 | `mCustomId3`, `mCustomId3Lv` | `u8` | 0x14, 0x18 |
| 6 | `mCustomId4`, `mCustomId4Lv` | `u8` | 0x15, 0x19 |
| 7 | `mNormalId1`, `mNormalId2`, `mNormalId3` | `u8` | 0x1a to 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/prologue_status.phs` (92 bytes): 4 records of `cPrologueHmStatus` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 |
| --- | --- | --- | --- | --- |
| `mJob` | 1 | 3 | 4 | 5 |
| `mLv` | 15 | 15 | 15 | 15 |
| `mAtk` | 72 | 75 | 48 | 78 |
| `mDef` | 24 | 20 | 9 | 31 |
| `mMAtk` | 48 | 50 | 72 | 78 |
| `mMDef` | 19 | 20 | 24 | 31 |
| `mCustomId1` | 1 | 1 | 1 | 1 |
| `mCustomId2` | 6 | 8 | 3 | 3 |

The first 8 of 17 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 24 values compared.

## Data model

The four characters of the prologue: [`cPrologueHmStatus`](../../data-classes/game-data-tables/cPrologueHmStatus.md) gives each job (Fighter, Hunter, Priest, Shield Sage) at level 15 its stats and skills. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rPrologueHmStatus` holds its data in, from the DWARF layout records: 2 types with 17 fields, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPrologueHmStatus.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cPrologueHmStatus`](../../data-classes/game-data-tables/cPrologueHmStatus.md) | Four prologue jobs at level 15. | `MtObject` | 17 |
| `rPrologueHmStatus::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rPrologueHmStatus`

No data members.

### Nested types

#### `rPrologueHmStatus::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cPrologueHmStatus` | 17 | 32 | [`cPrologueHmStatus`](../../data-classes/game-data-tables/cPrologueHmStatus.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cPrologueHmStatus::MyDTI::newInstance` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `getDataNum` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `load` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `loadCore` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)
- `sPlayerManager::createPrologueHmStatus` (`shared/sPlayerManager.cpp`)
- `save` (`derived/rPrologueHmStatus.save.cpp`)
- `~rTbl2` (`rPrologueHmStatus/rPrologueHmStatus.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 4 records of `cPrologueHmStatus` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 24 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 4 | 4 | 4 | 4 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.phs` | 1 | 4 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJob` | 0x8 | 4 | 4 | `1` | `5` | `1` (1), `3` (1), `4` (1) |
| `mLv` | 0x9 | 4 | 1 | `15` | `15` | `15` (4) |
| `mAtk` | 0xa | 4 | 4 | `48` | `78` | `48` (1), `72` (1), `75` (1) |
| `mDef` | 0xc | 4 | 4 | `9` | `31` | `20` (1), `24` (1), `31` (1) |
| `mMAtk` | 0xe | 4 | 4 | `48` | `78` | `48` (1), `50` (1), `72` (1) |
| `mMDef` | 0x10 | 4 | 4 | `19` | `31` | `19` (1), `20` (1), `24` (1) |
| `mCustomId1` | 0x12 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId2` | 0x13 | 4 | 3 | `3` | `8` | `3` (2), `6` (1), `8` (1) |
| `mCustomId3` | 0x14 | 4 | 2 | `2` | `5` | `2` (2), `5` (2) |
| `mCustomId4` | 0x15 | 4 | 2 | `5` | `7` | `5` (2), `7` (2) |
| `mCustomId1Lv` | 0x16 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId2Lv` | 0x17 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId3Lv` | 0x18 | 4 | 1 | `1` | `1` | `1` (4) |
| `mCustomId4Lv` | 0x19 | 4 | 1 | `1` | `1` | `1` (4) |
| `mNormalId1` | 0x1a | 4 | 2 | `1` | `2` | `1` (3), `2` (1) |
| `mNormalId2` | 0x1b | 4 | 2 | `2` | `3` | `3` (3), `2` (1) |
| `mNormalId3` | 0x1c | 4 | 1 | `0` | `0` | `0` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/prologue_status.phs`.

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
| `nativePC/rom/game_common/param/prologue_status.phs` | 92 | `game_common/param` |
| `game_common.arc:param\prologue_status` | 80 packed, 92 unpacked | rom root |

**See also:** how the game uses this class in [Events, cutscenes and the scenario](../../../explanation/features/events.md).
