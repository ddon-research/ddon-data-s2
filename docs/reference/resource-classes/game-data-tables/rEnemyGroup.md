---
status: reconstructed
---

# rEnemyGroup

The game's enemy groups: each record gives a group id, the index of its name message, and the list of enemy ids in the group. One file for the whole game, `game_common/param/enemy_group.emg` *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.emg` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cEnemyGroup::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x6a6070dc` |
| [Base chain](../../glossary.md#base-chain) | `rEnemyGroup : rTbl2<cEnemyGroup> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEnemyGroup.h`](/recompilation/src/DD_ONLINE/prog/rEnemyGroup.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) (written route) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyGroup>::load` (0x1a8a780), the default `loadCore` (0x1a8a890), then `rEnemyGroup::loadData` (0x66b4f0, recorded) per record. A record has a variable length:

1. `mEnemyGroupId` (`u32`, 0x8) and `mMsgIndex` (`u32`, 0xc);
2. a `u32` count of enemies;
3. that many `cEnemyGroup::cEmList` objects (16 bytes in memory), each allocated, read by its inlined `cEmList::load` (one `u32`, `mEmId` at 0x8) and appended to `mEmList` (`MtTypedArray<cEmList>` at 0x10) through `addEmList`.

So on disk a record is 12 bytes plus 4 per enemy. `loadData` returns false for a null record. The one file holds 292 groups in 4,980 bytes, which by that layout is 367 enemy ids.

No `save` of its own; the reconstruction's derived save writes the two fields, the count and the ids back (the written route).

## Sample values

`nativePC/rom/game_common/param/enemy_group.emg` (4,980 bytes): 292 records of `cEnemyGroup` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mEnemyGroupId` | `mMsgIndex` | `mEmList` † |
| --- | --- | --- |
| 1 | 0 | [65792] |
| 2 | 1 | [65793, 544784, 544785, 544786, …] (11) |
| 3 | 2 | [65794] |
| 4 | 3 | [65795, 65797] |
| 5 | 4 | [65796] |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 584 values compared. An `mEmList` entry such as 65792 (0x010100) is an enemy id, named like the `EM/EM010100` folder *(inferred from the folder names)*.

## Data model

An `rEnemyGroup` (`game_common/param/enemy_group.emg`) is the enemy name list: 292 groups, each an id, a message index into the enemy names and the enemy ids that carry the name (group 2, "Goblin Fighter", holds 65793 and its variants). `sEnemyManager::getEnemyGroupId` and `getMsgIndexFromEnemyId` search it; ddon-extractor uses it to name every enemy id.

<!-- data-model:generated begin -->
The classes `rEnemyGroup` holds its data in: 3 types with 4 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEnemyGroup.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEnemyGroup`](../../data-classes/game-data-tables/cEnemyGroup.md) | A group of enemy ids that share one display name. | `MtObject` | 3 |
| [`cEnemyGroup::cEmList`](../../data-classes/game-data-tables/cEnemyGroup.cEmList.md) | One enemy id of the group. | `MtObject` | 1 |
| `rEnemyGroup::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEnemyGroup`

No data members.

### Nested types

#### `rEnemyGroup::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEnemyGroup` | 3 | 48 | [`cEnemyGroup`](../../data-classes/game-data-tables/cEnemyGroup.md) |
| `cEnemyGroup::cEmList` | 1 | 16 | [`cEnemyGroup::cEmList`](../../data-classes/game-data-tables/cEnemyGroup.cEmList.md) |

### Readers

- `rTbl2<cEnemyGroup>::deleteData` (`recompilation/src/DD_ONLINE/prog/rEnemyGroup.cpp`)
- `sEnemyManager::createResource` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getEnemyGroupId` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getMsgIndexFromEnemyGroup` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- `sEnemyManager::getMsgIndexFromEnemyId` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEnemyGroup`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 292 records of `cEnemyGroup` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 584 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 292 | 292 | 292 | 292 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/param/*.emg` | 1 | 292 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEnemyGroupId` | 0x8 | 292 | 292 | `1` (Goblin) | `313` (Black Knight Phantom) | `1` (Goblin) (1), `10` (Gigant Machina) (1), `100` (Witch) (1) |
| `mMsgIndex` | 0xc | 292 | 292 | `0` | `291` | `0` (1), `1` (1), `10` (1) |

The names come from the game's message files (`enemy_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/param/enemy_group.emg`.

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
| `nativePC/rom/game_common/param/enemy_group.emg` | 4,980 | `game_common/param` |
| `game_common.arc:param\enemy_group` | 2,120 packed, 4,980 unpacked | `.` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/enemy_group.emg.json`](/client/02030004-v2/game_common/param/enemy_group.emg.json).
