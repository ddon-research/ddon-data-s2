# `cOcdPriorityParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdPriorityParam : MtObject` |
| Size | 104 bytes (0x68), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cOcdPriority.h` |
| Reached from | [`rOcdPriorityParam`](../../resource-classes/game-data-tables/rOcdPriorityParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOcdUID` | `u32` |  | The condition, an object-condition id (see [`cOcdImmuneParamRes`](cOcdImmuneParamRes.md)): 27 good, 31 bad, 5 enchant, 9 human and 3 enemy conditions, 75 in all. *(values; the bad ones are `OCD_BAD_TYPE`'s enumerators)* |
| 0xc | `mOcdClass` | `u32` |  | The condition's class, 0 to 4; the lower number has priority. An active condition of a lower class keeps one of class 1 or 2 from starting, and one of class 3 from playing its action. Class 4, in 63 records, always starts, without an action (`cpOcdCtrl::checkOcdInit`). |
| 0x10 | `mOcdLank` | `u32` |  | Its rank inside the class, 0 to 4; of two conditions of one class that are asked for together, the lower number has priority (`cpOcdCtrl::checkOcdInit`). `Lank` is DWARF's spelling. |
| 0x14 | `mIsMultiApply` | `bool` |  | Whether it can apply more than once: true in 39. *(inferred: the field name)* |
| 0x15 | `mIsMultiNumLimit` | `bool` |  | Whether the number of applications is limited: true in 16. *(inferred: the field name)* |
| 0x18 | `mMultiApplyNum` | `u32` |  | How many times it can apply: 0, 1 or 4. *(inferred: the field name)* |
| 0x1c | `mIsAnnihilateGoodOcd` | `bool[27]` |  | Which of the 27 good conditions it removes, one flag each (`OCD_GOOD_NUM` = 27). *(the array's length is the constant)* |
| 0x37 | `mIsAnnihilateBadOcd` | `bool[31]` |  | Which of the 31 bad conditions it removes (`OCD_BAD_NUM` = 31). *(the array's length is the constant)* |
| 0x56 | `mIsAnnihilateEnchantOcd` | `bool[5]` |  | Which of the five enchantments it removes. *(inferred: the field name; five enchant ids)* |
| 0x5b | `mIsAnnihilateHumanOcd` | `bool[9]` |  | Which of the nine human conditions it removes. *(inferred: the field name; nine human ids)* |
| 0x64 | `mIsAnnihilateEnemyOcd` | `bool[3]` |  | Which of the three enemy conditions it removes. *(inferred: the field name; three enemy ids)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cOcdPriorityParam` records: 75 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 0x8 | 75 | 75 | `1` | `16387` | `1` (1), `10` (1), `11` (1) |
| `mOcdClass` | 0xc | 75 | 5 | `0` | `4` | `4` (63), `0` (4), `3` (4) |
| `mOcdLank` | 0x10 | 75 | 5 | `0` | `4` | `0` (47), `1` (18), `2` (4) |
| `mIsMultiApply` | 0x14 | 75 | 2 |  |  | `true` (39), `false` (36) |
| `mIsMultiNumLimit` | 0x15 | 75 | 2 |  |  | `false` (59), `true` (16) |
| `mMultiApplyNum` | 0x18 | 75 | 3 | `0` | `4` | `0` (37), `4` (24), `1` (14) |

## Where the code reads it

- `cOcdBase::setup` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cpOcdCtrl::checkOcdInit` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::checkResetActOcd` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::getFallReaction` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::getMainReaction` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `rOcdPriorityParam::loadData` (`recompilation/src/DD_ONLINE/prog/rOcdPriority.cpp`)
- `sObjCondition::checkAnnihilation` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::createProperty` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::getPriorityData` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdPriorityParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rOcdPriorityParam`](../../resource-classes/game-data-tables/rOcdPriorityParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOcdPriorityParam`](../../resource-classes/game-data-tables/rOcdPriorityParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/ocdPriority.opp.json`](/client/02030004-v2/game_common/etc/ocdPriority.opp.json).
