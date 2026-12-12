# `cErosionInfoRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionInfoRes : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionInfoRes`](../../resource-classes/game-data-tables/rErosionInfoRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRegenerateTimer` | `f32[4]` |  | Four regeneration timers of the erosion, one per stage of its regrowth; all four read per record. *(inferred: the field name; the unit is not traced)* |
| 0x18 | `mCancelTimer` | `f32[5]` |  | Five timers after which the erosion is cancelled. *(inferred: the field name; the unit is not traced)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cErosionInfoRes` records: 35 records in 8 files. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

## Where the code reads it

- `rErosionInfoRes::loadData` (`recompilation/src/DD_ONLINE/prog/rErosionRegion.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionInfoRes`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rErosionInfoRes`](../../resource-classes/game-data-tables/rErosionInfoRes.md)

<!-- data-model:generated end -->

## Sample

A file of [`rErosionInfoRes`](../../resource-classes/game-data-tables/rErosionInfoRes.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_info.json`](/client/02030004-v2/EM/EM015012/obj/em/em015012/params/em015012.reg_info.json).
