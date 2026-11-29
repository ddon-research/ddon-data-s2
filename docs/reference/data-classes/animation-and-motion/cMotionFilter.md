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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cMotionFilter` records: 3 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMin` | 0x8 | 3 | 2 | `-1` | `-0.25` | `-1` (2), `-0.25` (1) |
| `mMiddle` | 0xc | 3 | 2 | `-0.5` | `0` | `0` (2), `-0.5` (1) |
| `mMax` | 0x10 | 3 | 2 | `0.25` | `0.5` | `0.5` (2), `0.25` (1) |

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
