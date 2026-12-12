---
status: reconstructed
---

# rSoundBossBgm

Which battle music plays against which enemy: per entry an enemy id, a music number and the stream request to play *([inferred](../../glossary.md#inferred) from the record fields `mEnemyId`, `mBgmNo`, `mSrqrId` and the file `sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sbb` |
| Version | `NativeVersion` 1 (`u32` at 0x4, after the magic `SBB\0`) |
| [DTI](../../glossary.md#dti) id | `0x75e5d582` |
| [Base chain](../../glossary.md#base-chain) | `rSoundBossBgm : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundBossBgm.h`](/recompilation/src/DD_ONLINE/prog/rSoundBossBgm.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundBossBgm::load` (0x6ecb30, a [harness-verified](../../glossary.md#harness-verified) approximate body) reads through an `MtDataReader`: `u32` magic `NativeFileMagic` and `u32` version `NativeVersion` (either mismatch fails), a `u32` count, and that many `cSoundBossBgm` records into one allocation, each read by `cSoundBossBgm::load`. `mpArrayData` and `mArrayDataNum` take the array and the count.

`rSoundBossBgm::save` (0x6eccd0, an [approximate body](../../glossary.md#approximate-body)) writes the magic 0x424253 (`SBB\0`), version 1 and the count, then per record `mEnemyId` and `mBgmNo` (`u32`) and `mSrqrId` (`u64`).

## Sample values

`nativePC/rom/sound/sound_game_common/sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb` (2,764 bytes): 172 records in the extractor's `SoundBossBgmList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `BgmNo` | `EnemyId` | `EnemyName` | `SrqrId` |
| --- | --- | --- | --- |
| 60 | 86016 | {En: "Cyclops", Jp: "Cyclops"} | {PathCRC: 1815401762, ResourceID: 1620658146629702946, Type: 377338879, TypeName: "rSoundStreamRequest", …} |
| 60 | 86017 | {En: "Cyclops", Jp: "Cyclops"} | {PathCRC: 1815401762, ResourceID: 1620658146629702946, Type: 377338879, TypeName: "rSoundStreamRequest", …} |
| 60 | 86018 | {En: "Armored Cyclops", Jp: "Armored Cyclops"} | {PathCRC: 1815401762, ResourceID: 1620658146629702946, Type: 377338879, TypeName: "rSoundStreamRequest", …} |
| 60 | 86019 | {En: "Armored Cyclops", Jp: "Armored Cyclops"} | {PathCRC: 1815401762, ResourceID: 1620658146629702946, Type: 377338879, TypeName: "rSoundStreamRequest", …} |
| 60 | 86048 | {En: "Colossus", Jp: "Colossus"} | {PathCRC: 1815401762, ResourceID: 1620658146629702946, Type: 377338879, TypeName: "rSoundStreamRequest", …} |

## Data model

`sound_boss_bgm.sbb` picks the battle music for an enemy: each of its 172 records an enemy id, a music number and the stream request that holds the music. 114 of the ids resolve through the enemy names, the Cyclops and its armoured kind among them (music 60) and the Troll (68); 53 records give music 0.

<!-- data-model:generated begin -->
The classes `rSoundBossBgm` holds its data in: 3 types with 3 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundBossBgm.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundBossBgm::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundBossBgm::cSoundBossBgm` | The battle music for one enemy: the enemy id, the music number and the stream request; 172 enemies, 114 of whose ids the enemy names resolve. | `MtObject` | 3 |
| `rSoundBossBgm::cSoundBossBgm::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundBossBgm`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayData` | `rSoundBossBgm::cSoundBossBgm*` |  | The records, one allocation. |
| 0x78 | `mArrayDataNum` | `u32` |  | The number of records, 172 in the one file. |

### Nested types

#### `rSoundBossBgm::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundBossBgm::cSoundBossBgm`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnemyId` | `u32` |  | The enemy id, such as 0x015000 (the Cyclops) or 0x015040 (the Troll). |
| 0xc | `mBgmNo` | `u32` |  | The battle music's number, 60 to 76 or 160 to 162 (60 for the Cyclops, 68 for the Troll); 0 on 53 records. *(inferred: the name)* |
| 0x10 | `mSrqrId` | `u64` |  | The stream request that holds the music, as a 64-bit id: one value on most records, 0 on the others. *(inferred: the name)* |

#### `rSoundBossBgm::cSoundBossBgm::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Readers

No function outside these classes' own methods names them.

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 172 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 172 | 172 | 172 | 172 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/sound/sound_game_common/sound/stream/bgm/bgm_battle/*.sbb` | 1 | 172 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `BgmNo` |  | 172 | 27 | `0` | `171` | `0` (53), `60` (15), `63` (14) |
| `EnemyId` |  | 172 | 120 | `66320` (Death Knight) | `4294967295` | `4294967295` (53), `132098` (Zuhl) (1), `132099` (Altered Zuhl) (1) |
| `EnemyName.En` |  | 114 | 69 |  |  | `"Cyclops"` (7), `"Bifrest"` (3), `"Black Knight"` (3) |
| `EnemyName.Jp` |  | 114 | 69 |  |  | `"Cyclops"` (7), `"Bifrest"` (3), `"Black Knight"` (3) |
| `SrqrId.PathCRC` |  | 172 | 2 | `0` | `1815401762` | `1815401762` (119), `0` (53) |
| `SrqrId.ResourceID` |  | 172 | 2 | `0` | `1620658146629702946` | `1620658146629702946` (119), `0` (53) |
| `SrqrId.Type` |  | 172 | 2 | `0` | `377338879` | `377338879` (119), `0` (53) |
| `SrqrId.TypeName` |  | 172 | 2 |  |  | `"rSoundStreamRequest"` (119), `"0"` (53) |

The names come from the game's message files (`enemy_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `ResourceInfoS` | 172 |
| `SoundBossBgm` | 172 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/sound/sound_game_common/sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rSoundStreamRequest](rSoundStreamRequest.md) | 119 DTI ids in its file, inside the records' `mSrqrId` |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `sound/sound_game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_game_common/sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb` | 2,764 | `sound/sound_game_common/sound/stream/bgm/bgm_battle` |
| `sound/sound_game_common.arc:sound\stream\bgm\bgm_battle\sound_boss_bgm` | 480 packed, 2,764 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_game_common/sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb.json`](/client/02030004-v2/sound/sound_game_common/sound/stream/bgm/bgm_battle/sound_boss_bgm.sbb.json).
