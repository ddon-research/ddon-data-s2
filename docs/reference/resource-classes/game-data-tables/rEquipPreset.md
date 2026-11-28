---
status: reconstructed
---

# rEquipPreset

An equipment preset for the character editor: the list of item ids a job or a coordinate outfit puts on the character. Every file holds ten items (`job05.equip_preset`, `coordinate01.equip_preset`) *(inferred from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.equip_preset` |
| Version | `u32` at 0x0 = 7 (`getDataVersion()`, `cEquipPreset::DATA_VERSION`) |
| DTI id | `0x7106d076` |
| Base chain | `rEquipPreset : rTbl2<cEquipPreset> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEquipPreset.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 21 loose files; 21 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 21 of 21 files (all-roots run t649) |
| Save | own 0; derived 21 of 21 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x6710f0, recorded), the default one written out in the unit; `rTbl2<cEquipPreset>::load` (0x1a8cb30) checks the version. `rEquipPreset::loadData` (0x6710d0) reads each record, 4 bytes on disk: `mItemId` (`u32`, 0x8, through `nDDOIO::readData`). Every file holds 10 records, 48 bytes.

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset` (48 bytes): 10 records of `cEquipPreset` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mItemId` |
| --- |
| 0 |
| 0 |
| 0 |
| 0 |
| 490 |

ddon-extractor's JSON agrees on all 10 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 21 entries in ARCC tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 13 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit/obj/pl/pl000000/edit/preset/equip/coordinate01.equip_preset` | 48 | `character_edit/obj/pl/pl000000/edit/preset/equip` |
| `nativePC/rom/equip_preset_job03/obj/pl/pl000000/edit/preset/equip/job03.equip_preset` | 48 | `equip_preset_job03/obj/pl/pl000000/edit/preset/equip` |
| `equip_preset_coordinate01.arc:obj\pl\pl000000\edit\preset\equip\coordinate01` | 24 packed, 48 unpacked | `.` |
