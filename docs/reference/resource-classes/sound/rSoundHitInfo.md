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
| [Base chain](../../glossary.md#base-chain) | `rSoundHitInfo : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundHitInfo.h`](/recompilation/src/DD_ONLINE/prog/rSoundHitInfo.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 17 loose files; 17 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 17 of 17 files |
| Save | own 17 of 17 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundHitInfo::load` (0x6ee350, a [harness-verified](../../glossary.md#harness-verified) [approximate body](../../glossary.md#approximate-body)) reads through an `MtDataReader`: `u32` magic `NativeFileMagic` and `u32` `mVersion`, which must be `NativeVersion`; a `u32` count; and that many `cSoundHitInfo` records into one allocation (`mpArrayData`, `mArrayDataNum`). `cSoundHitInfo::load` (0x6edf00) reads per record `mBody`, `mBone`, `mIron`, `mStone`, `mWood`, `mWater`, `mSmoke`, `mAalche`, `mIce`, `mWeek1`, `mWeek2` and `mEtc00` to `mEtc06`.

`rSoundHitInfo::save` (0x6ee4f0) writes the magic 0x494853 (`SHI\0`), version 5 and the count, then each record by `cSoundHitInfo::save` (0x6ee000) in the same field order.

## Data model

A hit sound file gives, for a kind of weapon or attack, the sound request to play for each surface it strikes: flesh, bone, iron, stone, wood, water, smoke, an alchemical body, ice, two weak points and seven others. 17 files, each a list of such records.

<!-- data-model:generated begin -->
The classes `rSoundHitInfo` holds its data in: 3 types with 18 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundHitInfo.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundHitInfo::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundHitInfo::cSoundHitInfo` | The hit sound for each surface a blow can strike, for one kind of weapon or attack. | `MtObject` | 18 |
| `rSoundHitInfo::cSoundHitInfo::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundHitInfo`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayData` | `rSoundHitInfo::cSoundHitInfo*` |  | The records, one allocation. |
| 0x78 | `mArrayDataNum` | `u32` |  | The number of records. |
| 0x7c | `mVersion` | `u32` |  | The file's version, which must be `NativeVersion`. |

### Nested types

#### `rSoundHitInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundHitInfo::cSoundHitInfo`

A class of 80 bytes (0x50); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBody` | `s32` |  | The sound request for a hit on flesh. *(inferred: the name)* |
| 0xc | `mBone` | `s32` |  | On bone. *(inferred: the name)* |
| 0x10 | `mIron` | `s32` |  | On iron. *(inferred: the name)* |
| 0x14 | `mStone` | `s32` |  | On stone. *(inferred: the name)* |
| 0x18 | `mWood` | `s32` |  | On wood. *(inferred: the name)* |
| 0x1c | `mWater` | `s32` |  | On water. *(inferred: the name)* |
| 0x20 | `mSmoke` | `s32` |  | On smoke or a ghostly body. *(inferred: the name)* |
| 0x24 | `mAalche` | `s32` |  | On an alchemical body (the spelling is the game's). *(inferred: the name)* |
| 0x28 | `mIce` | `s32` |  | On ice. *(inferred: the name)* |
| 0x2c | `mWeek1` | `s32` |  | On the first weak point (the spelling `Week` is the game's). *(inferred: the name)* |
| 0x30 | `mWeek2` | `s32` |  | On the second weak point. *(inferred: the name)* |
| 0x34 | `mEtc00` | `s32` |  | On another surface, 0. *(inferred: the name)* |
| 0x38 | `mEtc01` | `s32` |  | On another surface, 1. |
| 0x3c | `mEtc02` | `s32` |  | On another surface, 2. |
| 0x40 | `mEtc03` | `s32` |  | On another surface, 3. |
| 0x44 | `mEtc04` | `s32` |  | On another surface, 4. |
| 0x48 | `mEtc05` | `s32` |  | On another surface, 5. |
| 0x4c | `mEtc06` | `s32` |  | On another surface, 6. |

#### `rSoundHitInfo::cSoundHitInfo::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

- `cpHpDamageCtrl::callDamageSe` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `sSoundExt::getHitSeTableResource` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- `sSoundExt::loadHitSeTableResource` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 17 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 17 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `sound/sound_battle_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_battle_common/sound/se/game/hit/em_hit_large.shi` | 1,884 | `sound/sound_battle_common/sound/se/game/hit` |
| `nativePC/rom/sound/sound_battle_common/sound/se/game/hit/wep302.shi` | 1,884 | `sound/sound_battle_common/sound/se/game/hit` |
| `sound/sound_battle_common.arc:sound\se\game\hit\wep302` | 432 packed, 1,884 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_battle_common/sound/se/game/hit/em_hit_large.shi.json`](/client/02030004-v2/sound/sound_battle_common/sound/se/game/hit/em_hit_large.shi.json).
