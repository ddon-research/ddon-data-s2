---
status: reconstructed
---

# rkThinkData

An enemy's thinking tables: lists of think records, each a table type, flags, distance, angle and height windows, the action to take and the function to call; one file per enemy kind, plus one for NPCs *([inferred](../../glossary.md#inferred) from the members and the file names `think…`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pen` |
| Version | 20 (`DATA_VERSION`): `u32` at 0x4 after the magic `pen\0` (0x6e6570); 20 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x593653d3` |
| [Base chain](../../glossary.md#base-chain) | `rkThinkData : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rkThinkData.h`](/recompilation/src/DD_ONLINE/prog/rkThinkData.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 381 loose; 381 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 381 of 381 files |
| Save | own 381 of 381 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rkThinkData::load` (0x6919e0) reads the magic and the version (either wrong returns false), then `mArrayListNum` lists. For each list it reads the record count and the list's byte size; when the size is not zero it allocates that many bytes (16-byte aligned), constructs a `kTHINKDATA` in place for each record and calls its `load`, and stores the block in `mpArray[type]` and the count in `mArrayNum[type]`. A `kTHINKDATA` holds `tbltype` (0x8), `flg` and `userflg` (`u64`), `lengA`/`lengB`, `angleA`/`angleB`, `heightA`/`heightB` (`f32`), `actionNo`, `thintblListIdx`, `functype`, `funcno`, `value` and more.

`rkThinkData::save` (0x691ba0) writes the magic, the version and the list count, then per list the count, the byte size rounded up to 16 (`(n × sizeof(kTHINKDATA) + 15) & ~15`) and each record by `kTHINKDATA::save`.

## Data model

An enemy's think tables: up to 128 tables of rows, each row a set of ranges (distance, angle, height to the target), up to three condition functions and the action it picks when they hold. The names show this much. *(inferred)*

The values are now read over every file. The 381 entries are 78 distinct files, since many enemies ship the same think file; together they fill 3,622 tables with 60,727 rows, from 10 to 120 tables per file. Which action each `action_no` starts and what each condition function (`functype`, `funcno`) tests are still open: the files give the numbers, and the code that runs them is not read here.

<!-- data-model:generated begin -->
The classes `rkThinkData` holds its data in: 2 types with 28 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rkThinkData.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`kTHINKDATA`](../../data-classes/ai-and-fsm/kTHINKDATA.md) | One row of a think table: ranges of distance, angle and height, up to three condition functions and the action they pick. *(inferred)* | `MtObject` | 28 |
| `rkThinkData::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rkThinkData`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `kTHINKDATA* [128]` |  | Up to 128 think tables, each an array of `kTHINKDATA` rows. *(inferred: the name and type)* |
| 0x470 | `mArrayNum` | `u32[128]` |  | The number of rows in each of the 128 tables. *(inferred)* |
| 0x670 | `mArrayListNum` | `u32` |  | How many of the 128 tables the file uses. *(inferred: the name)* |

### Nested types

#### `rkThinkData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `kTHINKDATA` | 28 | 168 | [`kTHINKDATA`](../../data-classes/ai-and-fsm/kTHINKDATA.md) |

### Readers

- `cEnemyThinkName::cEnemyThink::castUserFunc` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::castUserFuncExec` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cThinkMgrName::cThinkMgr::rndIdxCnt` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::setMainThinkTbl` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::setResetThinkTbl` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::setThinkTbl` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkCheck` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkScriptFlgCheck_Sub` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::thinkScriptSet` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkMgr::usrThinkCheck` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cThinkMgrName::cThinkTblList::setThinkTblList` (`recompilation/src/DD_ONLINE/prog/cThinkMgr.cpp`)
- `cpEnemyThink::setTargetThinkMgr` (`recompilation/src/DD_ONLINE/prog/cpEnemyThink.cpp`)
- `cpPawnThink::setModeHumanEnemy` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::setModePartyNpc` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `cpPawnThink::setTargetThinkMgr` (`recompilation/src/DD_ONLINE/prog/cpPawnThink.cpp`)
- `sNpcManager::createResource` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getThinkData` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)
- `uNpc::changeThinkToPlayer` (`recompilation/src/DD_ONLINE/prog/uNpc.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 381 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 381 loaded by the [harness](../../glossary.md#harness) |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 37 in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 29 in `lng_jpn.lrc` |

## Layout differences

The byte size before each list is the size of the PC's 32-bit records; the PS4 build's `kTHINKDATA` differs in size *(inferred from the [census](../../glossary.md#census)'s verdict)*. The host rewrites the sizes and records to the PS4 layout at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011016/obj/em/emParams/thinkhm_warrior.pen` | 40,328 | `EM/EM011016/obj/em/emParams` |
| `nativePC/rom/EM/EM015721/obj/em/emParams/thinkVer2_015720.pen` | 64,760 | `EM/EM015721/obj/em/emParams` |
| `pawn.arc:obj\npc\npcthink` | 216 packed, 4,048 unpacked | `.` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011006/obj/em/emParams/thinkhm_warrior.pen.json`](/client/02030004-v2/EM/EM011006/obj/em/emParams/thinkhm_warrior.pen.json).
