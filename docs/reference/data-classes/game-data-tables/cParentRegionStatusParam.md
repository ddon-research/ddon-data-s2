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
| 0x8 | `mNo` | `u32` |  | The region's number in the file, 0 to 9. *(values)* |
| 0xc | `mRegionCategory` | `u32` |  | The region's category, 0 to 4; 0 in 915 of 942. *(inferred: the field name)* |
| 0x10 | `mIsReGenerate` | `bool` |  | Whether the region regrows once broken: true in 51. *(inferred: the field name)* |
| 0x14 | `mRegenerateProprirty` | `u32` |  | Its regrow priority: 25, 50, 75 or 100. *(inferred: the field name; `Proprirty` is DWARF's spelling)* |
| 0x18 | `mHpMax` | `HP_DATATYPE` |  | The region's HP, computed by the load from the five `mHPForEdit` digits (`getHpMaxFromHpEdit`), not read: 0 to 70000. *(read in the code)* |
| 0x20 | `mShPMax` | `f32` |  | The shrink (flinch) gauge's maximum. *(inferred: the field name)* |
| 0x24 | `mShPSpeed` | `f32` |  | How fast the shrink gauge recovers: 0.01 the most common. *(inferred: the field name)* |
| 0x28 | `mShPResetTimerMax` | `f32` |  | The time after which the shrink gauge resets; 0 in 635. *(inferred: the field name)* |
| 0x2c | `mBlPMax` | `f32` |  | The blow (knock-back) gauge's maximum. *(inferred: the field name)* |
| 0x30 | `mBlPSpeed` | `f32` |  | How fast the blow gauge recovers. *(inferred: the field name)* |
| 0x34 | `mBlResetTimerMax` | `f32` |  | The time after which the blow gauge resets. *(inferred: the field name)* |
| 0x38 | `mDownPMax` | `f32` |  | The down gauge's maximum: 100 in 507. *(inferred: the field name)* |
| 0x3c | `mDownPSpeed` | `f32` |  | How fast the down gauge recovers. *(inferred: the field name)* |
| 0x40 | `mDownPResetTimerMax` | `f32` |  | The time after which the down gauge resets: 0 or 60. *(inferred: the field name)* |
| 0x44 | `mShakePMax` | `f32` |  | The shake gauge's maximum. *(inferred: the field name)* |
| 0x48 | `mShakePSpeed` | `f32` |  | How fast the shake gauge recovers. *(inferred: the field name)* |
| 0x4c | `mShakeResetTimerMax` | `f32` |  | The time after which the shake gauge resets: 0 or 60. *(inferred: the field name)* |
| 0x50 | `mRageShrinkMax` | `f32` |  | The shrink damage that enrages the enemy: 100 in 591. *(inferred: the field name)* |
| 0x54 | `mIsDamageToMain` | `bool` |  | Whether damage to the region also counts on the main body: true in 909 of 942. *(inferred: the field name)* |
| 0x58 | `mBreakReactionNo` | `u32` |  | The reaction played when the region breaks; 0xFFFFFFFF none, 1 or 2. *(inferred: the field name)* |
| 0x60 | `mpBreakInfo` | `rRegionBreakInfo*` |  | The region's break table (an `rRegionBreakInfo`): the joints that lock on and off and the sound joint when it breaks. *(the extractor's `BreakInfo` names its fields)* |
| 0x68 | `mHPForEdit` | `u32[5]` |  | The HP as five digits in Japanese units, `DIGIT_ZERO`, `DIGIT_MAN` (10^4), `DIGIT_OKU` (10^8), `DIGIT_THOU`, `DIGIT_KEI`; the load joins them into `mHpMax`. *(enumerators; read in the code)* |

## Enums

### `cParentRegionStatusParam::INTEGER_DIGIT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DIGIT_ZERO` | 0 | The ones digit group. *(inferred: the enumerator)* |
| `DIGIT_MAN` | 1 | The 10^4 (*man*) group. *(inferred: the enumerator)* |
| `DIGIT_OKU` | 2 | The 10^8 (*oku*) group. *(inferred: the enumerator)* |
| `DIGIT_THOU` | 3 | The thousand group. *(inferred: the enumerator)* |
| `DIGIT_KEI` | 4 | The 10^16 (*kei*) group. *(inferred: the enumerator)* |
| `DIGITNUM` | 5 | The count of digit groups, 5. *(the enumerator)* |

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
