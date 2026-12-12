# `cEmScrAdjust`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmScrAdjust : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmScrAdjust.h` |
| Reached from | [`rEmScrAdjust`](../../resource-classes/game-data-tables/rEmScrAdjust.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRadius` | `f32` |  | A movement radius per enemy size class, world units (0 to 400) *(inferred from the name)*. |
| 0xc | `mHeight` | `f32` |  | A height, 0 to 500 *(inferred from the name)*. |
| 0x10 | `mFallLimit` | `f32` |  | The highest drop the enemy will walk off, 0 to 200 *(inferred from the name)*. |
| 0x14 | `mNormalCheckRange` | `f32` |  | The range over which the ground's slope is checked; -1 for none *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmScrAdjust` records: 7 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mRadius` | 0x8 | 7 | 7 | `0` | `400` | `0` (1), `150` (1), `30` (1) |
| `mHeight` | 0xc | 7 | 5 | `0` | `500` | `0` (2), `100` (2), `200` (1) |
| `mFallLimit` | 0x10 | 7 | 5 | `0` | `200` | `50` (3), `0` (1), `130` (1) |
| `mNormalCheckRange` | 0x14 | 7 | 2 | `-1` | `60` | `-1` (4), `60` (3) |

## Where the code reads it

- `rEmScrAdjust::loadData` (`recompilation/src/DD_ONLINE/prog/rEmScrAdjust.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmScrAdjust`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEmScrAdjust`](../../resource-classes/game-data-tables/rEmScrAdjust.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEmScrAdjust`](../../resource-classes/game-data-tables/rEmScrAdjust.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/em.em_scr_adj.json`](/client/02030004-v2/em_common/obj/em/emParams/em.em_scr_adj.json).
