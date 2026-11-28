---
status: reconstructed
---

# rEnemyStatusChange

An enemy's status changes, as groups of steps: each record belongs to a group and sub-step, names the next sub-step, a trigger type with its parameters, a repeat setting, and the status it changes to *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.est` |
| Version | `u32` at 0x0 = 9 (`getDataVersion()`, `cEnemyStatusChange::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x4af114b6` |
| [Base chain](../../glossary.md#base-chain) | `rEnemyStatusChange : rTbl2<cEnemyStatusChange> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyStatusChange.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 295 loose files; 295 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 295 of 295 files (all-roots run t649) |
| Save | own 0; derived 295 of 295 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEnemyStatusChange>::load` (0x1a8c0c0), the default `loadCore` (0x1a8c1d0), then `rEnemyStatusChange::loadData` (0x66ee70) per record, 58 bytes on disk (`em010100.est`: 5 records, 298 bytes; `em010904.est`: 3 records, 182 bytes; `em015830.est`: 9 records, 530 bytes). The read order differs from the member order:

| Order | Field | Type | Offset in `cEnemyStatusChange` |
| --- | --- | --- | --- |
| 1 | `mGroupNo`, `mGroupSubNo`, `mNextGroupSubNo` | `u32` x 3 (`nDDOIO::readData`) | 0x8, 0xc, 0x10 |
| 2 | `mNextGroupSubOneGo` | `bool`, one byte | 0x14 |
| 3 | `mSelectNo` | `u32` (`readU32`) | 0x28 |
| 4 | `mType`, `mRepeatSetting`, `mChangeStatus` | `u32` x 3 (`readU32`) | 0x18, 0x20, 0x24 |
| 5 | `mSystemParamWait` | `f32` (`readF32`) | 0x40 |
| 6 | `mParam[0..1]` | `f32` x 2 | 0x2c |
| 7 | `mSystemParam[0..2]` | `f32` x 3 | 0x34 |
| 8 | `mBitContrlCommand` | `u32` (`nDDOIO::readData`) | 0x44 |
| 9 | `mTypeReverse` | `bool`, one byte | 0x1c |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.est` (298 bytes): 5 records of `cEnemyStatusChange` (72 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mGroupNo` | 0 | 0 | 1 | 1 | 1 |
| `mGroupSubNo` | 0 | 0 | 0 | 0 | 0 |
| `mNextGroupSubNo` | 0 | 0 | 0 | 0 | 0 |
| `mNextGroupSubOneGo` | false | false | false | false | false |
| `mType` | 11 | 13 | 18 | 18 | 18 |
| `mTypeReverse` | false | false | false | false | false |
| `mRepeatSetting` | 2 | 2 | 1 | 1 | 1 |
| `mChangeStatus` | 10 | 3 | 8 | 8 | 8 |

The first 8 of 13 members. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 55 values compared.

## Data model

An `rEnemyStatusChange` (`.est`, 295 files) is an enemy's status script: grouped steps, each with a trigger condition (`CHECK_STATUS_TYPE`: set-up, HP zero, an HP percentage, a frame, an action), how it repeats, the status it changes (`mChangeStatus`, `mSelectNo`) and how (`BIT_COMMAND_TYPE`), and the step that follows. `cpStatusChange::repeat_ExecFunc` runs a step: it sets the status bit, the context and the next group.

<!-- data-model:generated begin -->
The classes `rEnemyStatusChange` holds its data in, from the DWARF layout records: 2 types with 13 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rEnemyStatusChange.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEnemyStatusChange`](../../data-classes/game-data-tables/cEnemyStatusChange.md) | One step of an enemy's status script: its condition, the status it changes and the step that follows. | `MtObject` | 13 |
| `rEnemyStatusChange::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rEnemyStatusChange`

No data members.

### Nested types

#### `rEnemyStatusChange::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEnemyStatusChange` | 13 | 72 | [`cEnemyStatusChange`](../../data-classes/game-data-tables/cEnemyStatusChange.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyStatusChange::MyDTI::newInstance` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `cpStatusChange::repeat_ExecFunc` (`shared/cpStatusChange.cpp`)
- `cpStatusChange::setEnemyStatusChangeRes` (`shared/cpStatusChange.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `getDataNum` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `load` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `loadCore` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `save` (`derived/rEnemyStatusChange.save.cpp`)
- `~rTbl2` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 295 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 31 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 172 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.est` | 298 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015830/obj/em/em015830/params/em015830.est` | 530 | `EM/EM015830/obj/em/em015830/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 72 packed, 298 unpacked | `EM` |
