---
status: partial
---

# rNPCMotionSet

The NPCs' motion sets in the world, in 8 groups: per set its talk motion, head control and turn type, and a list of motions with bank, number, waits, start frame, probability, next step and flags for showing an item, playing music and blocking cancel *(inferred from the fields `mTalkMot`, `mHeadCtrl`, `mTurnType`, `mMotionNo`, `mDispItem`, `mPlayMusic`, `mDisableCancel` and the file `game_common/etc/npc/NPCMotSet.nms`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nms` |
| Version | `DATA_VERSION` 14 (`u32` at 0x4, after the magic `nms\0`) |
| DTI id | `0x0e0b53b4` |
| Base chain | `rNPCMotionSet : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNPCMotionSet.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC file declares 32-bit sizes. After the host's translation it loads and round-trips through its own save.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit declared sizes) |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 1 of 1 |
| Status | out of scope; would be whole |

## Inner workings

A block layout like [rEmoteGroup](rEmoteGroup.md)'s, repeated for 8 types. `rNPCMotionSet::load` (0x6aed10, a harness-verified approximate body) reads `u32` magic 0x736d6e (`nms\0`) and `u32` version, then for each `type` from 0 to 7:

1. `u32` set count and `u32` block size; it allocates the block.
2. Per set: `mTransOff` and `mRandomOn` (`u8`, true when 1), `mTalkMot` and `mHeadCtrl` (`s16`), `mTurnType` (`u8`), a `u32` motion count.
3. Per motion: `mBankNo` (`u8`), `mMotionNo`, `mWait`, `mRandWait`, `mStartFrame` (`s16`), `mProbability` (`u8`), `mNext`, `mFrame` (`s8`), `mDispItem`, `mPlayMusic`, `mDisableCancel` (`u8`, true when not 0).
4. `mpArray[type]` and `mArrayNum[type]` take the block and the count.

`rNPCMotionSet::save` (0x6af2f0, a harness-verified approximate body) writes the same, with each type's block size computed from its records.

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
