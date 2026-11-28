---
status: partial
---

# rTblMenuComm

The entries of a communication menu (emotes, pawn commands, simple chat texts): lists by category, each entry two ids and a voice id; three files, one per menu *(inferred from the members and the file names `emotion_text`, `pawn_command_text`, `simple_text`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tmc` |
| Version | XFS 15, minor version 3 (`DATA_VERSION = 3`); `u16` at 0x6 is 3 in 3 of 3 files |
| DTI id | `0x2ad9e88a` |
| Base chain | `rTblMenuComm : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTblMenuComm.h` |

## Status

!!! warning "Partial"
    Out of the census's scope: the PC files are 32-bit XFS. The host translates them at staging (`xfs::to_ps4`), and then every file loads and round-trips through the class's own save, so the class would be whole.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 3 loose; 3 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 3 of 3 |
| Save | own 3 of 3 |
| Status | out of scope (differs: 32-bit XFS); would be whole |

## Inner workings

`rTblMenuComm::load` (0x70a410) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 3, this, MODE_STATE)`; `rTblMenuComm::save` (0x70a4a0) is its mirror, `serializeBinary(out, 3, this, MODE_STATE, &DTI)`. The properties fill `mResourceType` (0x70) and `mArray` (0x78), a list of `cDataList` (`mCtgrId` and `mList`), each list of `cData` (`mId`, `mId2`, `mVoiceId`).

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 3 loaded by the harness |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 3 in `lng_jpn.lrc` |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/emotion_text.tmc` | 2,794 | `ui/gui_cmn/ui/00_param` |
| `nativePC/rom/ui/gui_cmn/ui/00_param/simple_text.tmc` | 7,535 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\emotion_text` | 720 packed, 2,794 unpacked | `ui` |
