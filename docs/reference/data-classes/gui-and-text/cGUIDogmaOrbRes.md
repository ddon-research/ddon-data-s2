# `cGUIDogmaOrbRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGUIDogmaOrbRes : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rGUIDogmaOrb.h` |
| Reached from | [`rGUIDogmaOrb`](../../resource-classes/gui-and-text/rGUIDogmaOrb.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mElementId` | `u32` |  | The board element's id (169, 170, … in `dgmorbres_pawn_1_br1.dgm`). *(inferred: the name)* |
| 0xc | `mParamType` | `u32` |  | The kind of reward: a stat raise, an ability and so on. *(inferred: the name)* |
| 0x10 | `mParamId` | `u32` |  | The reward's id within its kind, 0 for a stat. *(inferred: the name and the values)* |
| 0x14 | `mParamValue` | `u32` |  | The reward's amount (30 for the first element). *(inferred: the name)* |
| 0x18 | `mRequireOrb` | `u32` |  | The dogma orbs the element costs. *(inferred: the name)* |
| 0x1c | `mIconNo` | `u32` |  | The icon shown. *(inferred: the name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cGUIDogmaOrbRes::MyDTI::newInstance` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `getDataNum` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `load` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `loadCore` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `rGUIDogmaOrb::loadData` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)
- `save` (`derived/rGUIDogmaOrb.save.cpp`)
- `~rTbl2` (`rGUIDogmaOrb/rGUIDogmaOrb.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rGUIDogmaOrb`](../../resource-classes/gui-and-text/rGUIDogmaOrb.md)

<!-- data-model:generated end -->
