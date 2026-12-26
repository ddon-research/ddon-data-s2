---
status: reconstructed
---

# rHumanEnemyPreset

The presets of human enemies: each preset has an id, names a custom-skill list ([rHumanEnemyCustomSkill](rHumanEnemyCustomSkill.md)) and an equipment list ([rHumanEnemyEquip](rHumanEnemyEquip.md)), an edit type, and three flags: no random montage, no battle-start voice, and its own custom-skill archive *([inferred](../../glossary.md#inferred) from the member and file names; `Randam` is [DWARF](../../glossary.md#dwarf)'s spelling)*. One file, `game_common/param/hmem/preset.hmpre`.

## At a glance

| | |
| --- | --- |
| Extension | `.hmpre` |
| Version | `u32` at 0x0 = 7 (`getDataVersion()`, `cHumanEnemyPreset::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x11e53b6b` |
| [Base chain](../../glossary.md#base-chain) | `rHumanEnemyPreset : rTbl2<cHumanEnemyPreset> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rHumanEnemyPreset.h`](/recompilation/src/DD_ONLINE/prog/rHumanEnemyPreset.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cHumanEnemyPreset>::load` (0x1a94d40), the default `loadCore` (0x1a94e50), then `rHumanEnemyPreset::loadData` (0x67f490) per record, 19 bytes on disk (the one file: 57 records, 1,091 bytes), in member order:

| Field | Type | Offset in `cHumanEnemyPreset` |
| --- | --- | --- |
| `mId` | `u32` | 0x8 |
| `mCustomSkillListId` | `u32` | 0xc |
| `mEquipListId` | `u32` | 0x10 |
| `mEditType` | `u32` | 0x14 |
| `mIsDisableMontageRandam` | `bool`, one byte | 0x18 |
| `mIsDisableBeginBattleVoice` | `bool`, from `readU8() != 0` | 0x19 |
| `mIsOriginalCustomSkillArc` | `bool`, from `readU8() != 0` | 0x1a |

The first five go through `nDDOIO::readData`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/param/hmem/preset.hmpre` (1,091 bytes): 57 records of `cHumanEnemyPreset` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mId` | `mCustomSkillListId` | `mEquipListId` | `mEditType` | `mIsDisableMontageRandam` | `mIsDisableBeginBattleVoice` | `mIsOriginalCustomSkillArc` |
| --- | --- | --- | --- | --- | --- | --- |
| 45 | 1 | 2 | 1 | false | false | false |
| 46 | 2 | 13 | 1 | false | false | false |
| 47 | 4 | 14 | 1 | false | false | false |
| 48 | 5 | 15 | 1 | false | false | false |
| 49 | 6 | 16 | 1 | false | false | false |

`mCustomSkillListId` and `mEquipListId` match the `mId` of [rHumanEnemyCustomSkill](rHumanEnemyCustomSkill.md) and [rHumanEnemyEquip](rHumanEnemyEquip.md) records (1, 2, 4, 5, 6 and 2, 13, 14, 15, 16) *(inferred from the names and the equal values)*.

## Data model

The presets that assemble a human enemy: 57 [`cHumanEnemyPreset`](../../data-classes/game-data-tables/cHumanEnemyPreset.md) records, each naming a [skill list](rHumanEnemyCustomSkill.md) and an [equipment list](rHumanEnemyEquip.md), with an edit type and three switches. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rHumanEnemyPreset` holds its data in: 2 types with 7 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rHumanEnemyPreset.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cHumanEnemyPreset`](../../data-classes/game-data-tables/cHumanEnemyPreset.md) | 57 presets of human enemies. | `MtObject` | 7 |
| `rHumanEnemyPreset::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rHumanEnemyPreset`

No data members.

### Nested types

#### `rHumanEnemyPreset::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cHumanEnemyPreset` | 7 | 32 | [`cHumanEnemyPreset`](../../data-classes/game-data-tables/cHumanEnemyPreset.md) |

### Readers

- `sEnemyManager::createResource` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyCustomSkill` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyEditType` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getHumanEnemyEquipData` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::isHumanEnemyBeginBattleVoice` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::isHumanEnemyMontageRandom` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::isHumanEnemyOriginalCsArc` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyPreset`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 57 records of `cHumanEnemyPreset` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 57 | 57 | 57 | 57 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/*.hmpre` | 1 | 57 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 57 | 57 | `45` | `101` | `100` (1), `101` (1), `45` (1) |
| `mCustomSkillListId` | 0xc | 57 | 49 | `1` | `57` | `1` (2), `2` (2), `31` (2) |
| `mEquipListId` | 0x10 | 57 | 44 | `2` | `68` | `13` (2), `14` (2), `15` (2) |
| `mEditType` | 0x14 | 57 | 7 | `1` | `7` | `1` (29), `2` (9), `7` (8) |
| `mIsDisableMontageRandam` | 0x18 | 57 | 2 |  |  | `false` (45), `true` (12) |
| `mIsDisableBeginBattleVoice` | 0x19 | 57 | 2 |  |  | `false` (47), `true` (10) |
| `mIsOriginalCustomSkillArc` | 0x1a | 57 | 2 |  |  | `false` (56), `true` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/hmem/preset.hmpre`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in an [ARCC](../../glossary.md#arcc) table |

The two list ids are names only; no edge in the graph links the three `hmem` tables.

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/hmem/preset.hmpre` | 1,091 | `game_common/param/hmem` |
| `game_common.arc:param\hmem\preset` | 336 packed, 1,091 unpacked | `.` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/hmem/preset.hmpre.json`](/client/02030004-v2/game_common/param/hmem/preset.hmpre.json).
