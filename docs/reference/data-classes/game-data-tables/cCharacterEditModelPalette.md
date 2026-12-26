# `cCharacterEditModelPalette`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditModelPalette : cCharacterEditPaletteBase : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.h` |
| Reached from | [`rCharacterEditModelPalette`](../../resource-classes/game-data-tables/rCharacterEditModelPalette.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x14 | `mUID` | `u32` |  | The entry's id within its palette, 0 to 2023 (the hair or beard number) *(inferred from the name)*. |
| 0x18 | `mPath` | `cResPath<rModel>` | 8 | The model of the hair or beard, a [rModel](../../resource-classes/model-and-mesh/rModel.md) path. |
| 0x20 | `mRandom` | `u32` |  | Whether the random button may pick it, 0 to 3 *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditModelPalette` records: 268 records in 6 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 268 | 119 | `0` | `2023` | `0` (5), `1` (5), `10` (5) |
| `mRandom` | 0x20 | 268 | 4 | `0` | `3` | `0` (200), `1` (40), `2` (24) |

## Where the code reads it

- `cpCharacterEdit::findModelPalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rCharacterEditModelPalette::loadCore` (`recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.cpp`)
- `rCharacterEditModelPalette::loadData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.cpp`)
- `rTbl2<cCharacterEditModelPalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditModelPalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource class: [`rCharacterEditModelPalette`](../../resource-classes/game-data-tables/rCharacterEditModelPalette.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEditModelPalette`](../../resource-classes/game-data-tables/rCharacterEditModelPalette.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/np/npc_beard.edt_mod_pal.json).
