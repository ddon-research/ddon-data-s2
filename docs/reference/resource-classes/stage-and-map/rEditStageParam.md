---
status: reconstructed
---

# rEditStageParam

The settings of the character editor's [stage](../../glossary.md#stage): weather and time of day per entry, and the schedulers and weather tables the stage uses *([inferred](../../glossary.md#inferred) from the member names `mWeatherID`, `mHour`, `mMinite` and from the paths in its file)*.

## At a glance

| | |
| --- | --- |
| Extension | `.esp` |
| Version | `DATA_VERSION` 12 (`u32` at 0x4, after the magic `esp\0`) |
| [DTI](../../glossary.md#dti) id | `0x20ba8e3c` |
| [Base chain](../../glossary.md#base-chain) | `rEditStageParam : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEditStageParam.h`](/recompilation/src/DD_ONLINE/prog/rEditStageParam.h) |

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

`rEditStageParam::load` (0x6618e0, a [harness-verified body](../../glossary.md#harness-verified)) reads through an `MtDataReader`:

1. `u32` magic, 0x707365 (`esp\0`).
2. `u32` version, equal to `DATA_VERSION`, 12.
3. A `u32` count and that many `Info` records, each read by `Info::load`, into `mpArrayInfo` and `mArrayInfoNum`.
4. A `u32` count and that many `List` records, each read by `List::load`, into `mpArrayList` and `mArrayListNum`.

`rEditStageParam::save` (0x661c70, a recorded body) writes the same, with `Info::save` and `List::save`.

## Sample values

`nativePC/rom/character_edit_select/scr/ce/edit_stage.esp` (1,171 bytes): 5 records in the extractor's `ArrayInfo` list. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

The edit stage parameter holds stage set-ups for a development tool: schedulers, a player position, a sky and two weathers with the hour to show them at. One file in the client *(inferred: the name `Edit` and the editor colours)*.

<!-- data-model:generated begin -->
The classes `rEditStageParam` holds its data in: 9 types with 22 fields; of the types, its own code names 7 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEditStageParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEditStageParam::Info` | One stage set-up for the editor: its schedulers, player position and weather. | `MtObject` | 17 |
| `rEditStageParam::Info::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rEditStageParam::Info::WeatherData` | A weather and the time of day to show it at. | `MtObject` | 3 |
| `rEditStageParam::Info::WeatherData::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rEditStageParam::List` | A list of up to eight `Info` indices. | `MtObject` | 1 |
| `rEditStageParam::List::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |
| `rEditStageParam::MyDTI` | No file data: the class's run-time type descriptor (`MtDTI`), which creates and names its instances. | `MtDTI` | 0 |

### Fields of `rEditStageParam`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpArrayInfo` | `rEditStageParam::Info*` |  | The set-ups. |
| 0x78 | `mArrayInfoNum` | `u32` |  | Their count. |
| 0x80 | `mpArrayList` | `rEditStageParam::List*` |  | The lists. |
| 0x88 | `mArrayListNum` | `u32` |  | Their count. |

### Nested types

#### `rEditStageParam::Info`

A class of 512 bytes (0x200); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mModelSdl` | `MT_CHAR[64]` |  | The model scheduler path. |
| 0x48 | `mFilterSdl` | `MT_CHAR[64]` |  | The filter scheduler path. |
| 0x88 | `mLightSdl` | `MT_CHAR[64]` |  | The light scheduler path. |
| 0xc8 | `mOmListSdl` | `MT_CHAR[64]` |  | The object list scheduler path *(inferred: `Om`)*. |
| 0x108 | `mReverb` | `u32` |  | The sound reverb setting *(inferred: the name)*. |
| 0x110 | `mPlPos` | `MtVector3` | 16 | The player's start position *(inferred: `Pl`)*. |
| 0x120 | `mPlRotY` | `f32` |  | The player's facing *(inferred: the name)*. |
| 0x124 | `mWeatherStageInfo` | `MT_CHAR[64]` |  | The sky set-up's path (`rWeatherStageInfo`). |
| 0x164 | `mWeatherParamInfo` | `MT_CHAR[64]` |  | The weather parameters' path (`rWeatherParamInfoTbl`). |
| 0x1a8 | `mWeatherData` | `rEditStageParam::Info::WeatherData[2]` | 48 | Two weathers with their times. |
| 0x1d8 | `mpSkyWep` | `cResPathEx` | 8 | The sky's weather effect. |
| 0x1e0 | `mpRoomWep` | `cResPathEx` | 8 | The room's weather effect. |
| 0x1e8 | `mpEpv` | `cResPathEx` | 8 | The effect provider. |
| 0x1f0 | `mEpvIndexAlways` | `s32` |  | Its entry played always. |
| 0x1f4 | `mEpvIndexDay` | `s32` |  | Its entry by day. |
| 0x1f8 | `mEpvIndexNight` | `s32` |  | Its entry by night. |
| 0x1fc | `mFlag` | `u32` |  | The set-up's flags *(inferred: the name)*. |

#### `rEditStageParam::Info::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEditStageParam::Info::WeatherData`

A class of 24 bytes (0x18); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWeatherID` | `u32` |  | The weather, as `cWeatherParamInfo::mWeatherID` (1 to 3). |
| 0xc | `mHour` | `u32` |  | The hour. |
| 0x10 | `mMinite` | `u32` |  | The minute (the source's spelling). |

#### `rEditStageParam::Info::WeatherData::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEditStageParam::List`

A class of 16 bytes (0x10); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mListTbl` | `s8[8]` |  | Eight `Info` indices, -1 for none *(inferred: the name)*. |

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

- `rStageJoint::Info::hasInfo` (`recompilation/src/DD_ONLINE/prog/rStageJoint.cpp`)
- `uCharacterEdit::changeSCR` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEditBase::isStageChangeTime` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterEditBase::moveLoadArc` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 1 record in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/scr/ce/*.esp` | 1 | 1 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `ArrayInfo[].EpvIndexAlways` |  | 5 | 1 | `0` | `0` | `0` (5) |
| `ArrayInfo[].EpvIndexDay` |  | 5 | 1 | `1` | `1` | `1` (5) |
| `ArrayInfo[].EpvIndexNight` |  | 5 | 1 | `2` | `2` | `2` (5) |
| `ArrayInfo[].FilterSdl` |  | 5 | 5 |  |  | `"scr\ce\ce000\sdl\ce000_f00"` (1), `"scr\ce\ce001\sdl\ce001_f00"` (1), `"scr\ce\ce002\sdl\ce002_f00"` (1) |
| `ArrayInfo[].Flag` |  | 5 | 2 | `0` | `1` | `0` (3), `1` (2) |
| `ArrayInfo[].LightSdl` |  | 5 | 5 |  |  | `"scr\ce\ce000\sdl\ce000_l00"` (1), `"scr\ce\ce001\sdl\ce001_l01"` (1), `"scr\ce\ce002\sdl\ce002_l00"` (1) |
| `ArrayInfo[].ModelSdl` |  | 5 | 5 |  |  | `"scr\ce\ce002\sdl\ce002_m00"` (1), `"scr\ce\ce003\sdl\ce003_m00"` (1), `"scr\ce\ce004\sdl\ce004_m00"` (1) |
| `ArrayInfo[].OmListSdl` |  | 5 | 5 |  |  | `""` (1), `"scr\ce\ce000\sdl\ce000_o00"` (1), `"scr\ce\ce002\sdl\ce002_o00"` (1) |
| `ArrayInfo[].PlPos.X` |  | 5 | 5 | `-221870.22` | `1300.0` | `-101881.0` (1), `-221870.22` (1), `-614.6693` (1) |
| `ArrayInfo[].PlPos.Y` |  | 5 | 5 | `0.0` | `9165.0` | `0.0` (1), `288.0` (1), `2900.0` (1) |
| `ArrayInfo[].PlPos.Z` |  | 5 | 5 | `-80926.945` | `30799.666` | `-80926.945` (1), `-8290.496` (1), `30799.666` (1) |
| `ArrayInfo[].PlRotY` |  | 5 | 5 | `-40.0` | `92.0` | `-40.0` (1), `0.0` (1), `25.0` (1) |
| `ArrayInfo[].ResPathExEpv` |  | 5 | 5 | `1304103946724502251` | `1304103949532302734` | `1304103946724502251` (1), `1304103946948134149` (1), `1304103948950819410` (1) |
| `ArrayInfo[].ResPathExRoomWep` |  | 5 | 1 | `0` | `0` | `0` (5) |
| `ArrayInfo[].ResPathExSkyWep` |  | 5 | 3 | `0` | `4723962141030042771` | `0` (2), `4723962141030042771` (2), `4723962139443845824` (1) |
| `ArrayInfo[].Reverb` |  | 5 | 4 | `1101` | `1104` | `1101` (2), `1102` (1), `1103` (1) |
| `ArrayInfo[].WeatherData[].Hour` |  | 10 | 5 | `0` | `20` | `12` (5), `20` (2), `0` (1) |
| `ArrayInfo[].WeatherData[].Minute` |  | 10 | 3 | `0` | `30` | `0` (8), `15` (1), `30` (1) |
| `ArrayInfo[].WeatherData[].WeatherID` |  | 10 | 1 | `1` | `1` | `1` (10) |
| `ArrayInfo[].WeatherParamInfo` |  | 5 | 1 |  |  | `"scr\sky\w_param_def"` (5) |
| `ArrayInfo[].WeatherStageInfo` |  | 5 | 3 |  |  | `"scr\sky\w_st_ce_def"` (2), `"scr\sky\w_st_no_sky"` (2), `"scr\sky\w_st_def"` (1) |
| `ArrayList[].ListTbl` |  | 3 | 3 |  |  | `[0, 1, 2, 3, -1, -1, …]` (1), `[3, 0, 1, 2, -1, -1, …]` (1), `[4, 0, 1, 2, 3, -1, …]` (1) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `EditStageParam` | 1 |
| `EditStageParamInfo` | 5 |
| `EditStageParamInfoWeatherData` | 10 |
| `EditStageParamList` | 3 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_select/scr/ce/edit_stage.esp`.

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

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/scr/ce/edit_stage.esp.json`](/client/02030004-v2/character_edit_select/scr/ce/edit_stage.esp.json).
