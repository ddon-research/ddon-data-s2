---
status: reconstructed
---

# rNPCMotMyRoom

The idle motion routines of NPCs in the player's room: per entry a list of motions with their bank, male and female motion numbers, waits, probability, next step, held item and message *([inferred](../../glossary.md#inferred) from the fields `mBankNo`, `mMotNoM`, `mMotNoW`, `mWait`, `mRandWait`, `mProbability`, `mNext`, `mHaveItem`, `mMessage` and the file's folder `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nmm` |
| Version | `DATA_VERSION` 4 (`u32` at 0x4, after the magic `nmm\0`) |
| [DTI](../../glossary.md#dti) id | `0x749e6d11` |
| [Base chain](../../glossary.md#base-chain) | `rNPCMotMyRoom : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNPCMotMyRoom.h`](/recompilation/src/DD_ONLINE/prog/rNPCMotMyRoom.h) |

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

The same block layout as [rEmoteGroup](rEmoteGroup.md). `rNPCMotMyRoom::load` (0x6b0160, a [recorded body](../../glossary.md#recorded-body)) reads `u32` magic 0x6d6d6e (`nmm\0`) and `u32` version, the entry count and the block size, and allocates the block. Per entry: `mTransOff` (`u8`, true when 1) and a `u32` motion count; per motion, in order, `mBankNo` (`u8`), `mMotNoM`, `mMotNoW`, `mWait`, `mRandWait` (`s16`), `mProbability` (`u8`), `mNext`, `mCancel`, `mFrame` (`s8`), `mHaveItem` (`u16`), `mItemMotNo` and `mMessage` (`s16`).

`rNPCMotMyRoom::save` (0x6b0600, a recorded body) writes the same fields, with the block size computed from the records.

## Data model

The idle routines of NPCs in the player's room: each entry a list of steps, each step a motion (by bank and by male and female number) with its wait and random wait, its chance of playing, the step that follows, a held item and a message. The one file's data is one block of entries followed by their steps. [My room data](../../../explanation/resources/my-room-data.md) covers the room's other files.

<!-- data-model:generated begin -->
The classes `rNPCMotMyRoom` holds its data in: 5 types with 15 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNPCMotMyRoom.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNPCMotMyRoom::InfoBinary` | One routine: a list of motions an NPC plays in turn. | `MtObject` | 3 |
| `rNPCMotMyRoom::InfoBinary::MotDataBinary` | One step of a routine: the motion, the wait, the chance of playing, the next step, a held item and a message. | `MtObject` | 12 |
| `rNPCMotMyRoom::InfoBinary::MotDataBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rNPCMotMyRoom::InfoBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rNPCMotMyRoom::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rNPCMotMyRoom`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rNPCMotMyRoom::InfoBinary*` |  | The routines, the start of the one block the load allocates. |
| 0x78 | `mArrayNum` | `u32` |  | The number of routines. |

### Nested types

#### `rNPCMotMyRoom::InfoBinary`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpMotList` | `rNPCMotMyRoom::InfoBinary::MotDataBinary*` |  | The routine's steps, in the same block after the entries. |
| 0x10 | `mMotListNum` | `u32` |  | The number of steps. |
| 0x14 | `mTransOff` | `bool` |  | Whether the motions' movement is ignored; true when the byte is 1. *(inferred: the name)* |

#### `rNPCMotMyRoom::InfoBinary::MotDataBinary`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMotNoM` | `s16` |  | The motion number for a male NPC. *(inferred: the name)* |
| 0xa | `mMotNoW` | `s16` |  | The motion number for a female NPC. *(inferred: the name)* |
| 0xc | `mWait` | `s16` |  | The wait after the motion, in frames. *(inferred: the name)* |
| 0xe | `mRandWait` | `s16` |  | A random part added to the wait. *(inferred: the name)* |
| 0x10 | `mBankNo` | `u8` |  | The motion bank the motion comes from. *(inferred: the name)* |
| 0x11 | `mProbability` | `u8` |  | The chance the step plays. *(inferred: the name)* |
| 0x12 | `mNext` | `s8` |  | The step that follows, or -1. *(inferred: the name)* |
| 0x13 | `mCancel` | `s8` |  | The step taken when the motion is cut short. *(inferred: the name)* |
| 0x14 | `mFrame` | `s8` |  | The frame the motion starts or blends at. *(inferred: the name)* |
| 0x16 | `mHaveItem` | `u16` |  | The item the NPC holds during the step. *(inferred: the name)* |
| 0x18 | `mItemMotNo` | `s16` |  | The item's own motion. *(inferred: the name)* |
| 0x1a | `mMessage` | `s16` |  | A message the NPC says. *(inferred: the name)* |

#### `rNPCMotMyRoom::InfoBinary::MotDataBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNPCMotMyRoom::InfoBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNPCMotMyRoom::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sNpcManager::getNPCMotMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isMotionCancelMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isMotionFinishMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isTransOffMyRoom` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::setNPCMotMyRoomRes` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)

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
| `nativePC/rom/MyRoom/etc/npc/NPCMotMyRoom.nmm` | 2,819 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\NPCMotMyRoom` | 632 packed, 2,819 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/NPCMotMyRoom.nmm.json`](/client/02030004-v2/MyRoom/etc/npc/NPCMotMyRoom.nmm.json).
