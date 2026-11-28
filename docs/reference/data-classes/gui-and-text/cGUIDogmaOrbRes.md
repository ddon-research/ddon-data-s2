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
| 0x8 | `mElementId` | `u32` |  |  |
| 0xc | `mParamType` | `u32` |  |  |
| 0x10 | `mParamId` | `u32` |  |  |
| 0x14 | `mParamValue` | `u32` |  |  |
| 0x18 | `mRequireOrb` | `u32` |  |  |
| 0x1c | `mIconNo` | `u32` |  |  |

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
