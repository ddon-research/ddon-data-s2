# `cSoundParamOfs`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSoundParamOfs : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundParamOfs.h` |
| Reached from | [`rSoundParamOfs`](../../resource-classes/sound/rSoundParamOfs.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mVolume` | `f32` |  | A volume offset; 0 in every record. *(inferred: the name)* |
| 0xc | `mPitchShift` | `s16` |  | A pitch offset; 0. *(inferred: the name)* |
| 0x10 | `mProgramNo` | `s32` |  | A program number offset; 0. *(inferred: the name)* |
| 0x14 | `mPriority` | `s8` |  | A priority offset, 0 to -20. *(inferred: the name)* |
| 0x15 | `mGlobal` | `s8` |  | 0. *(inferred: the name, as `rSoundRequest::Element::mGlobal`)* |
| 0x16 | `mID1` | `s8` |  | The first limit id, 0, 10 or 20. *(inferred: the name)* |
| 0x17 | `mID2` | `s8` |  | The second limit id; 0. *(inferred: the name)* |
| 0x18 | `mID3` | `s8` |  | The third; 0. *(inferred: the name)* |
| 0x19 | `mLimit` | `s8` |  | A limit; 0. *(inferred: the name)* |
| 0x1a | `mCenterVol` | `s8` |  | A centre-speaker volume; 0. *(inferred: the name)* |
| 0x1c | `mVolCurveId` | `s16` |  | The volume curve to use, 1000, 2000 or 5000. *(inferred: the name)* |
| 0x1e | `mEffectCurveId` | `s16` |  | The effect-send curve, the same values as the volume curve's in each record. *(inferred: the name)* |
| 0x20 | `mLfeCurveId` | `s16` |  | The low-frequency curve; 0. *(inferred: the name)* |
| 0x22 | `mDirectionalCurveId` | `s16` |  | The directional curve, 0 to 4. *(inferred: the name)* |
| 0x24 | `mSubmixer` | `s8` |  | The sub-mixer send, 10, 20 or 50. *(inferred: the name)* |

## Enums

### `cSoundParamOfs::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cSoundParamOfs` records: 5 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mVolume` | 0x8 | 5 | 1 | `0` | `0` | `0` (5) |
| `mPitchShift` | 0xc | 5 | 1 | `0` | `0` | `0` (5) |
| `mProgramNo` | 0x10 | 5 | 1 | `0` | `0` | `0` (5) |
| `mPriority` | 0x14 | 5 | 4 | `-20` | `0` | `-20` (2), `-10` (1), `-11` (1) |
| `mGlobal` | 0x15 | 5 | 1 | `0` | `0` | `0` (5) |
| `mID1` | 0x16 | 5 | 3 | `0` | `20` | `10` (3), `0` (1), `20` (1) |
| `mID2` | 0x17 | 5 | 1 | `0` | `0` | `0` (5) |
| `mID3` | 0x18 | 5 | 1 | `0` | `0` | `0` (5) |
| `mLimit` | 0x19 | 5 | 1 | `0` | `0` | `0` (5) |
| `mCenterVol` | 0x1a | 5 | 1 | `0` | `0` | `0` (5) |
| `mVolCurveId` | 0x1c | 5 | 3 | `1000` | `5000` | `1000` (3), `2000` (1), `5000` (1) |
| `mEffectCurveId` | 0x1e | 5 | 3 | `1000` | `5000` | `1000` (3), `2000` (1), `5000` (1) |
| `mLfeCurveId` | 0x20 | 5 | 1 | `0` | `0` | `0` (5) |
| `mDirectionalCurveId` | 0x22 | 5 | 4 | `0` | `4` | `2` (2), `0` (1), `3` (1) |
| `mSubmixer` | 0x24 | 5 | 3 | `10` | `50` | `10` (3), `20` (1), `50` (1) |

## Where the code reads it

- `rSoundParamOfs::loadData` (`recompilation/src/DD_ONLINE/prog/rSoundParamOfs.cpp`)
- `sSoundExt::getParamOfsData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundParamOfs`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rSoundParamOfs`](../../resource-classes/sound/rSoundParamOfs.md)

<!-- data-model:generated end -->

## Sample

A file of [`rSoundParamOfs`](../../resource-classes/sound/rSoundParamOfs.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_game_common/sound/se/hm/hm_offset.spo.json`](/client/02030004-v2/sound/sound_game_common/sound/se/hm/hm_offset.spo.json).
