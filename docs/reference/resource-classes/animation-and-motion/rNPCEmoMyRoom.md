---
status: partial
---

# rNPCEmoMyRoom

The emotes NPCs perform in the player's room: per entry an id and a list of motions, with male and female motion numbers, a finger pose and a loop flag *(inferred from the fields `mUID`, `mMotNoM`, `mMotNoW`, `mFinger`, `mLoop` and the file's folder `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.nem` |
| Version | `DATA_VERSION` 2 (`u32` at 0x4, after the magic `nem\0`) |
| DTI id | `0x68ba0040` |
| Base chain | `rNPCEmoMyRoom : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rNPCEmoMyRoom.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC file declares a 32-bit size. After the host's translation it loads and round-trips through its own save.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit declared sizes) |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 1 of 1 |
| Status | out of scope; would be whole |

## Inner workings

The same block layout as [rEmoteGroup](rEmoteGroup.md). `rNPCEmoMyRoom::load` (0x6aad80, a recorded body) reads `u32` magic 0x6d656e (`nem\0`) and `u32` version, then the entry count and the block size, and allocates the block. Per entry: `mTransOff` (a `u8`, true when 1), `mUID` (`u32`), a `u32` motion count, and per motion `mMotNoM`, `mMotNoW`, `mFinger` and `mLoop` (`s16` each), placed after the entry array at 16-byte alignment. `mpArray` and `mArrayNum` take the block and the count.

`rNPCEmoMyRoom::save` (0x6ab070, a recorded body) writes the same fields, with the block size computed from the records.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `MyRoom.arc` |

## Layout differences

The declared block size counts in-memory records that hold pointers, so the PC file's size assumes 4-byte pointers. The host's `pc32` translation rewrites it at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/NPCEmoMyRoom.nem` | 1,638 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\NPCEmoMyRoom` | 408 packed, 1,638 unpacked | `nativePC/rom` |
