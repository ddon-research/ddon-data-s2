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

- `allocData` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cCharacterEditPresetPalette::MyDTI::newInstance` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `getDataNum` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `load` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `loadCore` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `rCharacterEditPresetPalette::loadCore` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `rCharacterEditPresetPalette::loadData` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)
- `save` (`derived/rCharacterEditPresetPalette.save.cpp`)
- `~rTbl2` (`rCharacterEditPresetPalette/rCharacterEditPresetPalette.cpp`)

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource: [`rCharacterEditPresetPalette`](../../resource-classes/game-data-tables/rCharacterEditPresetPalette.md)

<!-- data-model:generated end -->
