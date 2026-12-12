# `cErosionSuperInfoRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionSuperInfoRes : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionSuperInfoRes`](../../resource-classes/game-data-tables/rErosionSuperInfoRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCorepointType` | `s32` |  | The kind of core point: 6 to 9, one record each per file. *(inferred: the field name)* |
| 0xc | `mAdjustDamageRate` | `f32` |  | The damage rate the core point adjusts: 0.05 in every record. *(inferred: the field name)* |
| 0x10 | `mApearTime` | `f32` |  | When the core point appears: 30, 50, 70 or 90. *(inferred: the field name; `Apear` is DWARF's spelling; the unit is not traced)* |
| 0x14 | `mRegionCategory` | `s32` |  | The erosion region category the core point belongs to, 1 to 4, as [`cErosionRegionRes`](cErosionRegionRes.md)`::mRegionCategory`. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cErosionSuperInfoRes` records: 12 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCorepointType` | 0x8 | 12 | 4 | `6` | `9` | `6` (3), `7` (3), `8` (3) |
| `mAdjustDamageRate` | 0xc | 12 | 1 | `0.05` | `0.05` | `0.05` (12) |
| `mApearTime` | 0x10 | 12 | 4 | `30` | `90` | `30` (3), `50` (3), `70` (3) |
| `mRegionCategory` | 0x14 | 12 | 4 | `1` | `4` | `1` (3), `2` (3), `3` (3) |

## Where the code reads it

- `rErosionSuperInfoRes::loadData` (`recompilation/src/DD_ONLINE/prog/rErosionRegion.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionSuperInfoRes`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rErosionSuperInfoRes`](../../resource-classes/game-data-tables/rErosionSuperInfoRes.md)

<!-- data-model:generated end -->

## Sample

A file of [`rErosionSuperInfoRes`](../../resource-classes/game-data-tables/rErosionSuperInfoRes.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM015017/obj/em/em015017/params/em015017.eroSuper_info.json`](/client/02030004-v2/EM/EM015017/obj/em/em015017/params/em015017.eroSuper_info.json).
