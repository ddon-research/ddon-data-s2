---
status: partial
---

# rScenario

A stage's scripted scenario objects, such as its doors and its state machines, stored as an XFS object database *(inferred from the file names `st0100_door_00.sce`, `st0210_fsm.sce` and their folder `scr/<stage>/etc`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sce` |
| Version | 6, the XFS minor version (`u16` at 0x6); the load passes 6 as a literal |
| DTI id | `0x65b275e5` |
| Base chain | `rScenario : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rScenario.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC files are 32-bit XFS. The host translates every file, and all 232 then load and round-trip.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 232 loose files; 232 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: out of line |
| Load | 232 of 232 files |
| Save | own 5, derived 232 of 232 |
| Status | out of scope; would be whole |

## Inner workings

`rScenario::load` (0x6f7f40) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 6, `MODE_STATE`. `rScenario::save` (0x6f7fd0) serializes `this` as version 6 with no DTI and returns true whatever the serializer returns. Both bodies are proven.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | `rArchiveListArray` | 23 DTI ids in 12 of 24 sampled `.ala` |
| named by | `rLanguageResIDConverter` | 154 DTI ids in `lng_jpn.lrc` |
| held by | [rArchive](../../formats/archive.md) | entries of the stages' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100_00/scr/st0100/etc/st0100_door_00.sce` | 1,560 | `stage/st0100/st0100_00/scr/st0100/etc` |
| `nativePC/rom/stage/st0210/st0210/scr/st0210/etc/st0210_fsm.sce` | 1,579 | `stage/st0210/st0210/scr/st0210/etc` |
| `stage/st0100/st0100_00.arc:scr\st0100\etc\st0100_fsm_00` | 3,784 packed, 13,297 unpacked | `nativePC/rom/stage/st0100` |
