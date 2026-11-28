---
status: reconstructed
---

# rTutorialDialogMessage

One tutorial guide's dialog: the message indexes of its title and category, and its pages, each two words; one file per guide (`tutorial_guide_NNN`) *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tdm` |
| Version | 2: `u32` at 0x4 after the magic `TDM\0` (0x4d4454); 2 in 64 of 64 sampled files |
| DTI id | `0x7d8f00bd` |
| Base chain | `rTutorialDialogMessage : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTutorialDialogMessage.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 174 loose; 174 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 174 of 174 |
| Save | own 174 of 174 |
| Status | whole |

## Inner workings

`rTutorialDialogMessage::load` (0x70def0) reads the magic and the version (either wrong returns false), then `mTitleGmdIdx` and `mCategoryGmdIdx` (`u32`), then `mPageInfo` with `nDDOIO::readMtArray`: a count and that many page records of two `u32` words. `rTutorialDialogMessage::save` (0x70ddd0) writes the same in the same order.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 174 loaded by the harness |
| loaded or held by | `rArchiveListArray` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 16 in 11 of 24 sampled `.ala` |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 117 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/tguide/tutorial_guide_100/ui/00_param/tutorial_guide/tutorial_guide_100.tdm` | 60 | `tguide/tutorial_guide_100/ui/00_param/tutorial_guide` |
| `nativePC/rom/tguide/tutorial_guide_314/ui/00_param/tutorial_guide/tutorial_guide_314.tdm` | 52 | `tguide/tutorial_guide_314/ui/00_param/tutorial_guide` |
| `tguide/tutorial_guide_100.arc:ui\00_param\tutorial_guide\tutorial_guide_100` | 48 packed, 60 unpacked | `tguide` |
