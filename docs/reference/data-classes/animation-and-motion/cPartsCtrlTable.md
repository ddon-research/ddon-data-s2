# `cPartsCtrlTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPartsCtrlTable : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPartsCtrlTable.h` |
| Reached from | [`rPartsCtrlTable`](../../resource-classes/animation-and-motion/rPartsCtrlTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mPartsKeyNo` | `s32` |  | The parts key the record is for, 0 in the one loose file. *(inferred: the name)* |
| 0xc | `mPartsDisp` | `u32[16]` |  | The display value of each of 16 parts. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cPartsCtrlTable` records: 1 record in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mPartsKeyNo` | 0x8 | 1 | 1 | `0` | `0` | `0` (1) |

## Where the code reads it

- `cpPartsCtrl::setPartsBit` (`recompilation/src/DD_ONLINE/prog/cpPartsCtrl.cpp`)
- `rPartsCtrlTable::loadData` (`recompilation/src/DD_ONLINE/prog/rPartsCtrlTable.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPartsCtrlTable`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rPartsCtrlTable`](../../resource-classes/animation-and-motion/rPartsCtrlTable.md)

<!-- data-model:generated end -->

## Sample

A file of [`rPartsCtrlTable`](../../resource-classes/animation-and-motion/rPartsCtrlTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.ptc.json`](/client/02030004-v2/EM/EM010300/obj/em/em010300/params/em010300.ptc.json).
