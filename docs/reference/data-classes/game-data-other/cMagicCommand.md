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

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cMagicCommand`; no value of `cMagicCommand` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cMagicCommandList::exportBinary` (`recompilation/src/DD_ONLINE/prog/rMagicCommand.cpp`)
- `cMagicCommandList::importBinary` (`recompilation/src/DD_ONLINE/prog/rMagicCommand.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMagicCommandList`](../../resource-classes/game-data-other/rMagicCommandList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc.json`](/client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/chantcommand.mgcc.json).
