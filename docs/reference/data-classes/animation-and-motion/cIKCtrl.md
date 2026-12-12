# `cIKCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cIKCtrl : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rIKCtrl.h` |
| Reached from | [`rIKCtrl`](../../resource-classes/animation-and-motion/rIKCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDummy` | `u32` |  | An unused word; the 260 files hold no record. |

## Enums

### `cIKCtrl::TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_ARM` | 0 |  |
| `TYPE_LEG` | 1 |  |

## Values

The reconstruction's own `load` ran over 260 files of the resource classes that hold `cIKCtrl`; no value of `cIKCtrl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rIKCtrl::loadCore` (`recompilation/src/DD_ONLINE/prog/rIKCtrl.cpp`)
- `rIKCtrl::loadData` (`recompilation/src/DD_ONLINE/prog/rIKCtrl.cpp`)
- `rTbl2<cIKCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rIKCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rIKCtrl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rIKCtrl`](../../resource-classes/animation-and-motion/rIKCtrl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rIKCtrl`](../../resource-classes/animation-and-motion/rIKCtrl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.ikctrl.json).
