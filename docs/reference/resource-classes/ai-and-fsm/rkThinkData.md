---
status: partial
---

# rkThinkData

An enemy's thinking tables: lists of think records, each a table type, flags, distance, angle and height windows, the action to take and the function to call; one file per enemy kind, plus one for NPCs *(inferred from the members and the file names `think…`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pen` |
| Version | 20 (`DATA_VERSION`): `u32` at 0x4 after the magic `pen\0` (0x6e6570); 20 in 64 of 64 sampled files |
| DTI id | `0x593653d3` |
| Base chain | `rkThinkData : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rkThinkData.h` |

## Status

!!! warning "Partial"
    Out of the census's scope: the PC files declare 32-bit record sizes. The host translates them at staging (`pc32`), and then every file loads and round-trips through the class's own save, so the class would be whole.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit declared sizes) |
| Files | 381 loose; 381 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 381 of 381 |
| Save | own 381 of 381 |
| Status | out of scope (differs: 32-bit declared sizes); would be whole |

## Inner workings

`rkThinkData::load` (0x6919e0) reads the magic and the version (either wrong returns false), then `mArrayListNum` lists. For each list it reads the record count and the list's byte size; when the size is not zero it allocates that many bytes (16-byte aligned), constructs a `kTHINKDATA` in place for each record and calls its `load`, and stores the block in `mpArray[type]` and the count in `mArrayNum[type]`. A `kTHINKDATA` holds `tbltype` (0x8), `flg` and `userflg` (`u64`), `lengA`/`lengB`, `angleA`/`angleB`, `heightA`/`heightB` (`f32`), `actionNo`, `thintblListIdx`, `functype`, `funcno`, `value` and more.

`rkThinkData::save` (0x691ba0) writes the magic, the version and the list count, then per list the count, the byte size rounded up to 16 (`(n × sizeof(kTHINKDATA) + 15) & ~15`) and each record by `kTHINKDATA::save`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 381 loaded by the harness |
| loaded or held by | `rArchiveListArray` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 37 in 12 of 24 sampled `.ala` |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 29 in `lng_jpn.lrc` |

## Layout differences

The byte size before each list is the size of the PC's 32-bit records; the PS4 build's `kTHINKDATA` differs in size *(inferred from the census's verdict)*. The host rewrites the sizes and records to the PS4 layout at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011016/obj/em/emParams/thinkhm_warrior.pen` | 40,328 | `EM/EM011016/obj/em/emParams` |
| `nativePC/rom/EM/EM015721/obj/em/emParams/thinkVer2_015720.pen` | 64,760 | `EM/EM015721/obj/em/emParams` |
| `pawn.arc:obj\npc\npcthink` | 216 packed, 4,048 unpacked | `.` |
