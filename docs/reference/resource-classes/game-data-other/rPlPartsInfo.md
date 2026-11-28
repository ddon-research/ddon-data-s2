---
status: partial
---

# rPlPartsInfo

A list of the player model's part numbers, kept as one block; the same 242-byte file sits in the character editor's and the game's common folders *(inferred from the layout and the file name `pl_parts`)*. Its layout matches [rEquipPartsInfo](rEquipPartsInfo.md).

## At a glance

| | |
| --- | --- |
| Extension | `.psi` |
| Version | 1 (`DATA_VERSION`): `HEADER::version`, `u32` at 0x4 after the magic `PSI\0` (0x495350); 1 in 2 of 2 files |
| DTI id | `0x0ee4abcd` |
| Base chain | `rPlPartsInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPlPartsInfo.h` |

## Status

!!! warning "Partial"
    Out of the census's scope: the PC files' record table is 32-bit. The host translates them at staging (`pc32`), and then every file loads and round-trips through the derived save, so the class would be whole.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit record tables) |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 2 of 2 |
| Save | own 0; derived 2 of 2 |
| Status | out of scope (differs: 32-bit record tables); would be whole |

## Inner workings

`rPlPartsInfo::load` (0x6cc280) allocates one block of the stream's length (16-byte aligned) as `mpHeader` (0x70) and reads the whole file into it. The block starts with a `HEADER`: `magic` (0x0), `version` (0x4), `parts_num` (0x8) and `parts` (0x10), an offset in the file that the load turns into an `s16*` by adding the block's address. Anything but the right magic and version 1 returns false. The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 2 loaded by the harness |

## Layout differences

On the PS4 `parts` is an 8-byte field at 0x10; the PC file stores it as a 32-bit offset. The host rewrites the header at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the census's verdict, 32-bit record tables)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/param/etc/pl_parts.psi` | 242 | `character_edit_common/obj/pl/pl000000/param/etc` |
| `nativePC/rom/game_common/obj/pl/pl000000/param/etc/pl_parts.psi` | 242 | `game_common/obj/pl/pl000000/param/etc` |
| `game_common.arc:obj\pl\pl000000\param\etc\pl_parts` | 184 packed, 242 unpacked | `.` |
