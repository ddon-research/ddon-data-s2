# `cErosionSmallInfoRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionSmallInfoRes : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionSmallInfoRes`](../../resource-classes/game-data-tables/rErosionSmallInfoRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCancelTimer` | `f32` |  | When a small enemy's erosion is cancelled: 360, 480 or 600. *(inferred: the field name; 6, 8 or 10 seconds if frames, not traced)* |
| 0xc | `mCancelWaitTimer` | `f32` |  | The wait before the cancel; equal to `mCancelTimer` in all 14 files. *(inferred: the field name)* |
| 0x10 | `mScaleActiveRate` | `f32` |  | The enemy's scale while eroded: 1.14 to 1.3, so eroded enemies grow by 14% to 30%. *(inferred: the field name and values)* |
| 0x14 | `mScaleInActiveMax` | `f32` |  | The upper bound of the scale while the erosion is inactive: 0.88 to 1.07. *(inferred: the field name)* |
| 0x18 | `mScaleInActiveMin` | `f32` |  | The lower bound of that scale: 0.77 to 1. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cErosionSmallInfoRes` records: 14 records in 14 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCancelTimer` | 0x8 | 14 | 3 | `360` | `600` | `480` (6), `600` (5), `360` (3) |
| `mCancelWaitTimer` | 0xc | 14 | 3 | `360` | `600` | `480` (6), `600` (5), `360` (3) |
| `mScaleActiveRate` | 0x10 | 14 | 6 | `1.14` | `1.3` | `1.14` (6), `1.22` (3), `1.18` (2) |
| `mScaleInActiveMax` | 0x14 | 14 | 5 | `0.88` | `1.07` | `0.92` (6), `0.88` (3), `0.9` (3) |
| `mScaleInActiveMin` | 0x18 | 14 | 5 | `0.77` | `1` | `0.85` (6), `0.77` (3), `0.8` (3) |

## Where the code reads it

- `cpErosionEnemySmall::setErosionSmallInfoRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemySmall.cpp`)
- `cpErosionEnemySmall::setupBeforeContext` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemySmall.cpp`)
- `rErosionSmallInfoRes::loadData` (`recompilation/src/DD_ONLINE/prog/rErosionRegion.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionSmallInfoRes`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rErosionSmallInfoRes`](../../resource-classes/game-data-tables/rErosionSmallInfoRes.md)

<!-- data-model:generated end -->

## Sample

A file of [`rErosionSmallInfoRes`](../../resource-classes/game-data-tables/rErosionSmallInfoRes.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info.json`](/client/02030004-v2/EM/EM010160/obj/em/em010160/params/em010160.eroSmall_info.json).
