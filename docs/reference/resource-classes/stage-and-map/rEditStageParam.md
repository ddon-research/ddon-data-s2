---
status: reconstructed
---

# rEditStageParam

The settings of the character editor's stage: weather and time of day per entry, and the schedulers and weather tables the stage uses *([inferred](../../glossary.md#inferred) from the member names `mWeatherID`, `mHour`, `mMinite` and from the paths in its file)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esp` |
| Version | `DATA_VERSION` 12 (`u32` at 0x4, after the magic `esp\0`) |
| [DTI](../../glossary.md#dti) id | `0x20ba8e3c` |
| Base chain | `rEditStageParam : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEditStageParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 1 of 1 files |
| Save | 1 of 1 round-trip through its own save |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEditStageParam::load` (0x6618e0, a [harness-verified body](../../glossary.md#body)) reads through an `MtDataReader`:

1. `u32` magic, 0x707365 (`esp\0`).
2. `u32` version, equal to `DATA_VERSION`, 12.
3. A `u32` count and that many `Info` records, each read by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`.
4. A `u32` count and that many `List` records, each read by `List::load`, into `mpArrayList` and `mArrayListNum`.

`rEditStageParam::save` (0x661c70, a recorded body) writes the same, with `Info::save` and `List::save`.

## Sample values

`nativePC/rom/character_edit_select/scr/ce/edit_stage.esp` (1,171 bytes): 5 records in the extractor's `ArrayInfo` list. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `EpvIndexAlways` | 0 | 0 | 0 | 0 | 0 |
| `EpvIndexDay` | 1 | 1 | 1 | 1 | 1 |
| `EpvIndexNight` | 2 | 2 | 2 | 2 | 2 |
| `FilterSdl` | "scr\ce\ce000\sdl\ce000_f00" | "scr\ce\ce002\sdl\ce002_f00" | "scr\ce\ce003\sdl\ce003_f00" | "scr\ce\ce001\sdl\ce001_f00" | "scr\ce\ce004\sdl\ce004_f00" |
| `Flag` | 0 | 1 | 1 | 0 | 0 |
| `LightSdl` | "scr\ce\ce000\sdl\ce000_l00" | "scr\ce\ce002\sdl\ce002_l00" | "scr\ce\ce003\sdl\ce003_l00" | "scr\ce\ce001\sdl\ce001_l01" | "scr\ce\ce004\sdl\ce004_l00" |
| `ModelSdl` | "scr\lb\lb001\sdl\lb001_m00" | "scr\ce\ce002\sdl\ce002_m00" | "scr\ce\ce003\sdl\ce003_m00" | "scr\rm\rm000\sdl\rm000_m01" | "scr\ce\ce004\sdl\ce004_m00" |
| `OmListSdl` | "scr\ce\ce000\sdl\ce000_o00" | "scr\ce\ce002\sdl\ce002_o00" | "scr\ce\ce003\sdl\ce003_o00" | "" | "scr\ce\ce004\sdl\ce004_o00" |

The first 8 of 17 members.

## Data model

<!-- data-model:generated begin -->
The classes `rEditStageParam` holds its data in, from the DWARF layout records: 9 types with 22 fields, 7 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rEditStageParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEditStageParam::Info` |  | `MtObject` | 17 |
| `rEditStageParam::Info::MyDTI` |  | `MtDTI` | 0 |
| `rEditStageParam::Info::WeatherData` |  | `MtObject` | 3 |
| `rEditStageParam::Info::WeatherData::MyDTI` |  | `MtDTI` | 0 |
| `rEditStageParam::List` |  | `MtObject` | 1 |
| `rEditStageParam::List::MyDTI` |  | `MtDTI` | 0 |
| `rEditStageParam::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rEditStageParam`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayInfo` | `rEditStageParam::Info*` |  |  |
| 0x78 | `mArrayInfoNum` | `u32` |  |  |
| 0x80 | `mpArrayList` | `rEditStageParam::List*` |  |  |
| 0x88 | `mArrayListNum` | `u32` |  |  |

### Nested types

#### `rEditStageParam::Info`

A class of 512 bytes (0x200); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModelSdl` | `MT_CHAR[64]` |  |  |
| 0x48 | `mFilterSdl` | `MT_CHAR[64]` |  |  |
| 0x88 | `mLightSdl` | `MT_CHAR[64]` |  |  |
| 0xc8 | `mOmListSdl` | `MT_CHAR[64]` |  |  |
| 0x108 | `mReverb` | `u32` |  |  |
| 0x110 | `mPlPos` | `MtVector3` | 16 |  |
| 0x120 | `mPlRotY` | `f32` |  |  |
| 0x124 | `mWeatherStageInfo` | `MT_CHAR[64]` |  |  |
| 0x164 | `mWeatherParamInfo` | `MT_CHAR[64]` |  |  |
| 0x1a8 | `mWeatherData` | `rEditStageParam::Info::WeatherData[2]` | 48 |  |
| 0x1d8 | `mpSkyWep` | `cResPathEx` | 8 |  |
| 0x1e0 | `mpRoomWep` | `cResPathEx` | 8 |  |
| 0x1e8 | `mpEpv` | `cResPathEx` | 8 |  |
| 0x1f0 | `mEpvIndexAlways` | `s32` |  |  |
| 0x1f4 | `mEpvIndexDay` | `s32` |  |  |
| 0x1f8 | `mEpvIndexNight` | `s32` |  |  |
| 0x1fc | `mFlag` | `u32` |  |  |

#### `rEditStageParam::Info::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEditStageParam::Info::WeatherData`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWeatherID` | `u32` |  |  |
| 0xc | `mHour` | `u32` |  |  |
| 0x10 | `mMinite` | `u32` |  |  |

#### `rEditStageParam::Info::WeatherData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEditStageParam::List`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mListTbl` | `s8[8]` |  |  |

#### `rEditStageParam::List::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEditStageParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cResPathBase` | 1 | 8 | [`cResPathBase`](../../data-classes/stage-and-map/cResPathBase.md) |
| `cResPathEx` | 0 | 8 | [`cResPathEx`](../../data-classes/stage-and-map/cResPathEx.md) |

### Readers

- `rStageJoint::Info::hasInfo` (`shared/rStageJoint.cpp`)
- `uCharacterEditBase::isStageChangeTime` (`shared/uCharacterEdit.cpp`)
- `uCharacterEditBase::moveLoadArc` (`shared/uCharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-editstageparam.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rScheduler](../event-and-camera/rScheduler.md) | 19 paths in its 1 file |
| names | [rWeatherParamInfoTbl](rWeatherParamInfoTbl.md) | 5 paths |
| names | [rWeatherStageInfo](rWeatherStageInfo.md) | 5 paths |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/scr/ce/edit_stage.esp` | 1,171 | `character_edit_select/scr/ce` |
| `character_edit_select.arc:scr\ce\edit_stage` | 384 packed, 1,171 unpacked | `nativePC/rom` |
