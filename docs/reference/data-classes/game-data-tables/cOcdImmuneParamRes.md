# `cOcdImmuneParamRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdImmuneParamRes : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cOcdParamRes.h` |
| Reached from | [`rOcdImmuneParamRes`](../../resource-classes/game-data-tables/rOcdImmuneParamRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mOcdUID` | `u32` |  | The condition, an object-condition id: the group in the high bits (0 good, 1 bad, 2 enchant, 3 human, 4 enemy) and the index below; the bad ones are `nObjCondition::OCD_BAD_TYPE`'s (4097 `OCD_BAD_POISON` to 4127 `OCD_BAD_ITEM_SEAL`). *(enumerators; the groups from the values)* |
| 0xc | `mImmuneRate` | `f32` |  | How much harder the condition takes each time: 1 to 7.5, 1.1 the most common after 1. *(inferred: the field name)* |
| 0x10 | `mImmuneNum` | `u32` |  | How many times the rate builds up: 5 or 0. *(inferred: the field name and values)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cOcdImmuneParamRes` records: 23,288 records in 315 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 0x8 | 23,288 | 74 | `1` | `16387` | `1` (315), `10` (315), `11` (315) |
| `mImmuneRate` | 0xc | 23,288 | 9 | `1` | `7.5` | `1` (9,994), `1.1` (6,723), `1.5` (3,770) |
| `mImmuneNum` | 0x10 | 23,288 | 2 | `0` | `5` | `5` (13,034), `0` (10,254) |

## Where the code reads it

- `cOcdBase::setImuuneParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cOcdInfo::setImuuneParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdInfo.cpp`)
- `cpOcdCtrl::setImmuneParamRes` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `rOcdImmuneParamRes::loadData` (`recompilation/src/DD_ONLINE/prog/rOcdParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdImmuneParamRes`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rOcdImmuneParamRes`](../../resource-classes/game-data-tables/rOcdImmuneParamRes.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOcdImmuneParamRes`](../../resource-classes/game-data-tables/rOcdImmuneParamRes.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.oIp.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.oIp.json).
