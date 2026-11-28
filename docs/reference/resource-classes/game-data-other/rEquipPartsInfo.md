---
status: partial
---

# rEquipPartsInfo

A list of equipment part numbers for the character editor, kept as one block *(inferred from the layout and the file name `equip_parts`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.epi` |
| Version | 1 (`DATA_VERSION`): `HEADER::version`, `u32` at 0x4 after the magic `EPI\0` (0x495045); 1 in the one file |
| DTI id | `0x346dc495` |
| Base chain | `rEquipPartsInfo : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEquipPartsInfo.h` |

## Status

!!! warning "Partial"
    Out of the census's scope: the PC file's record table is 32-bit. The host translates it at staging (`pc32`), and then it loads and round-trips through the derived save, so the class would be whole.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit record tables) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| Status | out of scope (differs: 32-bit record tables); would be whole |

## Inner workings

`rEquipPartsInfo::load` (0x670cd0) allocates one block of the stream's length (16-byte aligned) as `mpHeader` (0x70) and reads the whole file into it. The block starts with a `HEADER`: `magic` (0x0), `version` (0x4), `parts_num` (0x8) and `parts` (0x10), an offset in the file that the load turns into an `s16*` by adding the block's address. Anything but the right magic and version 1 returns false. The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

## Layout differences

On the PS4 `parts` is an 8-byte field at 0x10; the PC file stores it as a 32-bit offset. The host rewrites the header at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the census's verdict, 32-bit record tables)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi` | 204 | `character_edit_common/obj/pl/pl000000/param/etc` |
| `character_edit_common.arc:obj\pl\pl000000\param\etc\equip_parts` | 168 packed, 204 unpacked | `.` |
