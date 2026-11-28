---
status: reconstructed
---

# rSoundBossBgm

Which battle music plays against which enemy: per entry an enemy id, a music number and the stream request to play *(inferred from the record fields `mEnemyId`, `mBgmNo`, `mSrqrId` and the file `sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sbb` |
| Version | `NativeVersion` 1 (`u32` at 0x4, after the magic `SBB\0`) |
| DTI id | `0x75e5d582` |
| Base chain | `rSoundBossBgm : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundBossBgm.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rSoundBossBgm::load` (0x6ecb30, a harness-verified approximate body) reads through an `MtDataReader`: `u32` magic `NativeFileMagic` and `u32` version `NativeVersion` (either mismatch fails), a `u32` count, and that many `cSoundBossBgm` records into one allocation, each read by `cSoundBossBgm::load`. `mpArrayData` and `mArrayDataNum` take the array and the count.

`rSoundBossBgm::save` (0x6eccd0, an approximate body) writes the magic 0x424253 (`SBB\0`), version 1 and the count, then per record `mEnemyId` and `mBgmNo` (`u32`) and `mSrqrId` (`u64`).

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rSoundStreamRequest](rSoundStreamRequest.md) | 119 DTI ids in its file, inside the records' `mSrqrId` |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_game_common/sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb` | 2,764 | `sound/sound_game_common/sound/stream/bgm/bgm_battle` |
| `sound/sound_game_common.arc:sound\stream\bgm\bgm_battle\sound_boss_bgm` | 480 packed, 2,764 unpacked | `nativePC/rom/sound` |
