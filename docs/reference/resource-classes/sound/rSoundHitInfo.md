---
status: reconstructed
---

# rSoundHitInfo

The hit sounds of a weapon or attack class, per surface it strikes: body, bone, iron, stone, wood, water, smoke, ice and others *([inferred](../../glossary.md#inferred) from the record fields `mBody`, `mBone`, `mIron`, `mStone`, `mWood`, `mWater`, `mSmoke`, `mIce`, `mEtc00` to `mEtc06` and the files' folder `sound/se/game/hit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.shi` |
| Version | `NativeVersion` 5 (`u32` at 0x4, after the magic `SHI\0`) |
| [DTI](../../glossary.md#dti) id | `0x6c3842ed` |
| Base chain | `rSoundHitInfo : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundHitInfo.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 17 loose files; 17 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 17 of 17 files |
| Save | own 17 of 17 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundHitInfo::load` (0x6ee350, a harness-verified approximate body) reads through an `MtDataReader`: `u32` magic `NativeFileMagic` and `u32` `mVersion`, which must be `NativeVersion`; a `u32` count; and that many `cSoundHitInfo` records into one allocation (`mpArrayData`, `mArrayDataNum`). `cSoundHitInfo::load` (0x6edf00) reads per record `mBody`, `mBone`, `mIron`, `mStone`, `mWood`, `mWater`, `mSmoke`, `mAalche`, `mIce`, `mWeek1`, `mWeek2` and `mEtc00` to `mEtc06`.

`rSoundHitInfo::save` (0x6ee4f0) writes the magic 0x494853 (`SHI\0`), version 5 and the count, then each record by `cSoundHitInfo::save` (0x6ee000) in the same field order.

## Data model

<!-- data-model:generated begin -->
The classes `rSoundHitInfo` holds its data in, from the DWARF layout records: 3 types with 18 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundHitInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundHitInfo::MyDTI` |  | `MtDTI` | 0 |
| `rSoundHitInfo::cSoundHitInfo` |  | `MtObject` | 18 |
| `rSoundHitInfo::cSoundHitInfo::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rSoundHitInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayData` | `rSoundHitInfo::cSoundHitInfo*` |  |  |
| 0x78 | `mArrayDataNum` | `u32` |  |  |
| 0x7c | `mVersion` | `u32` |  |  |

### Nested types

#### `rSoundHitInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundHitInfo::cSoundHitInfo`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBody` | `s32` |  |  |
| 0xc | `mBone` | `s32` |  |  |
| 0x10 | `mIron` | `s32` |  |  |
| 0x14 | `mStone` | `s32` |  |  |
| 0x18 | `mWood` | `s32` |  |  |
| 0x1c | `mWater` | `s32` |  |  |
| 0x20 | `mSmoke` | `s32` |  |  |
| 0x24 | `mAalche` | `s32` |  |  |
| 0x28 | `mIce` | `s32` |  |  |
| 0x2c | `mWeek1` | `s32` |  |  |
| 0x30 | `mWeek2` | `s32` |  |  |
| 0x34 | `mEtc00` | `s32` |  |  |
| 0x38 | `mEtc01` | `s32` |  |  |
| 0x3c | `mEtc02` | `s32` |  |  |
| 0x40 | `mEtc03` | `s32` |  |  |
| 0x44 | `mEtc04` | `s32` |  |  |
| 0x48 | `mEtc05` | `s32` |  |  |
| 0x4c | `mEtc06` | `s32` |  |  |

#### `rSoundHitInfo::cSoundHitInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `sSoundExt::getHitSeTableResource` (`shared/sSoundExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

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
