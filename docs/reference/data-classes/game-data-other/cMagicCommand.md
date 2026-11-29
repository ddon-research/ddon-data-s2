# `cMagicCommand`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMagicCommand : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMagicCommand.h` |
| Held by | `cMagicCommandList::mMagicCommandListEasy`, `cMagicCommandList::mMagicCommandListHard`, `cMagicCommandList::mMagicCommandListNormal` |
| Reached from | [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDegree` | `f32` |  | One stick direction in degrees, 0 to 360 (337, 180, …). *(inferred: the name and the values)* |

## Values

No `cMagicCommand` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cMagicCommand::MyDTI::newInstance` (`rMagicCommandList/rMagicCommand.cpp`)
- `cMagicCommandList::exportBinary` (`rMagicCommandList/rMagicCommand.cpp`)
- `cMagicCommandList::importBinary` (`rMagicCommandList/rMagicCommand.cpp`)
- `~MtTypedArray` (`rMagicCommandList/rMagicCommand.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md)

<!-- data-model:generated end -->
