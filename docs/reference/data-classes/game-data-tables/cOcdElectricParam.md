# `cOcdElectricParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdElectricParam : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdElectricParam.h` |
| Reached from | [`rOcdElectricParam`](../../resource-classes/game-data-tables/rOcdElectricParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJointNo` | `s32` |  | A joint the electric condition (`OCD_BAD_ELECTRIC`) shows on: 0 to 89. *(inferred: the class name and the enumerator)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cOcdElectricParam` records: 235 records in 191 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJointNo` | 0x8 | 235 | 9 | `0` | `89` | `0` (83), `4` (70), `13` (19) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cOcdElectricParam::MyDTI::newInstance` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `getDataNum` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `load` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `loadCore` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `rOcdElectricParam::loadData` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `save` (`derived/rOcdElectricParam.save.cpp`)
- `~rTbl2` (`rOcdElectricParam/rOcdElectricParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOcdElectricParam`](../../resource-classes/game-data-tables/rOcdElectricParam.md)

<!-- data-model:generated end -->
