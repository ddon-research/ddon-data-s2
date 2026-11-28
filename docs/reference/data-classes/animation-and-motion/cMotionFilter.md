# `cMotionFilter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMotionFilter : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMotionFilter.h` |
| Reached from | [`rMotionFilter`](../../resource-classes/animation-and-motion/rMotionFilter.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMin` | `f32` |  | The band's lowest value: -1, -1 and -0.25 in the three records. *(inferred: the name)* |
| 0xc | `mMiddle` | `f32` |  | Its middle: 0, 0 and -0.5. *(inferred: the name)* |
| 0x10 | `mMax` | `f32` |  | Its highest: 0.5, 0.5 and 0.25. *(inferred: the name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cMotionFilter::MyDTI::newInstance` (`rMotionFilter/rMotionFilter.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rMotionFilter/rMotionFilter.cpp`)
- `getDataNum` (`rMotionFilter/rMotionFilter.cpp`)
- `load` (`rMotionFilter/rMotionFilter.cpp`)
- `loadCore` (`rMotionFilter/rMotionFilter.cpp`)
- `rMotionFilter::loadData` (`rMotionFilter/rMotionFilter.cpp`)
- `save` (`derived/rMotionFilter.save.cpp`)
- `~rTbl2` (`rMotionFilter/rMotionFilter.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rMotionFilter`](../../resource-classes/animation-and-motion/rMotionFilter.md)

<!-- data-model:generated end -->
