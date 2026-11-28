---
status: partial
---

# rSoundAttributeSe

The base table of ground-material sound effects, as an XFS object database *(inferred from the class name, the file name `mt_atribase.aser` and its folder `sound/se/mt`; the objects' contents are in the XFS data, not traced here)*.

## At a glance

| | |
| --- | --- |
| Extension | `.aser` |
| Version | 3, the XFS minor version (`u16` at 0x6); the load passes 3 as a literal |
| DTI id | `0x07437cce` |
| Base chain | `rSoundAttributeSe : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundAttributeSe.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC files are 32-bit XFS. After the host's translation both load and round-trip through a derived save; the class's own save writes nothing.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 2 loose files; 2 archive entries |
| Load and save code | load: out of line; save: out of line, returns true without writing |
| Load | 2 of 2 files |
| Save | own 0, derived 2 of 2 (a written derived save) |
| Status | out of scope; would be whole |

## Inner workings

`rSoundAttributeSe::load` (0x6f8b10) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 3, `MODE_STATE`. `rSoundAttributeSe::save` (0x6f8ba0) returns true and writes nothing, so the round trip goes through a derived save that serializes the object again.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_game_common.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/mt/mt_attri/sound/se/mt/mt_atribase.aser` | 8,036 | `sound/mt/mt_attri/sound/se/mt` |
| `nativePC/rom/sound/sound_game_common/sound/se/mt/mt_atribase.aser` | 8,036 | `sound/sound_game_common/sound/se/mt` |
| `sound/sound_game_common.arc:sound\se\mt\mt_atribase` | 528 packed, 8,036 unpacked | `nativePC/rom/sound` |
