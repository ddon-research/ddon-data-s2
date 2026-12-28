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

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cMagicCommandList`; no value of `cMagicCommandList` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpChantCommand::getPoint` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- `cpChantCommand::getPointNum` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- `rMagicCommandList::getMagicCommandList` (`recompilation/src/DD_ONLINE/prog/rMagicCommand.cpp`)
- `rMagicCommandList::load` (`recompilation/src/DD_ONLINE/prog/rMagicCommand.cpp`)
- `rMagicCommandList::save` (`recompilation/src/DD_ONLINE/prog/rMagicCommand.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample

A file of [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc.json`](/client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc.json).
