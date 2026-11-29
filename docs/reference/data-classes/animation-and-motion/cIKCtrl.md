# `cIKCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cIKCtrl : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rIKCtrl.h` |
| Reached from | [`rIKCtrl`](../../resource-classes/animation-and-motion/rIKCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDummy` | `u32` |  | An unused word; the 260 files hold no record. |

## Enums

### `cIKCtrl::TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_ARM` | 0 |  |
| `TYPE_LEG` | 1 |  |

## Values

No `cIKCtrl` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `allocData` (`rIKCtrl/rIKCtrl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cIKCtrl::MyDTI::newInstance` (`rIKCtrl/rIKCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rIKCtrl/rIKCtrl.cpp`)
- `getDataNum` (`rIKCtrl/rIKCtrl.cpp`)
- `load` (`rIKCtrl/rIKCtrl.cpp`)
- `loadCore` (`rIKCtrl/rIKCtrl.cpp`)
- `rIKCtrl::loadCore` (`rIKCtrl/rIKCtrl.cpp`)
- `rIKCtrl::loadData` (`rIKCtrl/rIKCtrl.cpp`)
- `save` (`derived/rIKCtrl.save.cpp`)
- `~rTbl2` (`rIKCtrl/rIKCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rIKCtrl`](../../resource-classes/animation-and-motion/rIKCtrl.md)

<!-- data-model:generated end -->
