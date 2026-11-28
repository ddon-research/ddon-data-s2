---
status: partial
---

# rEmoteGroup

The groups of emotes for the NPCs of the player's room: each group a list of emote numbers *(inferred from the members `mpMotList`, `mEmo` and the file's folder `MyRoom/etc/npc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.peg` |
| Version | `DATA_VERSION` 1 (`u32` at 0x4, after the magic `peg\0`) |
| DTI id | `0x447f4b2c` |
| Base chain | `rEmoteGroup : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmoteGroup.h` |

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

`rEmoteGroup::load` (0x668290, a recorded body) reads through an `MtDataReader`:

1. `u32` magic 0x676570 (`peg\0`) and `u32` version `DATA_VERSION`; either mismatch fails the load.
2. `u32` group count and `u32` size of the binary block, which it allocates in one piece.
3. The block holds the `InfoBinary` array first, then each group's `MotDataBinary` array, each aligned to 16 bytes. Per group: a `u32` count, then that many `mEmo` (`s16`); `mpMotList` and `mMotListNum` point at the group's array.
4. `mpArray` and `mArrayNum` take the block and the group count.

`rEmoteGroup::save` (0x6684c0, a recorded body) writes the magic and version, the group count, the block size computed the same way, and per group its count and its `mEmo` values.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `MyRoom.arc` |

## Layout differences

The binary block's size is computed from the in-memory records, which hold pointers: the PC file's size assumes 4-byte pointers. The host's `pc32` translation rewrites the declared size at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/EmoteGroup.peg` | 992 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\EmoteGroup` | 480 packed, 992 unpacked | `nativePC/rom` |
