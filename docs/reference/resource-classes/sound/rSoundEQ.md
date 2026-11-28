---
status: reconstructed
---

# rSoundEQ

The game's list of sound equalizer settings: per entry an id, a category and an `sSound::EQParameter` block *(from the load; the use is inferred from the class name and the file `sound/set/eq/snd_int_eq_list.equr`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.equr` |
| Version | `NativeFileVersion = 1`: `HEADER::Version`, a `u8` at 0x4 after the magic `EQUR` (`NativeFileMagic`); `HEADER::ArrayNum` (`u16` at 0x6) follows, so the `u32` at 0x4 reads 0x90001 (version 1, 9 entries) in its one file |
| DTI id | `0x2b40ae8f` |
| Base chain | `rSoundEQ : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/XFramework/rSoundEQ.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
| Save | derived 1 of 1 (a written derived save) |
| Status | whole |

## Inner workings

`rSoundEQ::load` (0x13712a0, a harness-verified approximate body) reads the whole file into a temporary buffer from the shared allocator and checks the `HEADER`'s `Magic` and `Version`; a mismatch frees it and fails. It copies the header into `mHeader`, deletes the previous entries and, for each of `ArrayNum` entries, reads a `u32` id, a `u32` category and an `sSound::EQParameter`, and adds a `cEQData` that copies them under the name `NONE`. `createIdToIndexTbl` builds the id lookup. There is no own save; a written derived save makes the round trip.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/eq/snd_int_eq_list.equr` | 624 | `sound/sound_common/sound/set/eq` |
| `sound/sound_common.arc:sound\set\eq\snd_int_eq_list` | 120 packed, 624 unpacked | `nativePC/rom/sound` |
