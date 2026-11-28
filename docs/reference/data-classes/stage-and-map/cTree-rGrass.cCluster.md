# `cTree<rGrass::cCluster>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cTree<rGrass::cCluster>` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/XFramework/cBVHGrass.h` |
| Held by | `rGrass::mCluster` |
| Reached from | [`rGrass`](../../resource-classes/stage-and-map/rGrass.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mParamNum` | `u32` |  | How many clusters the tree holds. |
| 0x10 | `mpRoot` | `cTree<rGrass::cCluster>::cNode*` |  | The tree's root. |
| 0x18 | `mParams` | `MtArray` | 32 | The node parameters. |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rGrass`](../../resource-classes/stage-and-map/rGrass.md)

<!-- data-model:generated end -->
