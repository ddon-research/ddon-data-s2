---
status: reconstructed
---

# rBakeJoint

The player model's joint baking sets for cut scenes and in-game, at high and low detail: per entry a bake setting and a reference joint *([inferred](../../glossary.md#inferred) from the record fields `mBake`, `mRefJnt` and the file names `bake_event_high`, `bake_ingame_low`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.bjt` |
| Version | 3 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x49726b60` |
| [Base chain](../../glossary.md#base-chain) | `rBakeJoint : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rBakeJoint.h`](/recompilation/src/DD_ONLINE/prog/rBakeJoint.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 4 loose files; 4 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 4 of 4 files |
| Save | derived 4 of 4 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cBakeJoint` records. `rBakeJoint::loadCore` (0x6481f0, a [recorded body](../../glossary.md#recorded-body)) reads the record count, replaces `mpData` with a new array of that many records and reads each with `rBakeJoint::loadData` (0x648180): `mBake`, then `mRefJnt` (`u8`).

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt` (520 bytes): 256 records of `cBakeJoint` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mBake` | `mRefJnt` |
| --- | --- |
| false | 255 |
| false | 255 |
| false | 255 |
| false | 255 |
| false | 255 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 512 values compared.

## Data model

A bake file lists, per joint of the player model, whether its pose is baked and the joint it is baked against: 256 entries per file, in four files: `bake_event_high` and `bake_event_low` for cut scenes, `bake_ingame_low` for play and `bake_ingame_npc` for the NPCs *(inferred from the file names)*. The fields' use beyond their names is not in the evidence.

<!-- data-model:generated begin -->
The classes `rBakeJoint` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rBakeJoint.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cBakeJoint`](../../data-classes/animation-and-motion/cBakeJoint.md) | One joint of the player model: whether its pose is baked and the joint it is baked against; 256 per file. | `MtObject` | 2 |
| `rBakeJoint::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rBakeJoint`

No data members.

### Nested types

#### `rBakeJoint::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cBakeJoint` | 2 | 16 | [`cBakeJoint`](../../data-classes/animation-and-motion/cBakeJoint.md) |

### Readers

- `cpBakeJoint::getResource` (`recompilation/src/DD_ONLINE/prog/cpBakeJoint.cpp`)
- `cpBakeJoint::setResource` (`recompilation/src/DD_ONLINE/prog/cpBakeJoint.cpp`)
- `cpBakeJointHuman::initBake` (`recompilation/src/DD_ONLINE/prog/cpBakeJointHuman.cpp`)
- `rTbl2<cBakeJoint>::allocData` (`recompilation/src/DD_ONLINE/prog/rBakeJoint.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rBakeJoint`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 1,024 records of `cBakeJoint` in 4 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2,048 values compared in 4 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 4 | 1,024 | 256 | 256 | 256 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl#/param/etc/*.bjt` | 4 | 1,024 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mBake` | 0x8 | 1,024 | 2 |  |  | `false` (763), `true` (261) |
| `mRefJnt` | 0x9 | 1,024 | 17 | `4` | `255` | `255` (763), `4` (156), `12` (32) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 4 DTI ids in `lng_jpn.lrc` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt` | 520 | `Human/obj/pl/pl000000/param/etc` |
| `nativePC/rom/Human/obj/pl/pl000000/param/etc/bake_ingame_low.bjt` | 520 | `Human/obj/pl/pl000000/param/etc` |
| `Human.arc:obj\pl\pl000000\param\etc\bake_ingame_npc` | 64 packed, 520 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt.json).
