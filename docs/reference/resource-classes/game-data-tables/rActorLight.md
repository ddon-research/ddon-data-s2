---
status: reconstructed
---

# rActorLight

The point lights that light characters per [stage](../../glossary.md#stage): each record names a stage, a colour, a position and a fall-off range, and `sLightExt` holds the table (`mprActorLight`) *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the owner)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ali` |
| Version | `u16` at 0x4 = 1 (`cActorLight::DATA_VERSION`), after the `rTable` magic `TBL\0` |
| [DTI](../../glossary.md#dti) id | `0x5957ff9c` |
| [Base chain](../../glossary.md#base-chain) | `rActorLight : rTable : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/sLightExt.h`](/recompilation/src/DD_ONLINE/prog/sLightExt.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 2 of 2 files |
| Save | own 2 of 2 [round trips](../../glossary.md#round-trip); derived 0 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An `rTable`, not an `rTbl2`: `rActorLight::load` (0x1ac6690) wraps the stream in a 4,096-byte `MtDataReader` and calls `loadData(MtDataReader&)` (0x1ac6910, a [recorded body](../../glossary.md#recorded-body)):

| Offset | Type | Field |
| --- | --- | --- |
| 0x0 | `u32` | magic, compared with `rTable::mMagic` (4997716, `TBL\0`) |
| 0x4 | `u16` | version, compared with `cActorLight::DATA_VERSION` (1) |
| 0x6 | `u16` | unused (`dmy`) |
| 0x8 | `u32` | record count |
| 0xc | records | each `new (16u) cActorLight`, filled by `loadData(in, pObj)` (inlined) and added to `rTable::mArray` |

A record, `cActorLight`, as [DWARF](../../glossary.md#dwarf) lays it out in memory: `mStageNo` (`s32`, 0x8), `mName` (`MtString`, 0x10), `mColor` (`MtVector3`, 0x20), `mBalance` (`f32`, 0x30), `mShadowAtten` (`MtFloat2`, 0x34), `mPos` (`MtVector3`, 0x40), `mStart` and `mEnd` (`f32`, 0x50 and 0x54). The per-record read is inlined into `loadData`, so its field order on disk is the inlined copy's.

`rActorLight::save` (0x1ac6700, recorded) writes the same layout through an `MtDataWriter` and the inlined `saveData`, starting with `cActorLight::DATA_VERSION` as a `u16`.

## Data model

An `rActorLight` is a list of `cActorLight` records, each one light that a stage adds for its characters: the stage number, a name, an RGB colour, a balance against the stage light, shadow attenuation, a position and a start and end distance *(inferred from the members' names)*. The two files are the same 1,684 bytes: a 12-byte header and 38 records of 44 bytes each. A record on disk holds only the colour, the balance, the two shadow attenuation values, the position and the start and end distances; the stage number and the name are not in the file. The values read as lights: colours up to about 1.8 per channel, balances of -0.1, 0 and 0.5, and fade-out distances of 100, 150 and 250. `sLightExt::stageInit` loads the table `param\actorlight` when a stage starts, but the one actor light it adds takes its colour, balance, position and distances from the code, not from a record. So what each record is for, and what sets its stage number, is still open; `sLightExt::move`, which may read them, is a [stub](../../glossary.md#stub).

<!-- data-model:generated begin -->
The classes `rActorLight` holds its data in: 2 types with 8 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rActorLight.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cActorLight`](../../data-classes/game-data-tables/cActorLight.md) | A light placed for an actor in a stage: its stage, colour, position and fade distances. | `MtObject` | 8 |
| `rActorLight::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rActorLight`

No data members.

### Nested types

#### `rActorLight::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cActorLight` | 8 | 96 | [`cActorLight`](../../data-classes/game-data-tables/cActorLight.md) |

### Readers

- `sLightExt::stageInit` (`recompilation/src/DD_ONLINE/prog/sLightExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 2 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 2 entries in [ARCC](../../glossary.md#arcc) tables |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/param/actorlight.ali` | 1,684 | `game_common/param` |
| `nativePC/rom/character_edit_select/param/actorlight.ali` | 1,684 | `character_edit_select/param` |
| `game_common.arc:param\actorlight` | 248 packed, 1,684 unpacked | rom root |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/param/actorlight.ali.json`](/client/02030004-v2/character_edit_select/param/actorlight.ali.json).
