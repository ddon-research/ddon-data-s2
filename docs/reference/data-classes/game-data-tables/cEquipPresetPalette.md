# `cEquipPresetPalette`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEquipPresetPalette : cCharacterEditPaletteBase : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEquipPresetPalette.h` |
| Reached from | [`rEquipPresetPalette`](../../resource-classes/game-data-tables/rEquipPresetPalette.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x14 | `mPresetTagID` | `u32` |  | The preset's tag, a 32-bit hash *(inferred: the values are spread over 0 to 4.28e9)*. |
| 0x18 | `mPresetOption` | `u32` |  | The preset's option, 0 to 2 *(inferred from the name)*. |
| 0x1c | `mIconID` | `u32` |  | The preset's icon, 1 to 5 *(inferred from the name)*. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEquipPresetPalette::MyDTI::newInstance` (`rEquipPresetPalette/rEquipPresetPalette.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEquipPresetPalette/rEquipPresetPalette.cpp`)
- `getDataNum` (`rEquipPresetPalette/rEquipPresetPalette.cpp`)
- `load` (`rEquipPresetPalette/rEquipPresetPalette.cpp`)
- `loadCore` (`rEquipPresetPalette/rEquipPresetPalette.cpp`)
- `rEquipPresetPalette::loadData` (`rEquipPresetPalette/rEquipPresetPalette.cpp`)
- `save` (`derived/rEquipPresetPalette.save.cpp`)
- `~rTbl2` (`rEquipPresetPalette/rEquipPresetPalette.cpp`)

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource: [`rEquipPresetPalette`](../../resource-classes/game-data-tables/rEquipPresetPalette.md)

<!-- data-model:generated end -->
