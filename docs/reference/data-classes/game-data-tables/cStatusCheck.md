# `cStatusCheck`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStatusCheck : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStatusCheck.h` |
| Reached from | [`rStatusCheck`](../../resource-classes/game-data-tables/rStatusCheck.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGroup` | `s32` |  | The group the row belongs to; `cpStatusCheck::checkSelectGroupType` goes through the rows of one group at a time. -1 in some records. |
| 0xc | `mType` | `u32` |  | The kind of check: 3, 9, 12 or 16. *(inferred: the field name; the kinds are not resolved)* |
| 0x10 | `mSystemParam` | `f32[3]` |  | Three parameters of the check. *(inferred: the field name)* |
| 0x1c | `mResultOver` | `bool` |  | Whether the row's result replaces the results found so far and keeps the next matching row from adding its own, unless that row has the flag too; true in 53 of 394 (`cpStatusCheck::checkSelectGroupType`). |
| 0x1d | `mResultAdd` | `bool` |  | Whether the row's result joins the results found so far; without it, it replaces them. False in every record (`cpStatusCheck::checkSelectGroupType`). |
| 0x20 | `mResult` | `s32` |  | The result a matching row gives (`cpStatusCheck::checkSelectGroupType`); -1 in some records. |
| 0x24 | `mTypeReverse` | `bool` |  | Whether the check is negated: true in 116. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cStatusCheck` records: 394 records in 37 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mGroup` | 0x8 | 394 | 30 | `-1` | `40` | `-1` (85), `1` (41), `2` (36) |
| `mType` | 0xc | 394 | 4 | `3` | `16` | `3` (256), `12` (92), `16` (42) |
| `mResultOver` | 0x1c | 394 | 2 |  |  | `false` (341), `true` (53) |
| `mResultAdd` | 0x1d | 394 | 1 |  |  | `false` (394) |
| `mResult` | 0x20 | 394 | 44 | `-1` | `48` | `-1` (88), `6` (17), `10` (16) |
| `mTypeReverse` | 0x24 | 394 | 2 |  |  | `false` (278), `true` (116) |

## Where the code reads it

- `cpStatusCheck::checkSelectGroupType` (`recompilation/src/DD_ONLINE/prog/cpStatusCheck.cpp`)
- `cpStatusCheck::checkType` (`recompilation/src/DD_ONLINE/prog/cpStatusCheck.cpp`)
- `rStatusCheck::loadData` (`recompilation/src/DD_ONLINE/prog/rStatusCheck.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rStatusCheck`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rStatusCheck`](../../resource-classes/game-data-tables/rStatusCheck.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStatusCheck`](../../resource-classes/game-data-tables/rStatusCheck.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010509/obj/em/em010509/params/em010509.sck.json`](/client/02030004-v2/EM/EM010509/obj/em/em010509/params/em010509.sck.json).
