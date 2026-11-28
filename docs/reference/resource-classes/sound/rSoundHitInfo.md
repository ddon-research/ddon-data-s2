---
status: reconstructed
---

# rSoundHitInfo

The hit sounds of a weapon or attack class, per surface it strikes: body, bone, iron, stone, wood, water, smoke, ice and others *(inferred from the record fields `mBody`, `mBone`, `mIron`, `mStone`, `mWood`, `mWater`, `mSmoke`, `mIce`, `mEtc00` to `mEtc06` and the files' folder `sound/se/game/hit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.shi` |
| Version | `NativeVersion` 5 (`u32` at 0x4, after the magic `SHI\0`) |
| DTI id | `0x6c3842ed` |
| Base chain | `rSoundHitInfo : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundHitInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 17 loose files; 17 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 17 of 17 files |
| Save | own 17 of 17 |
| Status | whole |

## Inner workings

`rSoundHitInfo::load` (0x6ee350, a harness-verified approximate body) reads through an `MtDataReader`: `u32` magic `NativeFileMagic` and `u32` `mVersion`, which must be `NativeVersion`; a `u32` count; and that many `cSoundHitInfo` records into one allocation (`mpArrayData`, `mArrayDataNum`). `cSoundHitInfo::load` (0x6edf00) reads per record `mBody`, `mBone`, `mIron`, `mStone`, `mWood`, `mWater`, `mSmoke`, `mAalche`, `mIce`, `mWeek1`, `mWeek2` and `mEtc00` to `mEtc06`.

`rSoundHitInfo::save` (0x6ee4f0) writes the magic 0x494853 (`SHI\0`), version 5 and the count, then each record by `cSoundHitInfo::save` (0x6ee000) in the same field order.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 17 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries of `sound/sound_battle_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_battle_common/sound/se/game/hit/em_hit_large.shi` | 1,884 | `sound/sound_battle_common/sound/se/game/hit` |
| `nativePC/rom/sound/sound_battle_common/sound/se/game/hit/wep302.shi` | 1,884 | `sound/sound_battle_common/sound/se/game/hit` |
| `sound/sound_battle_common.arc:sound\se\game\hit\wep302` | 432 packed, 1,884 unpacked | `nativePC/rom/sound` |
