---
status: reconstructed
---

# rEmoteGroup

The groups of emotes for the NPCs of the player's room: each group a list of emote numbers *([inferred](../../glossary.md#inferred) from the members `mpMotList`, `mEmo` and the file's folder `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.peg` |
| Version | `DATA_VERSION` 1 (`u32` at 0x4, after the magic `peg\0`) |
| [DTI](../../glossary.md#dti) id | `0x447f4b2c` |
| [Base chain](../../glossary.md#base-chain) | `rEmoteGroup : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEmoteGroup.h`](/recompilation/src/DD_ONLINE/prog/rEmoteGroup.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEmoteGroup::load` (0x668290, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. `u32` magic 0x676570 (`peg\0`) and `u32` version `DATA_VERSION`; either mismatch fails the load.
2. `u32` group count and `u32` size of the binary block, which it allocates in one piece.
3. The block holds the `InfoBinary` array first, then each group's `MotDataBinary` array, each aligned to 16 bytes. Per group: a `u32` count, then that many `mEmo` (`s16`); `mpMotList` and `mMotListNum` point at the group's array.
4. `mpArray` and `mArrayNum` take the block and the group count.

`rEmoteGroup::save` (0x6684c0, a recorded body) writes the magic and version, the group count, the block size computed the same way, and per group its count and its `mEmo` values.

## Data model

The player's room keeps its NPCs' emotes in groups: each `InfoBinary` is a group and its `MotDataBinary` entries are the emote numbers in it. The one file's data is one block of the groups followed by their lists; what picks a group is not in the evidence.

<!-- data-model:generated begin -->
The classes `rEmoteGroup` holds its data in: 5 types with 3 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEmoteGroup.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEmoteGroup::InfoBinary` | One group of emotes: the list of emote numbers in it. | `MtObject` | 2 |
| `rEmoteGroup::InfoBinary::MotDataBinary` | One emote of a group, by its number. | `MtObject` | 1 |
| `rEmoteGroup::InfoBinary::MotDataBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEmoteGroup::InfoBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rEmoteGroup::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEmoteGroup`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rEmoteGroup::InfoBinary*` |  | The groups, the start of the one block the load allocates. |
| 0x78 | `mArrayNum` | `u32` |  | The number of groups. |

### Nested types

#### `rEmoteGroup::InfoBinary`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpMotList` | `rEmoteGroup::InfoBinary::MotDataBinary*` |  | The group's emotes, in the same block after the group array. |
| 0x10 | `mMotListNum` | `u32` |  | The number of emotes in the group. |

#### `rEmoteGroup::InfoBinary::MotDataBinary`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmo` | `s16` |  | The emote's number. *(inferred: the name)* |

#### `rEmoteGroup::InfoBinary::MotDataBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEmoteGroup::InfoBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEmoteGroup::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpPartnerPawn::checkReactionPl` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `cpPartnerPawn::moveInit` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `MyRoom.arc` |

## Layout differences

The binary block's size is computed from the in-memory records, which hold pointers: the PC file's size assumes 4-byte pointers. The host's `pc32` translation rewrites the declared size at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/EmoteGroup.peg` | 992 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\EmoteGroup` | 480 packed, 992 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Friends, mail, chat and the Caplink](../../../explanation/features/social.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/EmoteGroup.peg.json`](/client/02030004-v2/MyRoom/etc/npc/EmoteGroup.peg.json).
