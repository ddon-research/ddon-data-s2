# `cCharacterEditTexturePalette`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditTexturePalette : cCharacterEditPaletteBase : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.h` |
| Reached from | [`rCharacterEditTexturePalette`](../../resource-classes/game-data-tables/rCharacterEditTexturePalette.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x14 | `mUID` | `u32` |  | The entry's id, 0 to 126 *(inferred from the name)*. |
| 0x18 | `mPath` | `cResPath<rTexture>` | 8 | The make-up, scar or eyebrow texture, an [rTexture](../../resource-classes/texture-and-material/rTexture.md) path. |
| 0x20 | `mRandom` | `u32` |  | Whether the random button may pick it (0 or 2) *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditTexturePalette` records: 186 records in 7 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 186 | 55 | `0` | `126` | `0` (7), `1` (4), `10` (4) |
| `mRandom` | 0x20 | 186 | 2 | `0` | `2` | `0` (172), `2` (14) |

## Where the code reads it

- `cpCharacterEdit::findTexturePalette` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rCharacterEditTexturePalette::loadCore` (`recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.cpp`)
- `rCharacterEditTexturePalette::loadData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.cpp`)
- `rTbl2<cCharacterEditTexturePalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditTexturePalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditTexturePalette`, which the export leaves out

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource class: [`rCharacterEditTexturePalette`](../../resource-classes/game-data-tables/rCharacterEditTexturePalette.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCharacterEditTexturePalette`](../../resource-classes/game-data-tables/rCharacterEditTexturePalette.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/eyebrow.edt_tex_pal.json).
