# `cCharacterEditVoicePalette`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditVoicePalette : cCharacterEditPaletteBase : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.h` |
| Reached from | [`rCharacterEditVoicePalette`](../../resource-classes/game-data-tables/rCharacterEditVoicePalette.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x14 | `mUID` | `u32` |  | The voice's number, 1 to 12 *(inferred from the name)*. |
| 0x18 | `mVoiceFlag` | `u32` |  | Voice flags, 0 or 3 *(inferred from the name)*. |
| 0x1c | `mNameIndex` | `u16` |  | The voice's name, an index into the edit screen's messages; 0 for none *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditVoicePalette` records: 42 records in 4 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUID` | 0x14 | 42 | 12 | `1` | `12` | `1` (4), `2` (4), `3` (4) |
| `mVoiceFlag` | 0x18 | 42 | 2 | `0` | `3` | `0` (30), `3` (12) |
| `mNameIndex` | 0x1c | 42 | 13 | `0` | `12` | `0` (30), `1` (1), `10` (1) |

## Where the code reads it

- `rCharacterEditVoicePalette::loadCore` (`recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.cpp`)
- `rCharacterEditVoicePalette::loadData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.cpp`)
- `rTbl2<cCharacterEditVoicePalette>::allocData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditVoicePalette.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditVoicePalette`, which the export leaves out
- `uGUICharacterEdit::resetVoiceIdx` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource class: [`rCharacterEditVoicePalette`](../../resource-classes/game-data-tables/rCharacterEditVoicePalette.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCharacterEditVoicePalette`](../../resource-classes/game-data-tables/rCharacterEditVoicePalette.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/palette/common/hm_f.edt_voice_pal.json).
