# `cCharacterEditPresetPalette`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditPresetPalette : cCharacterEditPaletteBase : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.h` |
| Reached from | [`rCharacterEditPresetPalette`](../../resource-classes/game-data-tables/rCharacterEditPresetPalette.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x14 | `mUID` | `u32` |  | The preset's id, 0 to 35 *(inferred from the name)*. |
| 0x18 | `mPath` | `cResPath<rFacialEditJointPreset>` | 8 | The eye, nose or mouth preset, a joint preset of the facial editor (`rFacialEditJointPreset`). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditPresetPalette` records: 84 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 84 | 36 | `0` | `35` | `0` (3), `1` (3), `10` (3) |

## Where the code reads it

- `cpCharacterEdit::findPresetPalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rCharacterEditPresetPalette::loadCore` (`recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.cpp`)
- `rCharacterEditPresetPalette::loadData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.cpp`)
- `rTbl2<cCharacterEditPresetPalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditPresetPalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditPresetPalette`, which the export leaves out

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource class: [`rCharacterEditPresetPalette`](../../resource-classes/game-data-tables/rCharacterEditPresetPalette.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCharacterEditPresetPalette`](../../resource-classes/game-data-tables/rCharacterEditPresetPalette.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/preset_eye.edt_pset_pal.json).
