# `cMagicCommandList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMagicCommandList : MtObject` |
| Size | 104 bytes (0x68), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMagicCommand.h` |
| Held by | `rMagicCommandList::mMagicCommandList` |
| Reached from | [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMagicCommandListEasy` | `MtTypedArray<cMagicCommand>` | 32 | The inputs on easy: 3 for the second command. *(values)* |
| 0x28 | `mMagicCommandListNormal` | `MtTypedArray<cMagicCommand>` | 32 | The inputs on normal: 5. *(values)* |
| 0x48 | `mMagicCommandListHard` | `MtTypedArray<cMagicCommand>` | 32 | The inputs on hard: 7. *(values)* |

## Values

No `cMagicCommandList` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cMagicCommandList::MyDTI::newInstance` (`rMagicCommandList/rMagicCommand.cpp`)
- `rMagicCommandList::getMagicCommandList` (`rMagicCommandList/rMagicCommand.cpp`)
- `rMagicCommandList::load` (`rMagicCommandList/rMagicCommand.cpp`)
- `rMagicCommandList::save` (`rMagicCommandList/rMagicCommand.cpp`)
- `~MtTypedArray` (`rMagicCommandList/rMagicCommand.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).
