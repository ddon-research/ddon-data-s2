---
status: reconstructed
---

# rNPCEmoMyRoom

The emotes NPCs perform in the player's room: per entry an id and a list of motions, with male and female motion numbers, a finger pose and a loop flag *([inferred](../../glossary.md#inferred) from the fields `mUID`, `mMotNoM`, `mMotNoW`, `mFinger`, `mLoop` and the file's folder `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nem` |
| Version | `DATA_VERSION` 2 (`u32` at 0x4, after the magic `nem\0`) |
| [DTI](../../glossary.md#dti) id | `0x68ba0040` |
| [Base chain](../../glossary.md#base-chain) | `rNPCEmoMyRoom : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNPCEmoMyRoom.h`](/recompilation/src/DD_ONLINE/prog/rNPCEmoMyRoom.h) |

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

The same block layout as [rEmoteGroup](rEmoteGroup.md). `rNPCEmoMyRoom::load` (0x6aad80, a [recorded body](../../glossary.md#recorded-body)) reads `u32` magic 0x6d656e (`nem\0`) and `u32` version, then the entry count and the block size, and allocates the block. Per entry: `mTransOff` (a `u8`, true when 1), `mUID` (`u32`), a `u32` motion count, and per motion `mMotNoM`, `mMotNoW`, `mFinger` and `mLoop` (`s16` each), placed after the entry array at 16-byte alignment. `mpArray` and `mArrayNum` take the block and the count.

`rNPCEmoMyRoom::save` (0x6ab070, a recorded body) writes the same fields, with the block size computed from the records.

## Data model

The emotes NPCs perform in the player's room: each entry an id and a list of motions, each motion with its number for male and for female NPCs, a finger pose and a loop setting. The one file's data is one block of entries followed by their motion lists. [My room data](../../../explanation/resources/my-room-data.md) covers the room's other files.

<!-- data-model:generated begin -->
The classes `rNPCEmoMyRoom` holds its data in: 5 types with 8 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNPCEmoMyRoom.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNPCEmoMyRoom::InfoBinary` | One emote: its id and the motions it plays. | `MtObject` | 4 |
| `rNPCEmoMyRoom::InfoBinary::MotDataBinary` | One motion of an emote, for male and female NPCs, with its finger pose and loop. | `MtObject` | 4 |
| `rNPCEmoMyRoom::InfoBinary::MotDataBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rNPCEmoMyRoom::InfoBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rNPCEmoMyRoom::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rNPCEmoMyRoom`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rNPCEmoMyRoom::InfoBinary*` |  | The emotes, the start of the one block the load allocates. |
| 0x78 | `mArrayNum` | `u32` |  | The number of emotes. |

### Nested types

#### `rNPCEmoMyRoom::InfoBinary`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpMotList` | `rNPCEmoMyRoom::InfoBinary::MotDataBinary*` |  | The emote's motions, in the same block after the entries. |
| 0x10 | `mMotListNum` | `u32` |  | The number of motions. |
| 0x14 | `mTransOff` | `bool` |  | Whether the motion's movement (its translation) is ignored, so the NPC stays in place; read as true when the byte is 1. *(inferred: the name)* |
| 0x18 | `mUID` | `u32` |  | The emote's id. *(inferred: the name)* |

#### `rNPCEmoMyRoom::InfoBinary::MotDataBinary`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMotNoM` | `s16` |  | The motion number for a male NPC. *(inferred: the name)* |
| 0xa | `mMotNoW` | `s16` |  | The motion number for a female NPC. *(inferred: the name)* |
| 0xc | `mFinger` | `s16` |  | The hands' finger pose. *(inferred: the name)* |
| 0xe | `mLoop` | `s16` |  | Whether, or how often, the motion loops. *(inferred: the name)* |

#### `rNPCEmoMyRoom::InfoBinary::MotDataBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNPCEmoMyRoom::InfoBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNPCEmoMyRoom::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sNpcManager::getIndexFromUIDEmoMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getNPCEmoMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isMotionCancelEmoMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isMotionFinishEmoMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isTransOffEmoMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::setNPCEmoMyRoomRes` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)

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

The declared block size counts in-memory records that hold pointers, so the PC file's size assumes 4-byte pointers. The host's `pc32` translation rewrites it at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/NPCEmoMyRoom.nem` | 1,638 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\NPCEmoMyRoom` | 408 packed, 1,638 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/NPCEmoMyRoom.nem.json`](/client/02030004-v2/MyRoom/etc/npc/NPCEmoMyRoom.nem.json).
