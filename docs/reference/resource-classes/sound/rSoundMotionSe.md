---
status: partial
---

# rSoundMotionSe

The sound effects a character's or enemy's motions trigger, as an XFS object database indexed by id *(inferred from the class name, the member `mMotionSe`, `createIDToIndexTbl` and the files' folders `sound/se/em` and `sound/se/hm`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.mser` |
| Version | 9, the XFS minor version (`u16` at 0x6); the load passes 9 as a literal |
| DTI id | `0x4ca26828` |
| Base chain | `rSoundMotionSe : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundMotionSe.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC files are 32-bit XFS. After the host's translation all 483 load and round-trip through its own save.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 483 loose files; 483 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 483 of 483 files |
| Save | own 483 of 483 |
| Status | out of scope; would be whole |

## Inner workings

`rSoundMotionSe::load` (0x6fb010) deserializes the [XFS](../../formats/xfs.md) database into the member object `mMotionSe` (not into `this`) with an `MtSerializer` (64 KiB), version 9, `MODE_STATE`, then builds the id-to-index table with `createIDToIndexTbl`. `rSoundMotionSe::save` (0x6faf80) serializes `mMotionSe` back as version 9 with no DTI.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | `rOmParam` | 58 DTI ids in 2 of 2 `.omp` |
| named by | `rArchiveListArray`, `rLanguageResIDConverter` | 47 and 194 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and the enemies' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/sound/se/em/em010100/em010100.mser` | 5,753 | `EM/EM010100/sound/se/em/em010100` |
| `nativePC/rom/EM/EM011068/sound/se/hm/hm.mser` | 40,453 | `EM/EM011068/sound/se/hm` |
| `Human.arc:sound\se\hm\hm` | 3,832 packed, 40,453 unpacked | `nativePC/rom` |
