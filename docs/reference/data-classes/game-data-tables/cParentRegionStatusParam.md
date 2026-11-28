# `cParentRegionStatusParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cParentRegionStatusParam : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |
| Reached from | [`rParentRegionStatusParam`](../../resource-classes/game-data-tables/rParentRegionStatusParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNo` | `u32` |  |  |
| 0xc | `mRegionCategory` | `u32` |  |  |
| 0x10 | `mIsReGenerate` | `bool` |  |  |
| 0x14 | `mRegenerateProprirty` | `u32` |  |  |
| 0x18 | `mHpMax` | `HP_DATATYPE` |  |  |
| 0x20 | `mShPMax` | `f32` |  |  |
| 0x24 | `mShPSpeed` | `f32` |  |  |
| 0x28 | `mShPResetTimerMax` | `f32` |  |  |
| 0x2c | `mBlPMax` | `f32` |  |  |
| 0x30 | `mBlPSpeed` | `f32` |  |  |
| 0x34 | `mBlResetTimerMax` | `f32` |  |  |
| 0x38 | `mDownPMax` | `f32` |  |  |
| 0x3c | `mDownPSpeed` | `f32` |  |  |
| 0x40 | `mDownPResetTimerMax` | `f32` |  |  |
| 0x44 | `mShakePMax` | `f32` |  |  |
| 0x48 | `mShakePSpeed` | `f32` |  |  |
| 0x4c | `mShakeResetTimerMax` | `f32` |  |  |
| 0x50 | `mRageShrinkMax` | `f32` |  |  |
| 0x54 | `mIsDamageToMain` | `bool` |  |  |
| 0x58 | `mBreakReactionNo` | `u32` |  |  |
| 0x60 | `mpBreakInfo` | `rRegionBreakInfo*` |  |  |
| 0x68 | `mHPForEdit` | `u32[5]` |  |  |

## Enums

### `cParentRegionStatusParam::INTEGER_DIGIT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DIGIT_ZERO` | 0 |  |
| `DIGIT_MAN` | 1 |  |
| `DIGIT_OKU` | 2 |  |
| `DIGIT_THOU` | 3 |  |
| `DIGIT_KEI` | 4 |  |
| `DIGITNUM` | 5 |  |

## Where the code reads it

- `allocData` (`shared/rRegionStatusParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cParentRegionStatus::setParamFromRes` (`shared/cParentRegionStatus.cpp`)
- `cParentRegionStatusParam::MyDTI::newInstance` (`shared/rRegionStatusParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rRegionStatusParam.cpp`)
- `getDataNum` (`shared/rRegionStatusParam.cpp`)
- `load` (`shared/rRegionStatusParam.cpp`)
- `loadCore` (`shared/rRegionStatusParam.cpp`)
- `rParentRegionStatusParam::loadData` (`shared/rRegionStatusParam.cpp`)
- `table_rParentRegionStatusParam` (`derived/rParentRegionStatusParam.save.cpp`)
- `~rTbl2` (`shared/rRegionStatusParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rParentRegionStatusParam`](../../resource-classes/game-data-tables/rParentRegionStatusParam.md)

<!-- data-model:generated end -->
