---
status: reconstructed
---

# rSndPitchLimit

The character editor's voice pitch limits: per voice type and sex, the upper and lower pitch bound, one file for player characters and one for pawns *(inferred from the record fields `mVoiceType`, `mSex`, `mLimitUpper`, `mLimitDowner` and the file names `voice_pitch.spl`, `voice_pitch_pawn.spl`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.spl` |
| Version | 1 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x77293528` |
| Base chain | `rSndPitchLimit : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSndPitchLimit.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 2 loose files; 2 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 2 of 2 files |
| Save | derived 2 of 2 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cSndPitchLimitData` records, read by `rTbl2<cSndPitchLimitData>::load` (0x1aa6cd0) and `loadCore` (0x1aa6de0). `rSndPitchLimit::loadData` (0x6bcf20) reads per record `mVoiceType`, `mSex`, `mLimitUpper` and `mLimitDowner`. The two files hold 24 and 18 records.

## Sample values

`nativePC/rom/character_edit_select/sound/etc/voice_pitch.spl` (392 bytes): 24 records of `cSndPitchLimitData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mVoiceType` | `mSex` | `mLimitUpper` | `mLimitDowner` |
| --- | --- | --- | --- |
| 1 | 0 | 120 | -120 |
| 2 | 0 | 120 | -120 |
| 3 | 0 | 120 | -120 |
| 4 | 0 | 120 | -120 |
| 5 | 0 | 120 | -120 |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | entries of `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/sound/etc/voice_pitch.spl` | 392 | `character_edit_select/sound/etc` |
| `nativePC/rom/character_edit_select/sound/etc/voice_pitch_pawn.spl` | 296 | `character_edit_select/sound/etc` |
| `character_edit_select.arc:sound\etc\voice_pitch_pawn` | 72 packed, 296 unpacked | `nativePC/rom` |
