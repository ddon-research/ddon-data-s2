---
status: reconstructed
---

# rPartnerReactParam

How a partner reacts in the player's room: each record gives whether an action is a normal one, the action number and up to four NPC motion numbers to play *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the file's place, `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ppr` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`, `cPartnerReactParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x0875d1c5` |
| [Base chain](../../glossary.md#base-chain) | `rPartnerReactParam : rTbl2<cPartnerReactParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rPartnerReactParam.h`](/recompilation/src/DD_ONLINE/prog/rPartnerReactParam.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cPartnerReactParam>::load` (0x1aa1e50), the default `loadCore` (0x1aa1f60), then `rPartnerReactParam::loadData` (0x6b4dc0) per record, which reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width in member order, 13 bytes on disk with no padding (`partnerReact.ppr`: 70 records, 918 bytes):

| Field | Type | Offset in `cPartnerReactParam` |
| --- | --- | --- |
| `mIsNmlAct` | `bool` | 0x8 |
| `mActNo` | `u32` | 0xc |
| `mNpcMotNo`, `mNpcMotNo2`, `mNpcMotNo3`, `mNpcMotNo4` | `s16` | 0x10 to 0x16 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/MyRoom/etc/npc/partnerReact.ppr` (918 bytes): 70 records of `cPartnerReactParam` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mIsNmlAct` | `mActNo` | `mNpcMotNo` | `mNpcMotNo2` | `mNpcMotNo3` | `mNpcMotNo4` |
| --- | --- | --- | --- | --- | --- |
| true | 222 | 2 | 1 | 5 | 5 |
| false | 0 | 2 | 1 | 5 | 5 |
| false | 1 | 2 | 1 | 5 | 5 |
| false | 2 | 2 | 1 | 5 | 5 |
| false | 3 | 2 | 1 | 8 | 8 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 420 values compared.

## Data model

How the partner [pawn](../../glossary.md#pawn) reacts in the player's room: 70 [`cPartnerReactParam`](../../data-classes/game-data-tables/cPartnerReactParam.md) actions, each with up to four NPC motions. See [My room data](../../../explanation/resources/my-room-data.md).

<!-- data-model:generated begin -->
The classes `rPartnerReactParam` holds its data in: 2 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rPartnerReactParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cPartnerReactParam`](../../data-classes/game-data-tables/cPartnerReactParam.md) | 70 partner actions of the room. | `MtObject` | 6 |
| `rPartnerReactParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rPartnerReactParam`

No data members.

### Nested types

#### `rPartnerReactParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cPartnerReactParam` | 6 | 24 | [`cPartnerReactParam`](../../data-classes/game-data-tables/cPartnerReactParam.md) |

### Readers

- `cpPartnerPawn::checkReactionPl` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::moveInit` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPartnerReactParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 70 records of `cPartnerReactParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 420 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 70 | 70 | 70 | 70 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/*.ppr` | 1 | 70 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIsNmlAct` | 0x8 | 70 | 2 |  |  | `false` (69), `true` (1) |
| `mActNo` | 0xc | 70 | 70 | `0` | `222` | `0` (1), `1` (1), `10` (1) |
| `mNpcMotNo` | 0x10 | 70 | 5 | `0` | `60` | `15` (26), `59` (23), `60` (10) |
| `mNpcMotNo2` | 0x12 | 70 | 8 | `0` | `21` | `20` (19), `14` (13), `6` (12) |
| `mNpcMotNo3` | 0x14 | 70 | 10 | `0` | `18` | `18` (16), `10` (12), `7` (9) |
| `mNpcMotNo4` | 0x16 | 70 | 41 | `0` | `58` | `5` (6), `0` (4), `22` (4) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/MyRoom/etc/npc/partnerReact.ppr`.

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
| `nativePC/rom/MyRoom/etc/npc/partnerReact.ppr` | 918 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\partnerReact` | 360 packed, 918 unpacked | rom root |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/partnerReact.ppr.json`](/client/02030004-v2/MyRoom/etc/npc/partnerReact.ppr.json).
