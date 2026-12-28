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

The reconstruction's own `load` ran over 329 files of the resource classes that hold `cShlGroupParam`; no value of `cShlGroupParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rShlParamList::getParam` (`recompilation/src/DD_ONLINE/prog/rShlParamList.cpp`)
- `uDDOModel::registShlParamList` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uDDOModel::setCommonShlParamList` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uDDOModel::setShlParamList` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010103/obj/em/em010103/params/em_010103_00.shl.json`](/client/02030004-v2/EM/EM010103/obj/em/em010103/params/em_010103_00.shl.json).
