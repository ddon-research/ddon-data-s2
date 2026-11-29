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

- `allocData` (`shared/rTbl2.cpp`)
- `cPartsCtrlTable::MyDTI::newInstance` (`rPartsCtrlTable/rPartsCtrlTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rPartsCtrlTable/rPartsCtrlTable.cpp`)
- `getDataNum` (`rPartsCtrlTable/rPartsCtrlTable.cpp`)
- `load` (`rPartsCtrlTable/rPartsCtrlTable.cpp`)
- `loadCore` (`rPartsCtrlTable/rPartsCtrlTable.cpp`)
- `rPartsCtrlTable::loadData` (`rPartsCtrlTable/rPartsCtrlTable.cpp`)
- `save` (`derived/rPartsCtrlTable.save.cpp`)
- `~rTbl2` (`rPartsCtrlTable/rPartsCtrlTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rPartsCtrlTable`](../../resource-classes/animation-and-motion/rPartsCtrlTable.md)

<!-- data-model:generated end -->
