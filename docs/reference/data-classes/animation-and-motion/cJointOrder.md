# `cJointOrder`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJointOrder : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJointOrder.h` |
| Reached from | [`rJointOrder`](../../resource-classes/animation-and-motion/rJointOrder.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNum` | `u32` |  | The number of joints in the list, 0 to 196; `loadData` allocates that many bytes. |
| 0x10 | `mpJointTable` | `u8*` |  | The list's joint numbers, one byte each. |

## Where the code reads it

- `allocData` (`rJointOrder/rJointOrder.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cJointOrder::MyDTI::newInstance` (`rJointOrder/rJointOrder.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rJointOrder/rJointOrder.cpp`)
- `getDataNum` (`rJointOrder/rJointOrder.cpp`)
- `load` (`rJointOrder/rJointOrder.cpp`)
- `loadCore` (`rJointOrder/rJointOrder.cpp`)
- `rJointOrder::loadCore` (`rJointOrder/rJointOrder.cpp`)
- `rJointOrder::loadData` (`rJointOrder/rJointOrder.cpp`)
- `save` (`derived/rJointOrder.save.cpp`)
- `~rTbl2` (`rJointOrder/rJointOrder.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rJointOrder`](../../resource-classes/animation-and-motion/rJointOrder.md)

<!-- data-model:generated end -->
