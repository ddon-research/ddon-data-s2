---
status: reconstructed
---

# rTutorialList

The list of tutorial guides: per guide its id, sort order, title message index, category and the quest that opens it *(inferred from the members and the file name `tutorial_guide_list`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tlt` |
| Version | 5: `u32` at 0x4 after the magic `TLT\0` (0x544c54); 5 in the one file |
| DTI id | `0x4cdcd5b5` |
| Base chain | `rTutorialList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTutorialList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rTutorialList::load` (0x70e7e0, a rendered body) reads the magic and the version (either wrong returns false), then `mArray` (0x70) with `nDDOIO::readMtArray`: a count and that many `cTutorialNode`, five `u32` each: `mId` (0x8), `mSortNo` (0xc), `mTitleGmdIdx` (0x10), `mCategory` (0x14) and `mOpenQuestId` (0x18). `rTutorialList::save` (0x70e6b0, an approximate body) writes the magic, 5, the count and the five fields of each node.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/tutorial_guide/ui/00_param/tutorial_guide/tutorial_guide_list.tlt` | 3,492 | `tutorial_guide/ui/00_param/tutorial_guide` |
| `tutorial_guide.arc:ui\00_param\tutorial_guide\tutorial_guide_list` | 1,584 packed, 3,492 unpacked | `.` |
