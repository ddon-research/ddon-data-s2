# `cEmblemColorTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmblemColorTable : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmblemColorTable.h` |
| Reached from | [`rEmblemColorTable`](../../resource-classes/gui-and-text/rEmblemColorTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mColorNo` | `u32` |  | The colour's number. *(inferred: the name)* |
| 0xc | `mColor` | `MtColor` | 4 | The colour (RGBA). *(inferred: the type)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmblemColorTable` records: 32 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mColorNo` | 0x8 | 32 | 1 | `0` | `0` | `0` (32) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmblemColorTable::MyDTI::newInstance` (`rEmblemColorTable/rEmblemColorTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmblemColorTable/rEmblemColorTable.cpp`)
- `getDataNum` (`rEmblemColorTable/rEmblemColorTable.cpp`)
- `load` (`rEmblemColorTable/rEmblemColorTable.cpp`)
- `loadCore` (`rEmblemColorTable/rEmblemColorTable.cpp`)
- `rEmblemColorTable::loadData` (`rEmblemColorTable/rEmblemColorTable.cpp`)
- `save` (`derived/rEmblemColorTable.save.cpp`)
- `~rTbl2` (`rEmblemColorTable/rEmblemColorTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmblemColorTable`](../../resource-classes/gui-and-text/rEmblemColorTable.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Clans](../../../explanation/features/clans.md).
