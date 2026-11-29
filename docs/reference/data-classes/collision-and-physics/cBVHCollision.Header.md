# `cBVHCollision::Header`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::Header` |
| Size | 64 bytes (0x40), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mHeader` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | The tree's magic *(inferred: the name)*. |
| 0x4 | `version` | `u32` |  | The tree's version. |
| 0x8 | `type` | `u32` |  | Which node form follows: binary, optimised binary or quad *(inferred: the three roots)*. |
| 0x10 | `aabb` | `MtAABB` | 32 | The box around the tree. |
| 0x30 | `NodeNum` | `u32` |  | How many nodes. |
| 0x34 | `LeafNum` | `u32` |  | How many leaves. |
| 0x38 | `FlgBasicAllocedMultiple` | `bool` |  | The basic nodes were allocated as one block *(inferred: the name)*. |
| 0x39 | `FlgNodeOutsideAllocateMemory` | `bool` |  | The nodes live in memory the owner gave *(inferred: the name; `rCollision`'s one buffer)*. |

## Values

No `cBVHCollision::Header` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `save` (`derived/rCollision.save.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
