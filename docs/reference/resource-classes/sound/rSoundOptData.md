---
status: reconstructed
---

# rSoundOptData

The sound options table: per option category and item, a value for each of 6 channels *(inferred from the record fields `mCategory`, `mItem`, `mChannel[6]` and the file name `option.sot`; what the channels are is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sot` |
| Version | 1 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x6b3ced04` |
| Base chain | `rSoundOptData : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundOptData.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
| Save | derived 1 of 1 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cSoundOptData` records, read by `rTbl2<cSoundOptData>::load` (0x1aa71a0) and `loadCore` (0x1aa72b0). `rSoundOptData::loadData` (0x6bd830) reads per record `mCategory`, `mItem` and `mChannel[0]` to `[5]`. The file holds 15 records.

## Sample values

`nativePC/rom/sound/sound_common/sound/set/option.sot` (488 bytes): 15 records of `cSoundOptData` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mCategory` | `mItem` | `mChannel` † |
| --- | --- | --- |
| 2 | 0 | [2, -1, -1, -1, …] (6) |
| 2 | 1 | [1, -1, -1, -1, …] (6) |
| 3 | 0 | [80, 81, -1, -1, …] (6) |
| 1 | 4 | [20, 40, 78, -1, …] (6) |
| 3 | 1 | [10, 30, 31, 70, …] (6) |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 30 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/option.sot` | 488 | `sound/sound_common/sound/set` |
| `sound/sound_common.arc:sound\set\option` | 152 packed, 488 unpacked | `nativePC/rom/sound` |
