# `cCharacterEditColorDef`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditColorDef : cCharacterEditPaletteBase : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditColorDef.h` |
| Reached from | [`rCharacterEditColorDef`](../../resource-classes/game-data-tables/rCharacterEditColorDef.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x14 | `mUse` | `bool` |  | The colour is offered *(inferred from the name)*; true in all 315 rows. |
| 0x20 | `mColor` | `MtVector4` | 16 | The colour applied to the model, RGBA as floats *(inferred: the name and type)*. |
| 0x30 | `mUIColor` | `MtColor` | 4 | The colour of the swatch in the edit screen *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditColorDef` records: 315 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUse` | 0x14 | 315 | 1 |  |  | `true` (315) |

## Where the code reads it

- `rCharacterEditColorDef::loadData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditColorDef.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditColorDef`, which the export leaves out

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource class: [`rCharacterEditColorDef`](../../resource-classes/game-data-tables/rCharacterEditColorDef.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEditColorDef`](../../resource-classes/game-data-tables/rCharacterEditColorDef.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def.json).
