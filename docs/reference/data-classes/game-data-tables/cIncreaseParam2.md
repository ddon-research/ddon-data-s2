# `cIncreaseParam2`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cIncreaseParam2 : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJobLevelUpTbl.h` |
| Reached from | [`rJobLevelUpTbl2`](../../resource-classes/game-data-tables/rJobLevelUpTbl2.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLv` | `u32` |  | The level the row starts at: 0, 9, 19 and so on, every 10 levels. *(inferred: the field name and values)* |
| 0xc | `mAtk` | `u32` |  | The physical attack gained. *(inferred: the field name)* |
| 0x10 | `mDef` | `u32` |  | The physical defence gained. *(inferred: the field name)* |
| 0x14 | `mMAtk` | `u32` |  | The magic attack gained. *(inferred: the field name)* |
| 0x18 | `mMDef` | `u32` |  | The magic defence gained. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cIncreaseParam2` records: 198 records in 9 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv` | 0x8 | 198 | 22 | `0` | `999` | `0` (9), `109` (9), `119` (9) |
| `mAtk` | 0xc | 198 | 58 | `0` | `690` | `200` (27), `110` (13), `0` (9) |
| `mDef` | 0x10 | 198 | 57 | `0` | `690` | `120` (28), `300` (16), `0` (9) |
| `mMAtk` | 0x14 | 198 | 60 | `0` | `790` | `200` (27), `300` (15), `0` (9) |
| `mMDef` | 0x18 | 198 | 61 | `0` | `690` | `110` (26), `300` (14), `0` (9) |

## Where the code reads it

- `rJobLevelUpTbl2::loadData` (`recompilation/src/DD_ONLINE/prog/rJobLevelUpTbl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJobLevelUpTbl2`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rJobLevelUpTbl2`](../../resource-classes/game-data-tables/rJobLevelUpTbl2.md)

<!-- data-model:generated end -->

## Sample

A file of [`rJobLevelUpTbl2`](../../resource-classes/game-data-tables/rJobLevelUpTbl2.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2.json`](/client/02030004-v2/base/obj/pl/pl000000/param/jobleveluptbl/job01.jlt2.json).
