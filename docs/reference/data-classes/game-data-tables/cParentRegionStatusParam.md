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
| 0x18 | `mHpMax` | `HP_DATATYPE` |  | *Not in the file:* the region's HP, computed by the load from the five `mHPForEdit` digits (`getHpMaxFromHpEdit`): 0 to 70000. *(read in the code)* |
| 0x20 | `mShPMax` | `f32` |  | The shrink (flinch) gauge's maximum, before the corrections for the enemy's level and name (`cpEmParamCtrl::calcShpMax`). |
| 0x24 | `mShPSpeed` | `f32` |  | How fast the shrink gauge recovers while its reset time does not run (`cBlowShrinkInfo::update`): 0.01 the most common. |
| 0x28 | `mShPResetTimerMax` | `f32` |  | How long after a flinch the shrink gauge is full again; until then it does not recover (`cBlowShrinkInfo::update`). 0 in 635. The main body's down gauge is given it too (`cpHpDamageCtrl::initParentRegion`), but no function read here starts that gauge's timer. |
| 0x2c | `mBlPMax` | `f32` |  | The blow (knock-back) gauge's maximum, before the corrections for the enemy's level and name (`cpEmParamCtrl::calcBlpMax`). |
| 0x30 | `mBlPSpeed` | `f32` |  | How fast the blow gauge recovers while its reset time does not run (`cBlowShrinkInfo::update`). |
| 0x34 | `mBlResetTimerMax` | `f32` |  | How long after a blow the blow gauge is full again; until then it does not recover (`cBlowShrinkInfo::update`). |
| 0x38 | `mDownPMax` | `f32` |  | The down gauge's maximum, before the corrections for the enemy's level and name (`cpEmParamCtrl::calcDownMax`): 100 in 507. |
| 0x3c | `mDownPSpeed` | `f32` |  | How fast the down gauge recovers (`cpHpDamageCtrl::initParentRegion`). |
| 0x40 | `mDownPResetTimerMax` | `f32` |  | Meant for the down gauge by its name, but `cpHpDamageCtrl::initParentRegion` gives that gauge `mShPResetTimerMax` instead, and no function read here uses this field. 0 or 60. |
| 0x44 | `mShakePMax` | `f32` |  | The shake gauge's maximum, before the corrections for the enemy's level and name (`cpEmParamCtrl::calcShakeMax`). |
| 0x48 | `mShakePSpeed` | `f32` |  | How fast the shake gauge recovers (`cpHpDamageCtrl::initParentRegion`). |
| 0x4c | `mShakeResetTimerMax` | `f32` |  | The reset time that the shake gauge is given (`cpHpDamageCtrl::initParentRegion`): 0 or 60. No function read here starts that timer; the gauge recovers by `mShakePSpeed`. |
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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cParentRegionStatusParam` records: 942 records in 374 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNo` | 0x8 | 942 | 10 | `0` | `9` | `0` (374), `1` (135), `2` (95) |
| `mRegionCategory` | 0xc | 942 | 5 | `0` | `4` | `0` (915), `1` (8), `2` (8) |
| `mIsReGenerate` | 0x10 | 942 | 2 |  |  | `false` (891), `true` (51) |
| `mRegenerateProprirty` | 0x14 | 942 | 4 | `25` | `100` | `25` (908), `50` (22), `100` (7) |
| `mHpMax` | 0x18 | 942 | 80 | `0` | `70000` | `0` (267), `300` (76), `100` (75) |
| `mShPMax` | 0x20 | 942 | 48 | `0` | `9999` | `900` (141), `1200` (103), `100` (71) |
| `mShPSpeed` | 0x24 | 942 | 9 | `0` | `9999` | `0.01` (771), `1` (133), `2` (17) |
| `mShPResetTimerMax` | 0x28 | 942 | 9 | `0` | `5000` | `0` (635), `60` (109), `30` (90) |
| `mBlPMax` | 0x2c | 942 | 49 | `0` | `99999` | `900` (148), `1200` (93), `100` (80) |
| `mBlPSpeed` | 0x30 | 942 | 11 | `0` | `9999` | `0.01` (736), `1` (120), `9999` (25) |
| `mBlResetTimerMax` | 0x34 | 942 | 9 | `0` | `5000` | `0` (666), `60` (132), `120` (46) |
| `mDownPMax` | 0x38 | 942 | 25 | `0` | `9999` | `100` (507), `0` (241), `800` (68) |
| `mDownPSpeed` | 0x3c | 942 | 13 | `0` | `9999` | `1` (412), `0` (273), `0.01` (201) |
| `mDownPResetTimerMax` | 0x40 | 942 | 3 | `0` | `5000` | `60` (495), `0` (443), `5000` (4) |
| `mShakePMax` | 0x44 | 942 | 19 | `0` | `9999` | `100` (534), `0` (221), `9999` (58) |
| `mShakePSpeed` | 0x48 | 942 | 8 | `0` | `9999` | `1` (473), `0` (242), `0.01` (109) |
| `mShakeResetTimerMax` | 0x4c | 942 | 2 | `0` | `60` | `60` (544), `0` (398) |
| `mRageShrinkMax` | 0x50 | 942 | 34 | `3` | `5000` | `100` (591), `50` (67), `1500` (63) |
| `mIsDamageToMain` | 0x54 | 942 | 2 |  |  | `true` (909), `false` (33) |
| `mBreakReactionNo` | 0x58 | 942 | 3 | `1` | `4294967295` | `4294967295` (759), `1` (168), `2` (15) |

## Where the code reads it

- `cParentRegionStatus::setParamFromRes` (`recompilation/src/DD_ONLINE/prog/cParentRegionStatus.cpp`)
- `cpEmParamCtrl::calcBlpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcDownMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcHpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcRageShrinkMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcShakeMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpEmParamCtrl::calcShpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpHpDamageCtrl::initParentRegion` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `rParentRegionStatusParam::loadData` (`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.cpp`)
- `rTbl2<cParentRegionStatusParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rParentRegionStatusParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rParentRegionStatusParam`](../../resource-classes/game-data-tables/rParentRegionStatusParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rParentRegionStatusParam`](../../resource-classes/game-data-tables/rParentRegionStatusParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.prs.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.prs.json).
