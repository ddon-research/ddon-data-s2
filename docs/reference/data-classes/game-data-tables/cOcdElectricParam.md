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

- `rOcdElectricParam::loadData` (`recompilation/src/DD_ONLINE/prog/rOcdElectricParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdElectricParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rOcdElectricParam`](../../resource-classes/game-data-tables/rOcdElectricParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOcdElectricParam`](../../resource-classes/game-data-tables/rOcdElectricParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.eoc.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.eoc.json).
