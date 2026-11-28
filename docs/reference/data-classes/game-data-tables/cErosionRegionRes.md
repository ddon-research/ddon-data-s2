# `cErosionRegionRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionRegionRes : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionRegion`](../../resource-classes/game-data-tables/rErosionRegion.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRegionCategory` | `s32` |  |  |
| 0xc | `mRegeneratePriority` | `s32` |  |  |
| 0x10 | `mJointNo` | `s32` |  |  |
| 0x14 | `mBreakShlIndex` | `s32` |  |  |
| 0x18 | `mGenerateShlIndex` | `s32` |  |  |
| 0x1c | `mJointNo2` | `s32` |  |  |
| 0x20 | `mBreakShlIndex2` | `s32` |  |  |
| 0x24 | `mGenerateShlIndex2` | `s32` |  |  |
| 0x28 | `mJointNo3` | `s32` |  |  |
| 0x2c | `mBreakShlIndex3` | `s32` |  |  |
| 0x30 | `mGenerateShlIndex3` | `s32` |  |  |
| 0x34 | `mScaleJointNo` | `s32` |  |  |
| 0x38 | `mScaleJointNo2` | `s32` |  |  |
| 0x3c | `mScaleChangeType` | `s32` |  |  |

## Where the code reads it

- `allocData` (`shared/rErosionRegion.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cErosionRegion::setErosionRes` (`shared/cErosionRegion.cpp`)
- `cErosionRegionRes::MyDTI::newInstance` (`shared/rErosionRegion.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rErosionRegion.cpp`)
- `getDataNum` (`shared/rErosionRegion.cpp`)
- `load` (`shared/rErosionRegion.cpp`)
- `loadCore` (`shared/rErosionRegion.cpp`)
- `rErosionRegion::loadData` (`shared/rErosionRegion.cpp`)
- `save` (`derived/rErosionRegion.save.cpp`)
- `~rTbl2` (`shared/rErosionRegion.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionRegion`](../../resource-classes/game-data-tables/rErosionRegion.md)

<!-- data-model:generated end -->
