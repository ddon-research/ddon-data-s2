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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEvaluationTable` records: 7 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEvalutionCategory` | 0x8 | 7 | 7 | `1` | `14` | `1` (1), `12` (1), `13` (1) |
| `mEvalutionCategoryMax` | 0xc | 7 | 4 | `50` | `500` | `100` (3), `50` (2), `150` (1) |
| `mEvalutionCategoryDecPer` | 0x10 | 7 | 2 | `0` | `0.15` | `0` (5), `0.15` (2) |
| `mEvalutionCategoryHosei` | 0x14 | 7 | 4 | `0.9` | `100` | `1` (4), `0.9` (1), `100` (1) |
| `mEvalutionCategoryEizokuHosei` | 0x18 | 7 | 4 | `0.9` | `50` | `1` (4), `0.9` (1), `25` (1) |

## Where the code reads it

- `cEvaluationName::cEvaluation::getCategoryData` (`recompilation/src/DD_ONLINE/prog/cEvaluation.cpp`)
- `cEvaluationName::cEvaluation::getCategoryMax` (`recompilation/src/DD_ONLINE/prog/cEvaluation.cpp`)
- `rEvaluationTable::loadData` (`recompilation/src/DD_ONLINE/prog/rEvaluationTable.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEvaluationTable`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEvaluationTable`](../../resource-classes/game-data-tables/rEvaluationTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEvaluationTable`](../../resource-classes/game-data-tables/rEvaluationTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/evaluation.evl.json`](/client/02030004-v2/em_common/obj/em/emParams/evaluation.evl.json).
