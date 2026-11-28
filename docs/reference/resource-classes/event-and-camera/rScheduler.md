---
status: reconstructed
---

# rScheduler

A timeline: tracks of key frames that drive objects, properties and resources over time, used for cut scenes, stage animation, sky models and screen fades *(from the load's track types; the uses are inferred from the files' folders `event`, `stage/.../sdl`, `scr/sky` and `fade`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sdl` |
| Version | `DATA_VERSION` 22 (`u16` at 0x4, after the magic `SDL\0`) |
| DTI id | `0x4c0db839` |
| Base chain | `rScheduler : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | `recompilation/src/XFramework/rScheduler.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit scheduler offsets, `pc32`) |
| Files | 2,476 loose files; 2,476 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 2,476 of 2,476 files |
| Save | derived 2,476 of 2,476 (a written derived save) |
| Status | whole |

## Inner workings

`rScheduler::load` (0x11dee90, a recorded body) reads the file into one block and relocates it:

1. It frees the previous `mpHeader`, allocates `getLength()` bytes and reads the stream into them.
2. `magic` must be 0x4c4453 (`SDL\0`) and `version` `DATA_VERSION`; otherwise the block is freed and the load fails.
3. `meta_data`, an offset, becomes a pointer; it holds the strings and the resource references.
4. For each of `track_num` `TRACK` records, by `track_type`:
    - `TYPE_ROOT` and `TYPE_OBJECT`: `track_name` is relocated into `meta_data`;
    - `TYPE_UNIT` and `TYPE_SYSTEM`: `track_name` too, and `pdti` is looked up from `dti_id` with `MtDTI::from`;
    - the value tracks (`TYPE_INT`, `INT64`, `VECTOR`, `FLOAT`, `FLOAT64`, `BOOL`, `REF`, `RESOURCE`, `STRING`, `EVENT`, `MATRIX`): `prop_name` into `meta_data`, and `key_frame` and `key_value` into the block.
5. A `TYPE_RESOURCE` track's `key_num` values each point at a `u32` DTI id followed by a path; each becomes a resource created through `sResource::create` (`MODE_BLOCKING`), or 0 when the DTI is unknown. A `TYPE_STRING` track's values become pointers into `meta_data`.

There is no own save; the round trip goes through a derived save that writes the block back with every pointer turned into its offset.

## Sample values

`nativePC/rom/base/fade/fade_in.sdl` (680 bytes): 11 records in the extractor's `Tracks` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## References

rScheduler has 29 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

The resources a scheduler creates are whatever its resource tracks name; these are the ones the harness loaded and the files' paths name.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rModel](../model-and-mesh/rModel.md), [rMaterial](../texture-and-material/rMaterial.md), [rTexture](../texture-and-material/rTexture.md), [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md) | inner resources ([rModel](../model-and-mesh/rModel.md) 3,007 loads, [rTexture](../texture-and-material/rTexture.md) 1,212); paths and DTI ids in its files |
| loads | [rMotionList](../animation-and-motion/rMotionList.md) | inner resource (429 loads); 26 paths and 10 DTI ids |
| loads | [rEffectList](../effect/rEffectList.md), [rEffectAnim](../effect/rEffectAnim.md), [rEffect2D](../effect/rEffect2D.md) | inner resources (715, 318 and 3 loads); 10 DTI ids of [rEffectList](../effect/rEffectList.md) |
| loads | [rSoundStreamRequest](../sound/rSoundStreamRequest.md) | inner resource (147 loads); 6 paths |
| loads | [rSoundStreamSourcePackage](../sound/rSoundStreamSourcePackage.md) | inner resource (146 placeholders: no file in the corpus) |
| loads | [rCameraList](rCameraList.md), [rVibration](../effect/rVibration.md), [rGrassWind](../effect/rGrassWind.md) | inner resources (37, 33 and 7 loads); paths |
| loads | [rGrass](../stage-and-map/rGrass.md), [rCharacterEdit](../game-data-other/rCharacterEdit.md), [rNpcEditData](../game-data-other/rNpcEditData.md), [rDDOModelMontageEm](../model-and-mesh/rDDOModelMontageEm.md), [rSwingModel](../model-and-mesh/rSwingModel.md), [rGUI](../gui-and-text/rGUI.md), [rGUIMessage](../gui-and-text/rGUIMessage.md) | inner resources |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprModel` at 0x78; inner resource (992 loads); 77 paths in 24 of 24 sampled `.sti` |
| held by | [rWeatherStageInfo](../stage-and-map/rWeatherStageInfo.md) | member `mpModelScheduler` at 0x80; created in its load (0x715d10); 64 loads |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md), [rStageJoint](../stage-and-map/rStageJoint.md), [rStageCustomParts](../stage-and-map/rStageCustomParts.md), [rEditStageParam](../stage-and-map/rEditStageParam.md) | 1,274, 56, 45 and 19 paths |
| named by | [rEventParam](rEventParam.md) | 47 paths |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 130 and 617 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `base.arc` and `fade.arc` |

## Layout differences

The offsets in the PC file's header, tracks and key values are 4 bytes; the PS4 reads them as 8-byte `uintptr`. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/fade/fade_in.sdl` | 680 | `base/fade` |
| `nativePC/rom/stage/pd002/pd002_ver2_13/scr/pd/pd002/sdl/pd002_m00.sdl` | 17,663 | `stage/pd002/pd002_ver2_13/scr/pd/pd002/sdl` |
| `nativePC/rom/stage/st0424/st0424/scr/sky/st_model_sdl.sdl` | 7,635 | `stage/st0424/st0424/scr/sky` |
