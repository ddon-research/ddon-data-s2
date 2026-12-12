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

The reconstruction's own `load` ran over 429 files of the resource classes that hold `cNodeParam<rGrass::cCluster>`; no value of `cNodeParam<rGrass::cCluster>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rGrass`](../../resource-classes/stage-and-map/rGrass.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGrass`](../../resource-classes/stage-and-map/rGrass.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs.json`](/client/02030004-v2/stage/st0100/st0100_22/scr/fd/model/grass/ja011_00.grs.json).
