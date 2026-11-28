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

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cSoundParamOfs::MyDTI::newInstance` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `getDataNum` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `load` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `loadCore` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `rSoundParamOfs::loadData` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `sSoundExt::getParamOfsData` (`shared/sSoundExt.cpp`)
- `save` (`derived/rSoundParamOfs.save.cpp`)
- `~rTbl2` (`rSoundParamOfs/rSoundParamOfs.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rSoundParamOfs`](../../resource-classes/sound/rSoundParamOfs.md)

<!-- data-model:generated end -->
