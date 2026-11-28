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

## Where the code reads it

- `allocData` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cCharacterEditTexturePalette::MyDTI::newInstance` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `getDataNum` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `load` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `loadCore` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `rCharacterEditTexturePalette::loadCore` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `rCharacterEditTexturePalette::loadData` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)
- `save` (`derived/rCharacterEditTexturePalette.save.cpp`)
- `~rTbl2` (`rCharacterEditTexturePalette/rCharacterEditTexturePalette.cpp`)

## Related

- Base: [`cCharacterEditPaletteBase`](cCharacterEditPaletteBase.md)
- The resource: [`rCharacterEditTexturePalette`](../../resource-classes/game-data-tables/rCharacterEditTexturePalette.md)

<!-- data-model:generated end -->
