---
status: reconstructed
---

# rLayout

What a stage places, and where: enemies, NPCs, general points and 18 kinds of objects (doors, levers, ladders, treasure boxes, warps and more), one set-info record each. A stage has many layout files, split by part and time of day *(inferred from the file names, such as `st0123_16m19n_p13`, and from `filePath2LayoutID` and `filePath2SplitID`)*. The largest class on disk after [rTexture](../texture-and-material/rTexture.md): 13,648 files.

## At a glance

| | |
| --- | --- |
| Extension | `.lot` |
| Version | 0x75, 117 (`u32` at 0x4, after the magic `lot\0`) |
| DTI id | `0x15302ef4` |
| Base chain | `rLayout : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLayout.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 13,648 loose files; 13,648 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 13,648 of 13,648 files |
| Save | 13,648 of 13,648 round-trip through a derived save; the class has no save of its own |
| Status | whole |

## Inner workings

`rLayout::load` (0x693e60, a harness-verified body) reads through an `MtDataReader`:

1. `u32` magic, 0x746f6c (`lot\0`).
2. `u32` version, 0x75.
3. `mSetInfoNeedNums`: one count per set-info kind, 21 in all (`cSetInfoEnemy`, `cSetInfoNpc`, `cSetInfoGeneralPoint`, `cSetInfoOm` and its 17 kinds from `cSetInfoOmBoard` to `cSetInfoOmWarp`). The load allocates one buffer for all of them.
4. A `u32` count, then that many `SetInfo` records, each by `SetInfo::load` (slot 6): an `s32` `mID`, an `s32` kind id that `nLayout::getSetInfoDtiFromTable` turns into the kind's DTI, then the kind's own fields into the next free object of that kind.
5. From the file's path, `filePath2LayoutID` and `filePath2SplitID` set the layout and split ids, and `mIndex` maps each record's `mID` to its position.

The game cannot write these files: `rLayout` inherits `cResource::save`, which returns false.

## Sample values

`nativePC/rom/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot` (600 bytes): 5 records in the extractor's `Array` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Id` | `Info` | `Type` | `TypeName` |
| --- | --- | --- | --- |
| 0 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 1 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 2 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 3 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |
| 4 | {AreaMasterNo: 0, AreaReleaseNo: 0, AreaReleaseOFF: false, AreaReleaseON: false, …} | 0 | "SetInfoOm" |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rAIFSM](../ai-and-fsm/rAIFSM.md) | member `cSetInfoOmLever::mFSMCamEv`, a `cResPath<rAIFSM>` |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot` | 600 | `stage/pd000/pd000_00/scr/pd/pd000/etc` |
| `nativePC/rom/stage/st0123/lot/st0123_16m19n/scr/st0123/etc/st0123_16m19n_p13.lot` | 700 | `stage/st0123/lot/st0123_16m19n/scr/st0123/etc` |
| `stage/pd000/pd000_00.arc:scr\pd\pd000\etc\pd000_00m00n_s04` | 160 packed, 600 unpacked | `nativePC/rom/stage/pd000` |
