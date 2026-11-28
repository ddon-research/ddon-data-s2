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

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionSuperInfoRes::MyDTI::newInstance` (`shared/rErosionRegion.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rErosionRegion.cpp`)
- `getDataNum` (`shared/rErosionRegion.cpp`)
- `load` (`shared/rErosionRegion.cpp`)
- `loadCore` (`shared/rErosionRegion.cpp`)
- `rErosionSuperInfoRes::loadData` (`shared/rErosionRegion.cpp`)
- `save` (`derived/rErosionSuperInfoRes.save.cpp`)
- `~rTbl2` (`shared/rErosionRegion.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionSuperInfoRes`](../../resource-classes/game-data-tables/rErosionSuperInfoRes.md)

<!-- data-model:generated end -->
