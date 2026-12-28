---
status: reconstructed
---

# rScheduler

A timeline: tracks of key frames that drive objects, properties and resources over time, used for cut scenes, [stage](../../glossary.md#stage) animation, sky models and screen fades *(from the load's track types; the uses are [inferred](../../glossary.md#inferred) from the files' folders `event`, `stage/.../sdl`, `scr/sky` and `fade`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sdl` |
| Version | `DATA_VERSION` 22 (`u16` at 0x4, after the magic `SDL\0`) |
| [DTI](../../glossary.md#dti) id | `0x4c0db839` |
| [Base chain](../../glossary.md#base-chain) | `rScheduler : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | [`recompilation/src/XFramework/rScheduler.h`](/recompilation/src/XFramework/rScheduler.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit scheduler offsets, `pc32`) |
| Files | 2,476 loose files; 2,476 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 2,476 of 2,476 files |
| Save | derived 2,476 of 2,476 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rScheduler::load` (0x11dee90, a [recorded body](../../glossary.md#recorded-body)) reads the file into one block and relocates it:

1. It frees the previous `mpHeader`, allocates `getLength()` bytes and reads the stream into them.
2. `magic` must be 0x4c4453 (`SDL\0`) and `version` `DATA_VERSION`; otherwise the block is freed and the load fails.
3. `meta_data`, an offset, becomes a pointer; it holds the strings and the resource references.
4. For each of `track_num` `TRACK` records, by `track_type`:
    - `TYPE_ROOT` and `TYPE_OBJECT`: `track_name` is relocated into `meta_data`;
    - `TYPE_UNIT` and `TYPE_SYSTEM`: `track_name` too, and `pdti` is looked up from `dti_id` with `MtDTI::from`;
    - the value tracks (`TYPE_INT`, `INT64`, `VECTOR`, `FLOAT`, `FLOAT64`, `BOOL`, `REF`, `RESOURCE`, `STRING`, `EVENT`, `MATRIX`): `prop_name` into `meta_data`, and `key_frame` and `key_value` into the block.
5. A `TYPE_RESOURCE` track's `key_num` values each point at a `u32` DTI id followed by a path; each becomes a resource created through `sResource::create` (`MODE_BLOCKING`), or 0 when the DTI is unknown. A `TYPE_STRING` track's values become pointers into `meta_data`.

There is no own save; the [round trip](../../glossary.md#round-trip) goes through a derived save that writes the block back with every pointer turned into its offset.

## Sample values

`nativePC/rom/base/fade/fade_in.sdl` (680 bytes): 11 records in the extractor's `Tracks` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `Dtiid` | 0 | 346344521 | 0 | 0 | 0 |
| `KeyNum` | 0 | 0 | 2 | 1 | 1 |
| `ParentIndex` | 0 | 26 | 1 | 1 | 1 |
| `PropType` | 0 | 0 | 21 | 3 | 6 |
| `PropTypeName` | "TYPE_UNDEFINED" | "TYPE_UNDEFINED" | "TYPE_VECTOR4" | "TYPE_BOOL" | "TYPE_U32" |
| `TrackType` | 1 | 2 | 8 | 11 | 6 |
| `TrackTypeName` | "TYPE_ROOT" | "TYPE_UNIT" | "TYPE_VECTOR" | "TYPE_BOOL" | "TYPE_INT" |
| `UnitGroup` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 12 members.

## Data model

A scheduler is a timeline. Its file is one block that the load relocates in place: a header with the length in frames, then tracks, each a key-frame curve of one typed value (an integer, a float, a vector, a matrix, a string, a resource and more) that drives a property of a unit, a system or an object over time. Root and object tracks group the others, so a timeline nests as unit, then its properties, then their keys; the strings and resource paths sit in one `meta_data` area. Resource tracks make the load create what the timeline plays: over the 2,476 files it creates 7,633 textures, 5,868 effect animations, 5,329 models, 922 effect lists, 454 motion lists, 331 sound stream requests and more, and 37 files create a camera list ([rCameraList](rCameraList.md)). Events play schedulers as their cut scenes ([Events, cutscenes and the scenario](../../../explanation/features/events.md)); stages use them for their sky, light and animated scenery ([Weather and time](../../../explanation/features/weather.md)).

<!-- data-model:generated begin -->
The classes `rScheduler` holds its data in: 4 types with 28 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rScheduler.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rScheduler::KEY` | One key frame of a track: its frame and how the value is reached from the key before (held, offset, triggered, linear or Hermite). |  | 2 |
| `rScheduler::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rScheduler::TRACK` | One track of the timeline: a unit, system, object or a typed property of one, with its key frames and their values. |  | 16 |

### Fields of `rScheduler`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rScheduler::HEADER*` |  | The whole file as one block, read and relocated in place by `load`: the header, its tracks, the key arrays and the strings. |

### Nested types

#### `rScheduler::HEADER`

A struct of 80 bytes (0x50); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The file's magic, 0x4c4453 (`SDL\0`); `load` fails on any other. |
| 0x4 | `version` | `u16` |  | The format version, which must equal `DATA_VERSION`. |
| 0x6 | `track_num` | `u16` |  | The number of `TRACK` records that follow the header. |
| 0x8 | `crc` | `u32` |  | A checksum of the timeline's content, not checked by `load`. *(inferred: the name)* |
| 0xc, bit 0 | `frame_max` | `u32 : 24` | 24 bits | The timeline's length in frames, the low 24 bits of the word. *(inferred: the name)* |
| 0xc, bit 24 | `floor_frame` | `u32 : 1` | 1 bits | One bit: whether the playing frame is rounded down to whole frames. *(inferred: the name)* |
| 0xc, bit 25 | `reserved` | `u32 : 7` | 7 bits | The word's last 7 bits, unused. |
| 0x10 | `base_track` | `u32` |  | The index of the track the others hang under. *(inferred: the name)* |
| 0x18 | `meta_data` | `u8*` |  | An offset into the block that `load` turns into a pointer: the track and property names, the string values and the resource references (a DTI id and a path each). |
| 0x20 | `track` | `rScheduler::TRACK[1]` | 48 | The first of the `track_num` `TRACK` records, which follow one another. |

#### `rScheduler::KEY`

A struct of 4 bytes (0x4); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `frame` | `u32 : 24` | 24 bits | The key's frame on the timeline, the low 24 bits of the key word. *(inferred: the name)* |
| 0x0, bit 24 | `mode` | `u32 : 8` | 8 bits | The key's interpolation, the word's top 8 bits, a `rScheduler::KEY::MODE` (constant, offset, trigger, linear, float offset, Hermite). |

#### `rScheduler::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rScheduler::TRACK`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `track_type` | `u32 : 8` | 8 bits | The track's kind, a `rScheduler::TRACK::TYPE` in the word's low 8 bits; `load` treats root and object tracks, unit and system tracks and value tracks differently. |
| 0x0, bit 8 | `prop_type` | `u32 : 8` | 8 bits | The type of the property a value track drives, 8 bits. *(inferred: the name)* |
| 0x0, bit 16 | `key_num` | `u32 : 16` | 16 bits | The number of key frames of the track, 16 bits; for a resource track the number of resources `load` creates. |
| 0x4 | `(anonymous)` | `rScheduler::TRACK::anonymous_type` |  | A union: the fields after it at the same offset are alternative readings of the same bytes, chosen by the track's kind. |
| 0x4 | `parent_index` | `u32` |  | The index of the track this one belongs to, so that property tracks hang under their unit's track. *(inferred: the name)* |
| 0x4 | `move_line` | `s32` |  | The movement line the unit follows, in the other reading of the word. *(inferred: the name)* |
| 0x8 | `(anonymous)` | `rScheduler::TRACK::anonymous_type` |  | A union: the fields after it at the same offset are alternative readings of the same bytes, chosen by the track's kind. |
| 0x8 | `prop_name` | `MT_CTSTR` |  | The name of the property a value track drives, in `meta_data`. |
| 0x8 | `track_name` | `MT_CTSTR` |  | The name of a root, object, unit or system track, in `meta_data`. |
| 0x10 | `(anonymous)` | `rScheduler::TRACK::anonymous_type` |  | A union: the fields after it at the same offset are alternative readings of the same bytes, chosen by the track's kind. |
| 0x10 | `prop_index` | `u32` |  | The index of the driven property in its object's property list. *(inferred: the name)* |
| 0x10 | `dti_id` | `u32` |  | The class id of a unit or system track's object, which `load` turns into `pdti` with `MtDTI::from`. |
| 0x10 | `pdti` | `const MtDTI*` |  | The class record found from `dti_id`. |
| 0x18 | `unit_group` | `u64` |  | The unit group the track's unit is looked up in. *(inferred: the name)* |
| 0x20 | `key_frame` | `rScheduler::KEY*` |  | The track's `key_num` `KEY` records, relocated into the block by `load`. |
| 0x28 | `key_value` | `u8*` |  | The track's values, one per key, of the track's type; relocated by `load`, and for a resource track each turned into a created resource, for a string track into a pointer into `meta_data`. |

### Enums

#### `rScheduler::KEY::MODE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MODE_CONSTANT` | 0 |  |
| `MODE_OFFSET` | 1 |  |
| `MODE_TRIGGER` | 2 |  |
| `MODE_LINEAR` | 3 |  |
| `MODE_OFFSET_F` | 4 |  |
| `MODE_HERMITE` | 5 |  |

#### `rScheduler::TRACK::TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_UNKNOWN` | 0 |  |
| `TYPE_ROOT` | 1 |  |
| `TYPE_UNIT` | 2 |  |
| `TYPE_SYSTEM` | 3 |  |
| `TYPE_SCHEDULER` | 4 |  |
| `TYPE_OBJECT` | 5 |  |
| `TYPE_INT` | 6 |  |
| `TYPE_INT64` | 7 |  |
| `TYPE_VECTOR` | 8 |  |
| `TYPE_FLOAT` | 9 |  |
| `TYPE_FLOAT64` | 10 |  |
| `TYPE_BOOL` | 11 |  |
| `TYPE_REF` | 12 |  |
| `TYPE_RESOURCE` | 13 |  |
| `TYPE_STRING` | 14 |  |
| `TYPE_EVENT` | 15 |  |
| `TYPE_MATRIX` | 16 |  |

### Readers

- `aTitle::init` (`recompilation/src/DD_ONLINE/prog/aTitle.cpp`)
- `cOpeningMovie::initMovie` (`recompilation/src/DD_ONLINE/prog/cOpeningMovie.cpp`)
- `rStageInfo::setFltScheduler` (`recompilation/src/DD_ONLINE/prog/rStageInfo.cpp`)
- `rStageInfo::setScrScheduler` (`recompilation/src/DD_ONLINE/prog/rStageInfo.cpp`)
- `rWeatherStageInfo::load` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `sEventManager::loadResource` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::loadResourceFSM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sGUIExt::cMap::getMapFilePath` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rScheduler`, which the export leaves out
- `uFade::createScheduler` (`recompilation/src/DD_ONLINE/prog/uFade.cpp`)
- `uGUIGaugeEnemyBoss::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIGaugeEnemyBoss.cpp`)
- `uScheduler::getMarker` (`recompilation/src/XFramework/uScheduler.cpp`)
- `uScheduler::getMarkerFrame` (`recompilation/src/XFramework/uScheduler.cpp`)
- `uScheduler::getUnitIndex` (`recompilation/src/XFramework/uScheduler.cpp`)
- `uScheduler::mapping` (`recompilation/src/XFramework/uScheduler.cpp`)
- `uScheduler::setData` (`recompilation/src/XFramework/uScheduler.cpp`)
- `uScheduler::setMarker` (`recompilation/src/XFramework/uScheduler.cpp`)
- `uScheduler::setMarkerFrame` (`recompilation/src/XFramework/uScheduler.cpp`)
- `uStageJointMdl::loadResource` (`recompilation/src/DD_ONLINE/prog/uStageJoint.cpp`)
- `uStagePartsCtrl::uStageCustomCtrlSetup` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)
- `uStagePartsMdl::loadResource` (`recompilation/src/DD_ONLINE/prog/uStageParts.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 277,495 records in 2,476 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2,476 | 277,495 | 1 | 22 | 3,317 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/event/st#/st#ev#/event/st#/ev#/sdl/*.sdl` | 368 | 7,339 |
| `nativePC/rom/stage/pd#/pd#_ver#_#/scr/pd/pd#/sdl/*.sdl` | 367 | 65,071 |
| `nativePC/rom/stage/st#/st#/scr/rm/rm#/sdl/*.sdl` | 308 | 74,303 |
| `nativePC/rom/stage/st#/st#/effect/sdl/li/*.sdl` | 293 | 4,102 |
| `nativePC/rom/stage/st#/st#/effect/sdl/la/*.sdl` | 290 | 1,160 |
| `nativePC/rom/stage/st#/st#/scr/pd/pd#/sdl/*.sdl` | 288 | 19,287 |
| `nativePC/rom/stage/pd#/pd#_#/scr/pd/pd#/sdl/*.sdl` | 204 | 29,736 |
| `nativePC/rom/event/st#/st#ev#/event/st#/ev#/*.sdl` | 170 | 29,337 |
| `nativePC/rom/stage/st#/st#/scr/sky/*.sdl` | 60 | 7,620 |
| `nativePC/rom/stage/st#/st#_#/scr/fd/sdl/*.sdl` | 41 | 11,563 |

And 18 patterns more.

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `Dtiid` |  | 277,495 | 105 | `0` | `2110580646` | `0` (255,024), `460849085` (6,402), `517287601` (2,628) |
| `KeyNum` |  | 277,495 | 70 | `0` | `107` | `1` (242,953), `0` (26,978), `2` (1,105) |
| `ParentIndex` |  | 277,495 | 1,724 | `0` | `3311` | `1` (18,265), `23` (12,522), `17` (7,585) |
| `PropType` |  | 277,495 | 19 | `0` | `128` | `12` (100,623), `6` (60,379), `20` (35,146) |
| `PropTypeName` |  | 277,495 | 19 |  |  | `"TYPE_F32"` (100,623), `"TYPE_U32"` (60,379), `"TYPE_VECTOR3"` (35,146) |
| `TrackType` |  | 277,495 | 13 | `1` | `16` | `9` (100,623), `6` (69,503), `8` (35,353) |
| `TrackTypeName` |  | 277,495 | 13 |  |  | `"TYPE_FLOAT"` (100,623), `"TYPE_INT"` (69,503), `"TYPE_VECTOR"` (35,353) |
| `UnitGroup` |  | 277,495 | 3 | `0` | `32` | `0` (277,217), `4` (207), `32` (71) |
| `ResourceName` |  | 22,471 | 104 |  |  | `"uBlinkPointLight"` (6,402), `"uScrBaseModel"` (2,628), `"uPointShadowExt"` (2,395) |
| `TrackName` |  | 274,739 | 3,420 |  |  | `"mGroup"` (11,005), `"mColor"` (10,479), `"mPos"` (9,293) |
| `KeyFrame[].Frame` |  | 353,458 | 2,378 | `0` | `7712` | `0` (250,510), `1495` (512), `360` (492) |
| `KeyFrame[].Mode` |  | 353,458 | 5 | `0` | `5` | `0` (205,449), `3` (134,865), `1` (10,352) |
| `KeyFrame[].ModeType` |  | 353,458 | 5 |  |  | `"MODE_CONSTANT"` (205,449), `"MODE_LINEAR"` (134,865), `"MODE_OFFSET"` (10,352) |
| `KeyValue[].W` |  | 471 | 5 | `0.0` | `1.0` | `0.0` (280), `1.0` (117), `0.75` (71) |
| `KeyValue[].X` |  | 59,756 | over 10,000 | `-282681.6` | `114052.234` | `0.0` (11,790), `3.0` (2,515), `6.509271` (2,052) |
| `KeyValue[].Y` |  | 59,756 | over 10,000 | `-41963.06` | `92666.0` | `0.0` (11,060), `1.0` (3,033), `3.173921` (2,052) |
| `KeyValue[].Z` |  | 58,902 | over 10,000 | `-360976.0` | `195424.94` | `0.0` (11,817), `1.0` (2,145), `1.041484` (2,052) |
| `KeyValue` |  | 214,180 | 4,727 |  |  | `[true]` (23,467), `[1.0]` (21,978), `[0.0]` (20,778) |
| `KeyValue[].M1.W` |  | 154 | 2 | `-431602080.0` | `0.0` | `0.0` (139), `-431602080.0` (15) |
| `KeyValue[].M1.X` |  | 154 | 21 | `-431602080.0` | `1.058699` | `1.0` (110), `-431602080.0` (15), `-0.482686` (3) |
| `KeyValue[].M1.Y` |  | 154 | 19 | `-431602080.0` | `0.410013` | `0.0` (111), `-431602080.0` (15), `-0.111328` (3) |
| `KeyValue[].M1.Z` |  | 154 | 19 | `-431602080.0` | `1.050054` | `0.0` (111), `-431602080.0` (15), `-0.112256` (3) |
| `KeyValue[].M2.W` |  | 154 | 2 | `-431602080.0` | `0.0` | `0.0` (139), `-431602080.0` (15) |
| `KeyValue[].M2.X` |  | 154 | 19 | `-431602080.0` | `0.609056` | `0.0` (111), `-431602080.0` (15), `-0.381691` (3) |
| `KeyValue[].M2.Y` |  | 154 | 21 | `-431602080.0` | `1.027126` | `1.0` (109), `-431602080.0` (15), `0.387065` (3) |
| `KeyValue[].M2.Z` |  | 154 | 19 | `-431602080.0` | `0.879655` | `0.0` (111), `-431602080.0` (15), `-0.001115` (3) |
| `KeyValue[].M3.W` |  | 154 | 2 | `-431602080.0` | `0.0` | `0.0` (139), `-431602080.0` (15) |
| `KeyValue[].M3.X` |  | 154 | 19 | `-431602080.0` | `0.966869` | `0.0` (111), `-431602080.0` (15), `-0.187147` (3) |
| `KeyValue[].M3.Y` |  | 154 | 20 | `-431602080.0` | `0.958017` | `0.0` (109), `-431602080.0` (15), `-0.400577` (3) |
| `KeyValue[].M3.Z` |  | 154 | 21 | `-431602080.0` | `1.0` | `1.0` (109), `-431602080.0` (15), `-0.483726` (3) |
| `KeyValue[].M4.W` |  | 154 | 2 | `-431602080.0` | `1.0` | `1.0` (139), `-431602080.0` (15) |
| `KeyValue[].M4.X` |  | 154 | 30 | `-431602080.0` | `1143.1676` | `0.0` (101), `-431602080.0` (15), `-1395.0265` (3) |
| `KeyValue[].M4.Y` |  | 154 | 27 | `-431602080.0` | `9348.3` | `0.0` (101), `-431602080.0` (15), `-4296.4175` (3) |
| `KeyValue[].M4.Z` |  | 154 | 30 | `-431602080.0` | `10299.747` | `0.0` (101), `-431602080.0` (15), `-66.89649` (3) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `SchedulerKey` | 353,458 |
| `SchedulerTrack` | 277,495 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/fade/fade_in.sdl`.

<!-- data-model:statistics end -->

## References

rScheduler has 29 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

The resources a scheduler creates are whatever its resource tracks name; these are the ones the harness loaded and the files' paths name.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rModel](../model-and-mesh/rModel.md), [rMaterial](../texture-and-material/rMaterial.md), [rTexture](../texture-and-material/rTexture.md), [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md) | inner resources ([rModel](../model-and-mesh/rModel.md) 3,007 loads, [rTexture](../texture-and-material/rTexture.md) 1,212); paths and DTI ids in its files |
| loads | [rMotionList](../animation-and-motion/rMotionList.md) | inner resource (429 loads); 26 paths and 10 DTI ids |
| loads | [rEffectList](../effect/rEffectList.md), [rEffectAnim](../effect/rEffectAnim.md), [rEffect2D](../effect/rEffect2D.md) | inner resources (715, 318 and 3 loads); 10 DTI ids of [rEffectList](../effect/rEffectList.md) |
| loads | [rSoundStreamRequest](../sound/rSoundStreamRequest.md) | inner resource (147 loads); 6 paths |
| loads | [rSoundStreamSourcePackage](../sound/rSoundStreamSourcePackage.md) | inner resource (146 [placeholders](../../glossary.md#placeholder): no file in the corpus) |
| loads | [rCameraList](rCameraList.md), [rVibration](../effect/rVibration.md), [rGrassWind](../effect/rGrassWind.md) | inner resources (37, 33 and 7 loads); paths |
| loads | [rGrass](../stage-and-map/rGrass.md), [rCharacterEdit](../game-data-other/rCharacterEdit.md), [rNpcEditData](../game-data-other/rNpcEditData.md), [rDDOModelMontageEm](../model-and-mesh/rDDOModelMontageEm.md), [rSwingModel](../model-and-mesh/rSwingModel.md), [rGUI](../gui-and-text/rGUI.md), [rGUIMessage](../gui-and-text/rGUIMessage.md) | inner resources |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprModel` at 0x78; inner resource (992 loads); 77 paths in 24 of 24 sampled `.sti` |
| held by | [rWeatherStageInfo](../stage-and-map/rWeatherStageInfo.md) | member `mpModelScheduler` at 0x80; created in its load (0x715d10); 64 loads |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md), [rStageJoint](../stage-and-map/rStageJoint.md), [rStageCustomParts](../stage-and-map/rStageCustomParts.md), [rEditStageParam](../stage-and-map/rEditStageParam.md) | 1,274, 56, 45 and 19 paths |
| named by | [rEventParam](rEventParam.md) | 47 paths |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 130 and 617 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `base.arc` and `fade.arc` |

## Layout differences

The offsets in the PC file's header, tracks and key values are 4 bytes; the PS4 reads them as 8-byte `uintptr`. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

The records that hold these slots differ in size between the two layouts; the PS4 sizes are [DWARF](../../glossary.md#dwarf)'s:

| Record | PC | PS4 |
| --- | --- | --- |
| `HEADER` | 24 bytes (0x18) | 32 bytes (0x20) |
| `TRACK` | 32 bytes (0x20) | 48 bytes (0x30) |

`HEADER`'s sizes are its fields before `track`, the first `TRACK`, which DWARF counts inside it.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/fade/fade_in.sdl` | 680 | `base/fade` |
| `nativePC/rom/stage/pd002/pd002_ver2_13/scr/pd/pd002/sdl/pd002_m00.sdl` | 17,663 | `stage/pd002/pd002_ver2_13/scr/pd/pd002/sdl` |
| `nativePC/rom/stage/st0424/st0424/scr/sky/st_model_sdl.sdl` | 7,635 | `stage/st0424/st0424/scr/sky` |

**See also:** how the game uses this class in [Weather and time](../../../explanation/features/weather.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/fade/fade_in.sdl.json`](/client/02030004-v2/base/fade/fade_in.sdl.json).
