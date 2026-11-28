# `cNodeParam<rGrass::cCluster>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNodeParam<rGrass::cCluster> : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/XFramework/cBVHGrass.h` |
| Held by | `cTree<rGrass::cCluster>::cNode::mpParam` |
| Reached from | [`rGrass`](../../resource-classes/stage-and-map/rGrass.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpData` | `rGrass::cCluster*` |  |  |
| 0x10 | `mAABB` | `MtAABB` | 32 |  |
| 0x30 | `mMode` | `u8` |  |  |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- Base: `MtObject`
- The resource: [`rGrass`](../../resource-classes/stage-and-map/rGrass.md)

<!-- data-model:generated end -->
