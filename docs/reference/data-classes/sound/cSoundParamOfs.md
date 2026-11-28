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
| 0x8 | `mVolume` | `f32` |  |  |
| 0xc | `mPitchShift` | `s16` |  |  |
| 0x10 | `mProgramNo` | `s32` |  |  |
| 0x14 | `mPriority` | `s8` |  |  |
| 0x15 | `mGlobal` | `s8` |  |  |
| 0x16 | `mID1` | `s8` |  |  |
| 0x17 | `mID2` | `s8` |  |  |
| 0x18 | `mID3` | `s8` |  |  |
| 0x19 | `mLimit` | `s8` |  |  |
| 0x1a | `mCenterVol` | `s8` |  |  |
| 0x1c | `mVolCurveId` | `s16` |  |  |
| 0x1e | `mEffectCurveId` | `s16` |  |  |
| 0x20 | `mLfeCurveId` | `s16` |  |  |
| 0x22 | `mDirectionalCurveId` | `s16` |  |  |
| 0x24 | `mSubmixer` | `s8` |  |  |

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
