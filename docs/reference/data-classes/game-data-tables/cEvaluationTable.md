# `cEvaluationTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEvaluationTable : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEvaluationTable.h` |
| Reached from | [`rEvaluationTable`](../../resource-classes/game-data-tables/rEvaluationTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEvalutionCategory` | `u32` |  | The evaluation category: 1, 4, 5, 6, 12, 13 and 14 in the one file. *(inferred: the field name; what each category scores is not traced)* |
| 0xc | `mEvalutionCategoryMax` | `u32` |  | The category's maximum: 50 to 500. *(inferred: the field name)* |
| 0x10 | `mEvalutionCategoryDecPer` | `f32` |  | The share it decays by: 0 or 0.15. *(inferred: the field name, "decrease per")* |
| 0x14 | `mEvalutionCategoryHosei` | `f32` |  | A correction factor (*hosei*, Japanese for correction): 0.9 to 100. *(inferred: the field name)* |
| 0x18 | `mEvalutionCategoryEizokuHosei` | `f32` |  | A lasting correction (*eizoku*, continuing): 0.9 to 50. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEvaluationName::cEvaluation::getCategoryData` (`shared/cEvaluation.cpp`)
- `cEvaluationTable::MyDTI::newInstance` (`rEvaluationTable/rEvaluationTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEvaluationTable/rEvaluationTable.cpp`)
- `getDataNum` (`rEvaluationTable/rEvaluationTable.cpp`)
- `load` (`rEvaluationTable/rEvaluationTable.cpp`)
- `loadCore` (`rEvaluationTable/rEvaluationTable.cpp`)
- `rEvaluationTable::loadData` (`rEvaluationTable/rEvaluationTable.cpp`)
- `save` (`derived/rEvaluationTable.save.cpp`)
- `~rTbl2` (`rEvaluationTable/rEvaluationTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEvaluationTable`](../../resource-classes/game-data-tables/rEvaluationTable.md)

<!-- data-model:generated end -->
