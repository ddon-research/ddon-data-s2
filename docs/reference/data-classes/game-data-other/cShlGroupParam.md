# `cShlGroupParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShlGroupParam : MtObject` |
| Size | 104 bytes (0x68), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rShlParamList.h` |
| Held by | `cShlParamBase::pGroupParam` |
| Reached from | [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mShlList` | `MtArray` | 32 | The projectiles of the group. *(inferred: the name)* |
| 0x28 | `name` | `MtString` | 8 | The group's name. *(inferred: the name)* |
| 0x30 | `epvPath` | `MtString[2]` | 16 | Two effect-provider paths. *(inferred: the name)* |
| 0x40 | `sePath` | `MtString[2]` | 16 | Two sound-request paths. *(inferred: the name)* |
| 0x50 | `colPath` | `MtString` | 8 | The collision data's path. *(inferred: the name)* |
| 0x58 | `ddoVersion` | `u32` |  | The data's version. *(inferred: the name)* |
| 0x5c | `seOption` | `u32` |  | Sound options. *(inferred: the name)* |
| 0x60 | `isNoArc` | `bool` |  | The resources are loose, not in an archive. *(inferred: the name)* |

## Values

No `cShlGroupParam` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cShlGroupParam::MyDTI::newInstance` (`rShlParamList/rShlParamList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md)

<!-- data-model:generated end -->
