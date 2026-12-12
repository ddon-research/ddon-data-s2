# `cLegCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cLegCtrl : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLegCtrl.h` |
| Reached from | [`rLegCtrl`](../../resource-classes/animation-and-motion/rLegCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mValue` | `u32` |  | An unused word; the 246 files hold no record. |

## Values

The reconstruction's own `load` ran over 246 files of the resource classes that hold `cLegCtrl`; no value of `cLegCtrl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rLegCtrl::loadCore` (`recompilation/src/DD_ONLINE/prog/rLegCtrl.cpp`)
- `rLegCtrl::loadData` (`recompilation/src/DD_ONLINE/prog/rLegCtrl.cpp`)
- `rTbl2<cLegCtrl>::allocData` (`recompilation/src/DD_ONLINE/prog/rLegCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLegCtrl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rLegCtrl`](../../resource-classes/animation-and-motion/rLegCtrl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLegCtrl`](../../resource-classes/animation-and-motion/rLegCtrl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/ik/em010100.leg_ctrl.json).
