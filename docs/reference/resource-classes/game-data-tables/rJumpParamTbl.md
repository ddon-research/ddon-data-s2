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
| Header | [`recompilation/src/DD_ONLINE/prog/rJumpParamTbl.h`](/recompilation/src/DD_ONLINE/prog/rJumpParamTbl.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 14 loose files; 14 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 14 of 14 files |
| Save | own 0; derived 14 of 14 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cJumpParam>::load` (0x1a97b70), the default `loadCore` (0x1a97c80), then `rJumpParamTbl::loadData` (0x690850, a [proven body](../../glossary.md#body)) per record, 25 bytes on disk (`commonjmpparam.jmp`: 40 records, 1,008 bytes; `job04jmpparam.jmp`: 9 records, 233 bytes; `job09jmpparam.jmp`: 28 records, 708 bytes). It returns false for a null record; otherwise, in member order:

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

`nativePC/rom/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp` (1,008 bytes): 40 records of `cJumpParam` (48 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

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
The classes `rJumpParamTbl` holds its data in: 2 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `cJob09Custom06Jump::init` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- `cJob09Custom06Jump::move` (`recompilation/src/DD_ONLINE/prog/cJob09Action.cpp`)
- `cJumpParamCtrl::addInitialize` (`recompilation/src/DD_ONLINE/prog/cJumpParamCtrl.cpp`)
- `cJumpParamCtrl::initialize` (`recompilation/src/DD_ONLINE/prog/cJumpParamCtrl.cpp`)
- `cJumpParamCtrl::initializeMoveRad` (`recompilation/src/DD_ONLINE/prog/cJumpParamCtrl.cpp`)
- `cpJobBase::setJumpParam` (`recompilation/src/DD_ONLINE/prog/cpJobBase.cpp`)
- `rTbl2<cJumpParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rJumpParamTbl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJumpParamTbl`, which the export leaves out
- `uHuman::setJumpParamTbl` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 323 records of `cJumpParam` in 14 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2,261 values compared in 14 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 14 | 323 | 2 | 19 | 93 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/job#/obj/pl/pl#/param/jump/*.jmp` | 10 | 199 |
| `nativePC/rom/job#_cs#/obj/pl/pl#/param/jump/*.jmp` | 3 | 84 |
| `nativePC/rom/Human/obj/pl/pl#/param/jump/*.jmp` | 1 | 40 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpeedY` | 0x8 | 323 | 99 | `-20` | `73.36` | `0` (45), `9.92` (16), `23` (14) |
| `mSpeedZ` | 0xc | 323 | 42 | `-52.375` | `70` | `0` (217), `6` (12), `13.95` (11) |
| `mGravity` | 0x10 | 323 | 47 | `-70` | `0` | `-2.205` (180), `-3.3075` (26), `-1.65375` (13) |
| `mDampingZ` | 0x14 | 323 | 22 | `0` | `5` | `0.3` (111), `1.5` (84), `0` (52) |
| `mAddMoveSpeedXZ` | 0x18 | 323 | 14 | `0` | `13` | `4.25` (156), `2.125` (65), `0` (55) |
| `mIsAwakening` | 0x1c | 323 | 2 |  |  | `false` (301), `true` (22) |
| `mAwakeJumpAdd` | 0x20 | 323 | 6 | `0.8` | `3.95` | `3.95` (306), `2` (9), `0.8` (5) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp`.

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

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/jump/commonjmpparam.jmp.json).
