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
| 0x14 | `mUID` | `u32` |  |  |
| 0x18 | `mPath` | `cResPath<rModel>` | 8 |  |
| 0x20 | `mRandom` | `u32` |  |  |

## Where the code reads it

- `allocData` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cCharacterEditModelPalette::MyDTI::newInstance` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `getDataNum` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `load` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `loadCore` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `rCharacterEditModelPalette::loadCore` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `rCharacterEditModelPalette::loadData` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)
- `save` (`derived/rCharacterEditModelPalette.save.cpp`)
- `~rTbl2` (`rCharacterEditModelPalette/rCharacterEditModelPalette.cpp`)

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource: [`rCharacterEditModelPalette`](../../resource-classes/game-data-tables/rCharacterEditModelPalette.md)

<!-- data-model:generated end -->
