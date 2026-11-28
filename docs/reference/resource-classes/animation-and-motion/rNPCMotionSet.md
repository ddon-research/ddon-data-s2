---
status: reconstructed
---

# rNPCMotionSet

The NPCs' motion sets in the world, in 8 groups: per set its talk motion, head control and turn type, and a list of motions with bank, number, waits, start frame, probability, next step and flags for showing an item, playing music and blocking cancel *([inferred](../../glossary.md#inferred) from the fields `mTalkMot`, `mHeadCtrl`, `mTurnType`, `mMotionNo`, `mDispItem`, `mPlayMusic`, `mDisableCancel` and the file `game_common/etc/npc/NPCMotSet.nms`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nms` |
| Version | `DATA_VERSION` 14 (`u32` at 0x4, after the magic `nms\0`) |
| [DTI](../../glossary.md#dti) id | `0x0e0b53b4` |
| Base chain | `rNPCMotionSet : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNPCMotionSet.h` |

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

A block layout like [rEmoteGroup](rEmoteGroup.md)'s, repeated for 8 types. `rNPCMotionSet::load` (0x6aed10, a harness-verified approximate body) reads `u32` magic 0x736d6e (`nms\0`) and `u32` version, then for each `type` from 0 to 7:

1. `u32` set count and `u32` block size; it allocates the block.
2. Per set: `mTransOff` and `mRandomOn` (`u8`, true when 1), `mTalkMot` and `mHeadCtrl` (`s16`), `mTurnType` (`u8`), a `u32` motion count.
3. Per motion: `mBankNo` (`u8`), `mMotionNo`, `mWait`, `mRandWait`, `mStartFrame` (`s16`), `mProbability` (`u8`), `mNext`, `mFrame` (`s8`), `mDispItem`, `mPlayMusic`, `mDisableCancel` (`u8`, true when not 0).
4. `mpArray[type]` and `mArrayNum[type]` take the block and the count.

`rNPCMotionSet::save` (0x6af2f0, a harness-verified approximate body) writes the same, with each type's block size computed from its records.

## Data model

<!-- data-model:generated begin -->
The classes `rNPCMotionSet` holds its data in, from the DWARF layout records: 5 types with 18 fields, 5 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rNPCMotionSet.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNPCMotionSet::InfoBinary` |  | `MtObject` | 7 |
| `rNPCMotionSet::InfoBinary::MotDataBinary` |  | `MtObject` | 11 |
| `rNPCMotionSet::InfoBinary::MotDataBinary::MyDTI` |  | `MtDTI` | 0 |
| `rNPCMotionSet::InfoBinary::MyDTI` |  | `MtDTI` | 0 |
| `rNPCMotionSet::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rNPCMotionSet`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rNPCMotionSet::InfoBinary* [8]` |  |  |
| 0xb0 | `mArrayNum` | `u32[8]` |  |  |

### Nested types

#### `rNPCMotionSet::InfoBinary`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpMotList` | `rNPCMotionSet::InfoBinary::MotDataBinary*` |  |  |
| 0x10 | `mMotListNum` | `u32` |  |  |
| 0x14 | `mTransOff` | `bool` |  |  |
| 0x15 | `mRandomOn` | `bool` |  |  |
| 0x16 | `mTalkMot` | `s16` |  |  |
| 0x18 | `mHeadCtrl` | `s16` |  |  |
| 0x1a | `mTurnType` | `u8` |  |  |

#### `rNPCMotionSet::InfoBinary::MotDataBinary`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMotionNo` | `s16` |  |  |
| 0xa | `mWait` | `s16` |  |  |
| 0xc | `mRandWait` | `s16` |  |  |
| 0xe | `mStartFrame` | `s16` |  |  |
| 0x10 | `mBankNo` | `u8` |  |  |
| 0x11 | `mProbability` | `u8` |  |  |
| 0x12 | `mNext` | `s8` |  |  |
| 0x13 | `mFrame` | `s8` |  |  |
| 0x14 | `mDispItem` | `bool` |  |  |
| 0x15 | `mPlayMusic` | `bool` |  |  |
| 0x16 | `mDisableCancel` | `bool` |  |  |

#### `rNPCMotionSet::InfoBinary::MotDataBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNPCMotionSet::InfoBinary::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rNPCMotionSet::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sNpcManager::getHeadCtrl` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::getMotionListNum` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::getTalkMot` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::getTurnType` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::isDisableCancel` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::isRandomOn` (`rLayout/sNpcManager.cpp`)
- `sNpcManager::isTransOff` (`rLayout/sNpcManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `game_common.arc` |

## Layout differences

Each declared block size counts in-memory records that hold pointers, so the PC file's sizes assume 4-byte pointers. The host's `pc32` translation rewrites them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/npc/NPCMotSet.nms` | 21,397 | `game_common/etc/npc` |
| `game_common.arc:etc\npc\NPCMotSet` | 4,032 packed, 21,397 unpacked | `nativePC/rom` |
