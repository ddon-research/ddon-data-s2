# `cShlLimit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShlLimit : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShlLimit.h` |
| Reached from | [`rShlLimit`](../../resource-classes/game-data-tables/rShlLimit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShlMaxNum` | `u32` |  | The most shells of the kind alive at once: 1 in 24 of 34. *(inferred: the field name)* |
| 0xc | `mLimitType` | `u32` |  | The kind of limit, 0 or 1. *(inferred: the field name)* |
| 0x10 | `mCustomShlLimitId` | `s32` |  | The custom limit in `rCustimShlLimit`; -1 none, 0 in six. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cShlLimit` records: 34 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mShlMaxNum` | 0x8 | 34 | 8 | `1` | `12` | `1` (24), `3` (3), `2` (2) |
| `mLimitType` | 0xc | 34 | 2 | `0` | `1` | `1` (32), `0` (2) |
| `mCustomShlLimitId` | 0x10 | 34 | 2 | `-1` | `0` | `-1` (28), `0` (6) |

## Where the code reads it

- `rShlLimit::loadData` (`recompilation/src/DD_ONLINE/prog/rShlLimit.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rShlLimit`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rShlLimit`](../../resource-classes/game-data-tables/rShlLimit.md)

<!-- data-model:generated end -->

## Sample

A file of [`rShlLimit`](../../resource-classes/game-data-tables/rShlLimit.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/shl_limit.slm.json`](/client/02030004-v2/game_common/param/shl_limit.slm.json).
