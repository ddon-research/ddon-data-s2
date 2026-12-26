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
| 0x8 | `mColorNo` | `u32` |  | *Not in the file:* `rEmblemColorTable::loadData` reads the colour only; 0 in every record. The colour's number. *(inferred: the name)* |
| 0xc | `mColor` | `MtColor` | 4 | The colour (RGBA). *(inferred: the type)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEmblemColorTable` records: 32 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mColorNo` | 0x8 | 32 | 1 | `0` | `0` | `0` (32) |

## Where the code reads it

- `rEmblemColorTable::loadData` (`recompilation/src/DD_ONLINE/prog/rEmblemColorTable.cpp`)
- `sGUIExt::getClanEmblemColor` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEmblemColorTable`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rEmblemColorTable`](../../resource-classes/gui-and-text/rEmblemColorTable.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Clans](../../../explanation/features/clans.md).

## Sample

A file of [`rEmblemColorTable`](../../resource-classes/gui-and-text/rEmblemColorTable.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/menu_cmn/ui/02_clan/emblemColorTable.ect.json`](/client/02030004-v2/ui/menu_cmn/ui/02_clan/emblemColorTable.ect.json).
