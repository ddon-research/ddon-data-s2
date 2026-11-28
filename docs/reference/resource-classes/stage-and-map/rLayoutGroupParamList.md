---
status: reconstructed
---

# rLayoutGroupParamList

Parameters per layout group of a stage: up to 512 groups, each with its area-hit shapes and zone shapes, so that a group of placed objects can be switched or tested by region *(inferred from the members `mGroupList`, `cGroupParam`, `AreaHitShape` and `nZone::ShapeInfo*`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.gpl` |
| Version | 64 (`u32` at 0x4, after the magic `gpl\0`); the census did not find it, because the comparison is in `rLayoutGroupParam.cpp` |
| DTI id | `0x2a37242d` |
| Base chain | `rLayoutGroupParamList : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 2,054 loose files; 2,054 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 2,054 of 2,054 files |
| Save | 2,054 of 2,054 round-trip through a derived save; its own save round-trips none |
| Status | whole |

## Inner workings

`rLayoutGroupParamList::load` (0x69bd00, a recorded body) reads through an `MtDataReader`:

1. `u32` magic, 0x6c7067 (`gpl\0`).
2. `u32` version, 64.
3. A `u32` count and that many `u32` into `mGroupList` (up to `GROUP_NUM`, 512).
4. A `u32` group count; when it is zero the load ends there.
5. `nLayoutGroupParam::NeedAllocCountInfo`: the total numbers of area-hit shapes and of each zone shape kind, from which the load allocates one buffer for the `cGroupParam` records and all their shapes (`mAllocInfo`).
6. The groups and their shapes, into that buffer.

`rLayoutGroupParamList::save` (0x69c3e0) exists, but on the harness its output does not round-trip; the derived save does.

## Sample values

`nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl` (177,648 bytes): 488 records in the extractor's `GroupParamBuff` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `AreaHitShapeList` | [] | [] | [] | [] | [] |
| `DataCommon` | {Group: 0, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 1, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 2, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 3, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} | {Group: 4, HasMarkerPos: false, IsDisableSplit: true, IsParts: false, …} |
| `DataLotFlag` | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} | {DataLotFlag: 3452764160, LotFlagNo: 0} |
| `DeleteCondition1` | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} |
| `DeleteCondition2` | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} | {DeleteCondition: 0, LayoutFlag: false, LotFlag: false} |
| `GuardData` | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} | {LayoutFlagNo: 0, QuestNo: 0} |
| `KillAreaList` | [2 entries] | [2 entries] | [1 entries] | [1 entries] | [1 entries] |
| `KillAreaType` | 1 | 1 | 1 | 1 | 1 |

The first 8 of 19 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl` | 177,648 | `stage/st0100/st0100/scr/st0100/etc` |
| `nativePC/rom/stage/st0809/st0809/scr/pd/pd001/etc/pd001_01_s.gpl` | 2,192 | `stage/st0809/st0809/scr/pd/pd001/etc` |
| `stage/st0100/st0100.arc:scr\st0100\etc\st0100_s` | 1,808 packed, 15,532 unpacked | `nativePC/rom/stage/st0100` |
