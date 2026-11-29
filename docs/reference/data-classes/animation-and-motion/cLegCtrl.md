# `cLegCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cLegCtrl : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLegCtrl.h` |
| Reached from | [`rLegCtrl`](../../resource-classes/animation-and-motion/rLegCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mValue` | `u32` |  | An unused word; the 246 files hold no record. |

## Values

No `cLegCtrl` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `allocData` (`rLegCtrl/rLegCtrl.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cLegCtrl::MyDTI::newInstance` (`rLegCtrl/rLegCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rLegCtrl/rLegCtrl.cpp`)
- `getDataNum` (`rLegCtrl/rLegCtrl.cpp`)
- `load` (`rLegCtrl/rLegCtrl.cpp`)
- `loadCore` (`rLegCtrl/rLegCtrl.cpp`)
- `rLegCtrl::loadCore` (`rLegCtrl/rLegCtrl.cpp`)
- `rLegCtrl::loadData` (`rLegCtrl/rLegCtrl.cpp`)
- `save` (`derived/rLegCtrl.save.cpp`)
- `~rTbl2` (`rLegCtrl/rLegCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLegCtrl`](../../resource-classes/animation-and-motion/rLegCtrl.md)

<!-- data-model:generated end -->
