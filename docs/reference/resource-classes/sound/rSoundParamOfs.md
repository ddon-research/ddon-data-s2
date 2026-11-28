---
status: reconstructed
---

# rSoundParamOfs

Offsets applied to sound-effect parameters: per entry a volume, pitch shift, program number, priority, ids, limit, centre volume, curve ids and sub-mixer *(inferred from the record fields `mVolume`, `mPitchShift`, `mProgramNo`, `mVolCurveId`, `mSubmixer` and the file name `hm_offset.spo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.spo` |
| Version | 2 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x58690ce8` |
| Base chain | `rSoundParamOfs : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundParamOfs.h` |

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

An [rTbl2](../../formats/rtbl2.md) table of `cSoundParamOfs` records, read by `rTbl2<cSoundParamOfs>::load` (0x1ab1b20) and `loadCore` (0x1ab1c30). `rSoundParamOfs::loadData` (0x6ef4c0, a recorded body) reads per record, in order: `mVolume`, `mPitchShift`, `mProgramNo`; `mPriority`, `mGlobal`, `mID1`, `mID2`, `mID3`, `mLimit`, `mCenterVol` (`s8` each); `mVolCurveId`, `mEffectCurveId`, `mLfeCurveId`, `mDirectionalCurveId`; and `mSubmixer` (`s8`). The file holds 5 records.

## Sample values

`nativePC/rom/sound/sound_game_common/sound/se/hm/hm_offset.spo` (138 bytes): 5 records of `cSoundParamOfs` (40 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mVolume` | 0 | 0 | 0 | 0 | 0 |
| `mPitchShift` | 0 | 0 | 0 | 0 | 0 |
| `mProgramNo` | 0 | 0 | 0 | 0 | 0 |
| `mPriority` | 0 | -10 | -11 | -20 | -20 |
| `mGlobal` | 0 | 0 | 0 | 0 | 0 |
| `mID1` | 0 | 10 | 10 | 10 | 20 |
| `mID2` | 0 | 0 | 0 | 0 | 0 |
| `mID3` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 15 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_game_common/sound/se/hm/hm_offset.spo` | 138 | `sound/sound_game_common/sound/se/hm` |
| `sound/sound_game_common.arc:sound\se\hm\hm_offset` | 64 packed, 138 unpacked | `nativePC/rom/sound` |
