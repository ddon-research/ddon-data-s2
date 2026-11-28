# `cWepCateResTbl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWepCateResTbl : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWepCateResTbl.h` |
| Reached from | [`rWepCateResTbl`](../../resource-classes/game-data-tables/rWepCateResTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCategory` | `u32` |  |  |
| 0x10 | `mComment` | `MtString` | 8 |  |
| 0x18 | `mArcTag` | `MtString` | 8 |  |
| 0x20 | `mpEffRes` | `cResPath<rEffectProvider>` | 8 |  |
| 0x28 | `mpSndRes` | `cResPath<rSoundRequest>` | 8 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `deleteData` (`rWepCateResTbl/rWepCateResTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rWepCateResTbl/rWepCateResTbl.cpp`)
- `getDataNum` (`rWepCateResTbl/rWepCateResTbl.cpp`)
- `load` (`rWepCateResTbl/rWepCateResTbl.cpp`)
- `loadCore` (`rWepCateResTbl/rWepCateResTbl.cpp`)
- `rWepCateResTbl::loadData` (`rWepCateResTbl/rWepCateResTbl.cpp`)
- `sEffectExt::getEpvResourceFromWeaponCategory` (`shared/sEffectExt.cpp`)
- `sGame::getWepCateResData` (`shared/sGame.cpp`)
- `sSoundExt::getSndWepCategoryResource` (`shared/sSoundExt.cpp`)
- `save` (`derived/rWepCateResTbl.save.cpp`)
- `~rTbl2` (`rWepCateResTbl/rWepCateResTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rWepCateResTbl`](../../resource-classes/game-data-tables/rWepCateResTbl.md)

<!-- data-model:generated end -->
