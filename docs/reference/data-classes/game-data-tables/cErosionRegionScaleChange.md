# `cErosionRegionScaleChange`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionRegionScaleChange : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegionScaleChange.h` |
| Reached from | [`rErosionRegionScaleChange`](../../resource-classes/game-data-tables/rErosionRegionScaleChange.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mInitScale` | `MtVector3` | 16 | The scale the change starts from, a vector per axis. *(inferred: the field name)* |
| 0x20 | `mChangeFrame` | `f32` |  | How many frames the change takes: 10, 10 and 0 in the three records. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cErosionRegionScaleChange` records: 3 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mChangeFrame` | 0x20 | 3 | 2 | `0` | `10` | `10` (2), `0` (1) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionRegionScaleChange::MyDTI::newInstance` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `getDataNum` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `load` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `loadCore` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `rErosionRegionScaleChange::loadData` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `save` (`derived/rErosionRegionScaleChange.save.cpp`)
- `~rTbl2` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionRegionScaleChange`](../../resource-classes/game-data-tables/rErosionRegionScaleChange.md)

<!-- data-model:generated end -->
