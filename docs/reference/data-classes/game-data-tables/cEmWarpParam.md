# `cEmWarpParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmWarpParam : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmWarpParam.h` |
| Reached from | [`rEmWarpParam`](../../resource-classes/game-data-tables/rEmWarpParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWarpDist` | `f32[3]` |  | Three warp distances *(inferred from the name; the two enemies are em020700 and em020403)*. |
| 0x14 | `mGroundCheckDist` | `f32` |  | How far down the warp looks for ground; 800 (or 0) *(inferred from the name)*. |
| 0x18 | `mIsGroundCheckExtend` | `bool` |  | The ground check extends past that distance *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmWarpParam` records: 9 records in 5 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mGroundCheckDist` | 0x14 | 9 | 2 | `0` | `800` | `800` (8), `0` (1) |
| `mIsGroundCheckExtend` | 0x18 | 9 | 2 |  |  | `true` (8), `false` (1) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmWarpParam::MyDTI::newInstance` (`rEmWarpParam/rEmWarpParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmWarpParam/rEmWarpParam.cpp`)
- `getDataNum` (`rEmWarpParam/rEmWarpParam.cpp`)
- `load` (`rEmWarpParam/rEmWarpParam.cpp`)
- `loadCore` (`rEmWarpParam/rEmWarpParam.cpp`)
- `rEmWarpParam::loadData` (`rEmWarpParam/rEmWarpParam.cpp`)
- `save` (`derived/rEmWarpParam.save.cpp`)
- `~rTbl2` (`rEmWarpParam/rEmWarpParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmWarpParam`](../../resource-classes/game-data-tables/rEmWarpParam.md)

<!-- data-model:generated end -->
