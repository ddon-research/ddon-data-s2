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

No `cFSMRelate` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cFSMRelate::MyDTI::newInstance` (`shared/cFSMRelate.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLayout`](../../resource-classes/stage-and-map/rLayout.md)

<!-- data-model:generated end -->
