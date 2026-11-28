---
status: reconstructed
---

# rJumpParamTbl

The player's jump parameters: each record gives the vertical and forward speed, gravity, forward damping and an added ground speed, and whether it is an awakened jump with its extra height. One common table and one per job (`commonjmpparam.jmp`, `job04jmpparam.jmp`) *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.jmp` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cJumpParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x00d156c3` |
| [Base chain](../../glossary.md#base-chain) | `rJumpParamTbl : rTbl2<cJumpParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rJumpParamTbl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 14 loose files; 14 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 14 of 14 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 14 of 14 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cJumpParam>::load` (0x1a97b70), the default `loadCore` (0x1a97c80), then `rJumpParamTbl::loadData` (0x690850, approximate) per record, 25 bytes on disk (`commonjmpparam.jmp`: 40 records, 1,008 bytes; `job04jmpparam.jmp`: 9 records, 233 bytes; `job09jmpparam.jmp`: 28 records, 708 bytes). It returns false for a null record; otherwise, in member order:

| Field | Type | Offset in `cJumpParam` |
| --- | --- | --- |
| `mSpeedY`, `mSpeedZ` | `f32` (`readF32`) | 0x8, 0xc |
| `mGravity` | `f32` | 0x10 |
| `mDampingZ` | `f32` | 0x14 |
| `mAddMoveSpeedXZ` | `f32` | 0x18 |
| `mIsAwakening` | `bool`, one byte read inline from the reader's buffer (false when the refill fails) | 0x1c |
| `mAwakeJumpAdd` | `f32` | 0x20 |

`mComment` (`MtString`, 0x28) is never read from the file. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp` (1,008 bytes): 40 records of `cJumpParam` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mSpeedY` | `mSpeedZ` | `mGravity` | `mDampingZ` | `mAddMoveSpeedXZ` | `mIsAwakening` | `mAwakeJumpAdd` |
| --- | --- | --- | --- | --- | --- | --- |
| 24.7 | 13.95 | -2.205 | 0.3 | 4.25 | true | 3.95 |
| 24.7 | 22.9 | -2.205 | 0.3 | 4.25 | true | 3.95 |
| 0 | 0 | -2.205 | 0.3 | 4.25 | false | 3.95 |
| 7 | -5 | -2.205 | 0.3 | 0 | false | 3.95 |
| 7 | 5 | -2.205 | 0.3 | 0 | false | 3.95 |

1 member the dump does not print and the extractor does not name is left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 280 values compared.

## Data model

How the player jumps: [`cJumpParam`](../../data-classes/game-data-tables/cJumpParam.md) records of speed, gravity and damping, a common table and one per job. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rJumpParamTbl` holds its data in, from the DWARF layout records: 2 types with 8 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rJumpParamTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cJumpParam`](../../data-classes/game-data-tables/cJumpParam.md) | The jumps of the common table and of each job. | `MtObject` | 8 |
| `rJumpParamTbl::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rJumpParamTbl`

No data members.

### Nested types

#### `rJumpParamTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cJumpParam` | 8 | 48 | [`cJumpParam`](../../data-classes/game-data-tables/cJumpParam.md) |

### Readers

- `allocData` (`shared/rJumpParamTbl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cJumpParam::MyDTI::newInstance` (`shared/rJumpParamTbl.cpp`)
- `cpJobBase::setJumpParam` (`shared/cpJobBase.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rJumpParamTbl.cpp`)
- `getDataNum` (`shared/rJumpParamTbl.cpp`)
- `load` (`shared/rJumpParamTbl.cpp`)
- `loadCore` (`shared/rJumpParamTbl.cpp`)
- `save` (`derived/rJumpParamTbl.save.cpp`)
- `uHuman::setJumpParamTbl` (`shared/uHuman.cpp`)
- `~rTbl2` (`shared/rJumpParamTbl.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 14 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 10 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp` | 1,008 | `Human/obj/pl/pl000000/param/jump` |
| `nativePC/rom/job04/obj/pl/pl000000/param/jump/job04jmpparam.jmp` | 233 | `job04/obj/pl/pl000000/param/jump` |
| `job01.arc:obj\pl\pl000000\param\jump\job01jmpparam` | 152 packed, 383 unpacked | `.` |
