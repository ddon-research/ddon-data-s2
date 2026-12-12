# `cCharacterEditPaletteBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditPaletteBase : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cCharacterEditPaletteBase.h` |
| Reached from | [`rCharacterEditColorDef`](../../resource-classes/game-data-tables/rCharacterEditColorDef.md), [`rCharacterEditModelPalette`](../../resource-classes/game-data-tables/rCharacterEditModelPalette.md), [`rCharacterEditPresetPalette`](../../resource-classes/game-data-tables/rCharacterEditPresetPalette.md), [`rCharacterEditTexturePalette`](../../resource-classes/game-data-tables/rCharacterEditTexturePalette.md), [`rCharacterEditVoicePalette`](../../resource-classes/game-data-tables/rCharacterEditVoicePalette.md), [`rEquipPresetPalette`](../../resource-classes/game-data-tables/rEquipPresetPalette.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIconNo` | `u32` |  | The entry's icon in the edit screen *(inferred from the name)*. |
| 0xc | `mReleaseVersion` | `u32` |  | The game version in which the entry becomes available *(inferred from the name)*. |
| 0x10 | `mFlag` | `u32` |  | Entry flags *(inferred from the name)*. |

## Values

The reconstruction's own `load` ran over 26 files of the resource classes that hold `cCharacterEditPaletteBase`; no value of `cCharacterEditPaletteBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditModelPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEquipPresetPalette`, which the export leaves out

## Related

- Base: `MtObject`
- The resource classes: [`rCharacterEditColorDef`](../../resource-classes/game-data-tables/rCharacterEditColorDef.md), [`rCharacterEditModelPalette`](../../resource-classes/game-data-tables/rCharacterEditModelPalette.md), [`rCharacterEditPresetPalette`](../../resource-classes/game-data-tables/rCharacterEditPresetPalette.md), [`rCharacterEditTexturePalette`](../../resource-classes/game-data-tables/rCharacterEditTexturePalette.md), [`rCharacterEditVoicePalette`](../../resource-classes/game-data-tables/rCharacterEditVoicePalette.md), [`rEquipPresetPalette`](../../resource-classes/game-data-tables/rEquipPresetPalette.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEditColorDef`](../../resource-classes/game-data-tables/rCharacterEditColorDef.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/color_hair.edt_color_def.json).
