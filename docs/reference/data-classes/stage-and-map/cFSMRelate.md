# `cFSMRelate`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFSMRelate : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cFSMRelate.h` |
| Held by | `cSetInfoNpc::mFsmResource` |
| Reached from | [`rLayout`](../../resource-classes/stage-and-map/rLayout.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mFSMName` | `MtString` | 8 | The FSM script's name *(inferred: the name)*. |
| 0x10 | `mFSMType` | `u8` |  | The FSM's type *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 13,648 files of the resource classes that hold `cFSMRelate`; no value of `cFSMRelate` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cScenarioArg_BootFSM::callback` (`recompilation/src/DD_ONLINE/prog/cScenarioElement.cpp`)
- `cScenarioArg_BootFSM::operator=` (`recompilation/src/DD_ONLINE/prog/cScenarioElement.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rLayout`](../../resource-classes/stage-and-map/rLayout.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayout`](../../resource-classes/stage-and-map/rLayout.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00m00n_s04.lot.json).
