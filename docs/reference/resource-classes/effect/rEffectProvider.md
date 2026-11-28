---
status: reconstructed
---

# rEffectProvider

The effects an enemy, object, stage or player model can show, and when: indexed groups of effect elements (each up to 8 effect lists and a 2D effect, with placement, colour and scale), the motions that trigger them and the events that set them *(from the load's `EffectIndex`, `EffectElement`, `EffectParam`, `EffectMotSyncParam` and `EffectEventParam` records)*.

## At a glance

| | |
| --- | --- |
| Extension | `.epv` |
| Version | `EP_VERSION = 20` (`u32` at 0x4, after the magic `epv\0`); 20 in 64 of 64 sampled files |
| DTI id | `0x12191ba1` |
| Base chain | `rEffectProvider : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEffectProvider.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1,882 loose files; 1,882 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 1,882 of 1,882 files |
| Save | own 1,882 of 1,882 |
| Status | whole |

## Inner workings

`rEffectProvider::load` (0x663650, a recorded body) reads through an `MtDataReader` into `mInfo.mEffectInfo`:

1. `u32` magic 0x767065 (`epv\0`) and `u32` version `EP_VERSION`.
2. A `u32` index count; per `EffectIndex`, a `u32` element count; per `EffectElement`:
    - a `u32` release version;
    - `EFC_LIST_MAX` paths of 64 bytes, each created as an [rEffectList](rEffectList.md) when the release version is at most 0x2020 and the path is not empty;
    - `EFC_2D_MAX` paths of 64 bytes, created as [rEffect2D](rEffect2D.md) the same way;
    - the resource and effect types, then the `EffectParam`: set and end types, group and material flags, position, camera offset, direction and its amplitude (three floats each), axis type, order, parent and joint numbers, position and rotation types, default colour with rate and mode, alpha scale, light priority, scale and its amplitude, and the further fields up to the zone, weather, quake, cost and fade-out values.
3. A `u32` count of `EffectMotSyncParam` records: motion number, blend index, start and end frames, interval, leave and set-once flags, and the effect's index and element numbers.
4. A `u32` count of `EffectEventParam` records: event work number and the effect's index and element numbers.

`rEffectProvider::save` (0x6647e0, a recorded body) writes the same, each effect list and 2D effect as its path (an empty string when absent).

## References

rEffectProvider has 17 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rEffectList](rEffectList.md) | member `EffectElement::mpEffectList[8]` at 0x8; load-call in its load; 442 paths in 24 of 24 sampled files |
| loads | [rEffect2D](rEffect2D.md) | member `EffectElement::mpEffect2D[1]` at 0x48; load-call in its load |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprEpv` at 0x1d8; 150 inner loads; 12 paths |
| named by | [rShlParamList](../game-data-other/rShlParamList.md) | 167 paths in 24 of 24 sampled `.shl` |
| named by | [rStageCustomPartsEx](../stage-and-map/rStageCustomPartsEx.md), [rStageJoint](../stage-and-map/rStageJoint.md), [rStageCustomParts](../stage-and-map/rStageCustomParts.md) | 615, 72 and 20 paths |
| named by | [rOmParam](../game-data-tables/rOmParam.md), [rWeatherInfoTbl](../stage-and-map/rWeatherInfoTbl.md), [rWepCateResTbl](../game-data-tables/rWepCateResTbl.md) | 220, 12 and 6 DTI ids |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 177 and 588 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/epv/em/em0101/p_em0101.epv` | 11,094 | `EM/EM010100/effect/epv/em/em0101` |
| `nativePC/rom/om/om513083/effect/epv/om/p_om513083.epv` | 269 | `om/om513083/effect/epv/om` |
| `Human.arc:effect\epv\pl\pl0000\p_pl0000` | 1,232 packed, 19,570 unpacked | `nativePC/rom` |
