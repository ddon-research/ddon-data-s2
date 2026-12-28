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
| [Base chain](../../glossary.md#base-chain) | `rNPCMotionSet : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rNPCMotionSet.h`](/recompilation/src/DD_ONLINE/prog/rNPCMotionSet.h) |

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

A block layout like [rEmoteGroup](rEmoteGroup.md)'s, repeated for 8 types. `rNPCMotionSet::load` (0x6aed10, a [harness-verified](../../glossary.md#harness-verified) [approximate body](../../glossary.md#approximate-body)) reads `u32` magic 0x736d6e (`nms\0`) and `u32` version, then for each `type` from 0 to 7:

1. `u32` set count and `u32` block size; it allocates the block.
2. Per set: `mTransOff` and `mRandomOn` (`u8`, true when 1), `mTalkMot` and `mHeadCtrl` (`s16`), `mTurnType` (`u8`), a `u32` motion count.
3. Per motion: `mBankNo` (`u8`), `mMotionNo`, `mWait`, `mRandWait`, `mStartFrame` (`s16`), `mProbability` (`u8`), `mNext`, `mFrame` (`s8`), `mDispItem`, `mPlayMusic`, `mDisableCancel` (`u8`, true when not 0).
4. `mpArray[type]` and `mArrayNum[type]` take the block and the count.

`rNPCMotionSet::save` (0x6af2f0, a [proven body](../../glossary.md#body)) writes the same, with each type's block size computed from its records.

## Data model

The motion sets of the NPCs in the world, in 8 kinds: each set has the motion played when the player talks to the NPC, a head control setting and a turn kind, and a list of steps, each a motion with its waits, start frame, chance, next step and flags for showing an item, playing music and blocking a cancel. Each kind is one block of sets followed by their steps.

<!-- data-model:generated begin -->
The classes `rNPCMotionSet` holds its data in: 5 types with 18 fields; of the types, its own code names 5 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rNPCMotionSet.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rNPCMotionSet::InfoBinary` | One motion set of an NPC: its talk motion, head control, turn kind and its steps. | `MtObject` | 7 |
| `rNPCMotionSet::InfoBinary::MotDataBinary` | One step of a set: the motion, the waits, the start frame, the chance, the next step and three flags. | `MtObject` | 11 |
| `rNPCMotionSet::InfoBinary::MotDataBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rNPCMotionSet::InfoBinary::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rNPCMotionSet::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rNPCMotionSet`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArray` | `rNPCMotionSet::InfoBinary* [8]` |  | The sets of each of the 8 kinds, one block per kind. |
| 0xb0 | `mArrayNum` | `u32[8]` |  | The number of sets of each kind. |

### Nested types

#### `rNPCMotionSet::InfoBinary`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpMotList` | `rNPCMotionSet::InfoBinary::MotDataBinary*` |  | The set's steps, in the same block after the entries. |
| 0x10 | `mMotListNum` | `u32` |  | The number of steps. |
| 0x14 | `mTransOff` | `bool` |  | Whether the motions' movement is ignored; true when the byte is 1. *(inferred: the name)* |
| 0x15 | `mRandomOn` | `bool` |  | Whether the steps are picked at random. *(inferred: the name)* |
| 0x16 | `mTalkMot` | `s16` |  | The motion played when the player talks to the NPC. *(inferred: the name)* |
| 0x18 | `mHeadCtrl` | `s16` |  | The head control setting of the set, as [rHeadCtrl](rHeadCtrl.md) gives it. *(inferred: the name)* |
| 0x1a | `mTurnType` | `u8` |  | How the NPC turns to the player. *(inferred: the name)* |

#### `rNPCMotionSet::InfoBinary::MotDataBinary`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMotionNo` | `s16` |  | The motion number. *(inferred: the name)* |
| 0xa | `mWait` | `s16` |  | The wait after the motion, in frames. *(inferred: the name)* |
| 0xc | `mRandWait` | `s16` |  | A random part added to the wait. *(inferred: the name)* |
| 0xe | `mStartFrame` | `s16` |  | The frame the motion starts at. *(inferred: the name)* |
| 0x10 | `mBankNo` | `u8` |  | The motion bank. *(inferred: the name)* |
| 0x11 | `mProbability` | `u8` |  | The chance the step plays. *(inferred: the name)* |
| 0x12 | `mNext` | `s8` |  | The step that follows, or -1. *(inferred: the name)* |
| 0x13 | `mFrame` | `s8` |  | The blend frame. *(inferred: the name)* |
| 0x14 | `mDispItem` | `bool` |  | Whether the NPC's item is shown; true when the byte is not 0. *(inferred: the name)* |
| 0x15 | `mPlayMusic` | `bool` |  | Whether the step plays music, as an NPC with an instrument does. *(inferred: the name)* |
| 0x16 | `mDisableCancel` | `bool` |  | Whether the motion may not be cut short. *(inferred: the name)* |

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

- `sNpcManager::createResource` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getHeadCtrl` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getMotionListNum` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getNPCMotion` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getTalkMot` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::getTurnType` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isDisableCancel` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isRandomOn` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sNpcManager::isTransOff` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `game_common.arc` |

## Layout differences

Each declared block size counts in-memory records that hold pointers, so the PC file's sizes assume 4-byte pointers. The host's `pc32` translation rewrites them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/npc/NPCMotSet.nms` | 21,397 | `game_common/etc/npc` |
| `game_common.arc:etc\npc\NPCMotSet` | 4,032 packed, 21,397 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/npc/NPCMotSet.nms.json`](/client/02030004-v2/game_common/etc/npc/NPCMotSet.nms.json).
