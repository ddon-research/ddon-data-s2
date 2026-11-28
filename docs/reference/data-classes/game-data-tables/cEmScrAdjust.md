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
| 0x8 | `mRadius` | `f32` |  |  |
| 0xc | `mHeight` | `f32` |  |  |
| 0x10 | `mFallLimit` | `f32` |  |  |
| 0x14 | `mNormalCheckRange` | `f32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmScrAdjust::MyDTI::newInstance` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `getDataNum` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `load` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `loadCore` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `rEmScrAdjust::loadData` (`rEmScrAdjust/rEmScrAdjust.cpp`)
- `save` (`derived/rEmScrAdjust.save.cpp`)
- `~rTbl2` (`rEmScrAdjust/rEmScrAdjust.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmScrAdjust`](../../resource-classes/game-data-tables/rEmScrAdjust.md)

<!-- data-model:generated end -->
