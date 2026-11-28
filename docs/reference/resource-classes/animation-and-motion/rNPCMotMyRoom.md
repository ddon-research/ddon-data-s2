---
status: reconstructed
---

# rNPCMotMyRoom

The idle motion routines of NPCs in the player's room: per entry a list of motions with their bank, male and female motion numbers, waits, probability, next step, held item and message *(inferred from the fields `mBankNo`, `mMotNoM`, `mMotNoW`, `mWait`, `mRandWait`, `mProbability`, `mNext`, `mHaveItem`, `mMessage` and the file's folder `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nmm` |
| Version | `DATA_VERSION` 4 (`u32` at 0x4, after the magic `nmm\0`) |
| DTI id | `0x749e6d11` |
| Base chain | `rNPCMotMyRoom : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNPCMotMyRoom.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

The same block layout as [rEmoteGroup](rEmoteGroup.md). `rNPCMotMyRoom::load` (0x6b0160, a recorded body) reads `u32` magic 0x6d6d6e (`nmm\0`) and `u32` version, the entry count and the block size, and allocates the block. Per entry: `mTransOff` (`u8`, true when 1) and a `u32` motion count; per motion, in order, `mBankNo` (`u8`), `mMotNoM`, `mMotNoW`, `mWait`, `mRandWait` (`s16`), `mProbability` (`u8`), `mNext`, `mCancel`, `mFrame` (`s8`), `mHaveItem` (`u16`), `mItemMotNo` and `mMessage` (`s16`).

`rNPCMotMyRoom::save` (0x6b0600, a recorded body) writes the same fields, with the block size computed from the records.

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
