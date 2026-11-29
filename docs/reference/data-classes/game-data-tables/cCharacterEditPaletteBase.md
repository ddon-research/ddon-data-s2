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

No `cCharacterEditPaletteBase` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `save` (`derived/rCharacterEditModelPalette.save.cpp`)
- `save` (`derived/rCharacterEditPresetPalette.save.cpp`)
- `save` (`derived/rCharacterEditTexturePalette.save.cpp`)
- `save` (`derived/rCharacterEditVoicePalette.save.cpp`)
- `save` (`derived/rEquipPresetPalette.save.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharacterEditColorDef`](../../resource-classes/game-data-tables/rCharacterEditColorDef.md)
- The resource: [`rCharacterEditModelPalette`](../../resource-classes/game-data-tables/rCharacterEditModelPalette.md)
- The resource: [`rCharacterEditPresetPalette`](../../resource-classes/game-data-tables/rCharacterEditPresetPalette.md)
- The resource: [`rCharacterEditTexturePalette`](../../resource-classes/game-data-tables/rCharacterEditTexturePalette.md)
- The resource: [`rCharacterEditVoicePalette`](../../resource-classes/game-data-tables/rCharacterEditVoicePalette.md)
- The resource: [`rEquipPresetPalette`](../../resource-classes/game-data-tables/rEquipPresetPalette.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).
