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
| 0x8 | `mpData` | `rGrass::cCluster*` |  | The cluster. |
| 0x10 | `mAABB` | `MtAABB` | 32 | Its box. |
| 0x30 | `mMode` | `u8` |  | The node's mode *(inferred: the name)*. |

## Values

No `cNodeParam<rGrass::cCluster>` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- Base: `MtObject`
- The resource: [`rGrass`](../../resource-classes/stage-and-map/rGrass.md)

<!-- data-model:generated end -->
