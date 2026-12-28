# `cStageMap`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStageMap : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStageMap.h` |
| Reached from | [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u16` |  | The stage, a stage-list number: 181 stages, 100 (Lestania) to 733. |
| 0xa | `mPartsNum` | `u16` |  | How many map parts the stage has: 1 in 95 stages, up to 24 (Lestania); `mParamList` holds that many. |
| 0xc | `mOffsetY` | `f32` |  | A vertical offset of the map: 0 (163), -400 (14) or -900 (4) *(inferred: the name)*. |
| 0x10 | `mStageFlag` | `u32` |  | The stage flags, the same bits as `rStageInfo::mFlag` (8 custom ×48, 1024 wind off ×38, by ddon-extractor's names, a lead); `rStageMap::isField` and `isPartsStage` test it. |
| 0x18 | `mParamList` | `MtTypedArray<cStageMap::cParam>` | 32 | The stage's parts, `mPartsNum` of them: a `u32` count, then each by `cParam::load`. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cStageMap` records: 181 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStageNo` | 0x8 | 181 | 181 | `100` | `733` | `100` (1), `101` (1), `200` (1) |
| `mPartsNum` | 0xa | 181 | 11 | `1` | `24` | `1` (95), `2` (21), `4` (18) |
| `mOffsetY` | 0xc | 181 | 3 | `-900` | `0` | `0` (163), `-400` (14), `-900` (4) |
| `mStageFlag` | 0x10 | 181 | 14 | `0` | `9216` | `8` (48), `1024` (38), `1032` (23) |

## Where the code reads it

- `rStageMap::getPartsConnectPos` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::getPartsFileName` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::getPartsNum` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::getPartsOffsetY` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::getPartsSizeZLength` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::isField` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::isPartsStage` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rStageMap::loadData` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- `rTbl2<cStageMap>::deleteData` (`recompilation/src/DD_ONLINE/prog/rStageMap.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStageMap`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStageMap`](../../resource-classes/stage-and-map/rStageMap.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/param/stage_map.smp.json`](/client/02030004-v2/ui/gui_cmn/param/stage_map.smp.json).
