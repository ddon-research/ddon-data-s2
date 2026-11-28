# `cTree<rGrass::cCluster>::cNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cTree<rGrass::cCluster>::cNode` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/XFramework/cBVHGrass.h` |
| Held by | `cTree<rGrass::cCluster>::mpRoot`, `cTree<rGrass::cCluster>::cNode::mpLeft`, `cTree<rGrass::cCluster>::cNode::mpRight` |
| Reached from | [`rGrass`](../../resource-classes/stage-and-map/rGrass.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpParam` | `cNodeParam<rGrass::cCluster>*` |  | The node's cluster and box. |
| 0x10 | `mpRight` | `cTree<rGrass::cCluster>::cNode*` |  | The right child. |
| 0x18 | `mpLeft` | `cTree<rGrass::cCluster>::cNode*` |  | The left child. |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rGrass`](../../resource-classes/stage-and-map/rGrass.md)

<!-- data-model:generated end -->
