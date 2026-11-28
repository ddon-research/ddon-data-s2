---
status: partial
---

# rTblMenuOption

The layout of an options menu: categories, tabs, captions and the settings under each, with the control type and pull-down choices of each setting; one file per options screen *(inferred from the members and the file names `MenuOption…`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.tmo` |
| Version | XFS 15, minor version 4 (`DATA_VERSION = 4`); `u16` at 0x6 is 4 in 3 of 3 files |
| DTI id | `0x18b8fb84` |
| Base chain | `rTblMenuOption : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rTblMenuOption.h` |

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

`rTblMenuOption::load` (0x70b560) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 4, this, MODE_STATE)`; `rTblMenuOption::save` (0x70b5f0) is its mirror. The properties fill a tree: `mCtgr` (0x70) of `cCtgr` (`mSortId`, `mCtgrId`, `mTab`), each tab `cTab` (`mSortId`, `mTabId`, `mCaption`), each caption `cCaption` (`mSortId`, `mCaptionId`, `mData`), each setting `cData` (`mSortId`, `mDataId`, `mCtrlType`, `mPulldown`), each choice `cPulldown` (`mSortId`, `mPulldownId`).

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 3 loaded by the harness |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC files are 32-bit XFS; the host rewrites them to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIOption/ui/00_param/MenuOptionCharacter.tmo` | 6,738 | `ui/uGUIOption/ui/00_param` |
| `nativePC/rom/ui/uGUIOption/ui/00_param/MenuOptionSys_InTitle_win.tmo` | 5,609 | `ui/uGUIOption/ui/00_param` |
| `ui/uGUIOption.arc:ui\00_param\MenuOptionSys_InStage_win` | 1,448 packed, 5,508 unpacked | `ui` |
