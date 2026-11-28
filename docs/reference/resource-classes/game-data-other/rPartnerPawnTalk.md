---
status: reconstructed
---

# rPartnerPawnTalk

What a partner pawn says in the player's room: lists of talks, each entry a talk number and a type *(inferred from the members and the file `MyRoom/etc/npc/PartnerPawnTalk.ppt`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ppt` |
| Version | 1 (`DATA_VERSION`): `u32` at 0x4 after the magic `ppt\0` (0x747070); 1 in the one file |
| DTI id | `0x1484a7fb` |
| Base chain | `rPartnerPawnTalk : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPartnerPawnTalk.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rPartnerPawnTalk::load` (0x6b41c0, a recorded body) reads the magic and the version (either wrong returns false), then the list count and the block size. It allocates the block (16-byte aligned), places the `InfoBinary` headers at its start and, for each list, reads its talk count and that many `TalkDataBinary` (`mTalk`, `mType`, `u16` each) into the block after them, each group aligned to 16 bytes, and sets the list's `mpTalkList` and `mTalkListNum`. It keeps the block as `mpArray` with `mArrayNum`.

`rPartnerPawnTalk::save` (0x6b4400) writes the magic, the version, the count, the block size it computes the same way (header size and each list, each rounded up to 16), then each list's count and entries.

## Sample values

`nativePC/rom/MyRoom/etc/npc/PartnerPawnTalk.ppt` (676 bytes): 6 records in the extractor's `PartnerPawnTalk` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `TalkList` |
| --- |
| [12 entries] |
| [18 entries] |
| [24 entries] |
| [30 entries] |
| [35 entries] |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Layout differences

The declared block size counts the PC's `InfoBinary`, which holds a 32-bit pointer; the PS4's is wider. The host rewrites the size at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the census's verdict, 32-bit declared sizes)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/MyRoom/etc/npc/PartnerPawnTalk.ppt` | 676 | `MyRoom/etc/npc` |
| `MyRoom.arc:etc\npc\PartnerPawnTalk` | 128 packed, 676 unpacked | `.` |
