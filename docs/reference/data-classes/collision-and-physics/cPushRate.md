# `cPushRate`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPushRate : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPushRate.h` |
| Reached from | [`rPushRate`](../../resource-classes/collision-and-physics/rPushRate.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRate` | `f32[6]` |  | Six rates, how strongly characters push each other *(inferred: the class's name; the six slots' meaning is not in DWARF)*. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cPushRate::MyDTI::newInstance` (`rPushRate/rPushRate.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rPushRate/rPushRate.cpp`)
- `getDataNum` (`rPushRate/rPushRate.cpp`)
- `load` (`rPushRate/rPushRate.cpp`)
- `loadCore` (`rPushRate/rPushRate.cpp`)
- `rPushRate::loadData` (`rPushRate/rPushRate.cpp`)
- `save` (`derived/rPushRate.save.cpp`)
- `~rTbl2` (`rPushRate/rPushRate.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rPushRate`](../../resource-classes/collision-and-physics/rPushRate.md)

<!-- data-model:generated end -->
