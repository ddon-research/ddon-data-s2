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
| Base chain | `rNPCMotMyRoom : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNPCMotMyRoom.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The same block layout as [rEmoteGroup](rEmoteGroup.md). `rNPCMotMyRoom::load` (0x6b0160, a [recorded body](../../glossary.md#body)) reads `u32` magic 0x6d6d6e (`nmm\0`) and `u32` version, the entry count and the block size, and allocates the block. Per entry: `mTransOff` (`u8`, true when 1) and a `u32` motion count; per motion, in order, `mBankNo` (`u8`), `mMotNoM`, `mMotNoW`, `mWait`, `mRandWait` (`s16`), `mProbability` (`u8`), `mNext`, `mCancel`, `mFrame` (`s8`), `mHaveItem` (`u16`), `mItemMotNo` and `mMessage` (`s16`).

`rNPCMotMyRoom::save` (0x6b0600, a recorded body) writes the same fields, with the block size computed from the records.

## Data model

<!-- data-model:generated begin -->
The classes `rNPCMotMyRoom` holds its data in, from the DWARF layout records: 5 types with 15 fields, 5 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rNPCMotMyRoom.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNPCMotMyRoom::InfoBinary` |  | `MtObject` | 3 |
| `rNPCMotMyRoom::InfoBinary::MotDataBinary` |  | `MtObject` | 12 |
| `rNPCMotMyRoom::InfoBinary::MotDataBinary::MyDTI` |  | `MtDTI` | 0 |
| `rNPCMotMyRoom::InfoBinary::MyDTI` |  | `MtDTI` | 0 |
| `rNPCMotMyRoom::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rNPCMotMyRoom`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rNPCMotMyRoom::InfoBinary*` |  |  |
| 0x78 | `mArrayNum` | `u32` |  |  |

### Nested types

#### `rNPCMotMyRoom::InfoBinary`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpMotList` | `rNPCMotMyRoom::InfoBinary::MotDataBinary*` |  |  |
| 0x10 | `mMotListNum` | `u32` |  |  |
| 0x14 | `mTransOff` | `bool` |  |  |

#### `rNPCMotMyRoom::InfoBinary::MotDataBinary`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMotNoM` | `s16` |  |  |
| 0xa | `mMotNoW` | `s16` |  |  |
| 0xc | `mWait` | `s16` |  |  |
| 0xe | `mRandWait` | `s16` |  |  |
| 0x10 | `mBankNo` | `u8` |  |  |
| 0x11 | `mProbability` | `u8` |  |  |
| 0x12 | `mNext` | `s8` |  |  |
| 0x13 | `mCancel` | `s8` |  |  |
| 0x14 | `mFrame` | `s8` |  |  |
| 0x16 | `mHaveItem` | `u16` |  |  |
| 0x18 | `mItemMotNo` | `s16` |  |  |
| 0x1a | `mMessage` | `s16` |  |  |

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

- `sNpcManager::isMotionCancelMyRoom` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::isMotionFinishMyRoom` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::isTransOffMyRoom` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::setNPCMotMyRoomRes` (`rLayout/sNpcManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `MyRoom.arc` |

## Layout differences

The declared block size counts in-memory records that hold pointers, so the PC file's size assumes 4-byte pointers. The host's `pc32` translation rewrites it at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/NPCMotMyRoom.nmm` | 2,819 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\NPCMotMyRoom` | 632 packed, 2,819 unpacked | `nativePC/rom` |
