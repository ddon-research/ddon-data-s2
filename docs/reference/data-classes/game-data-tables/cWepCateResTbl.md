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
| 0x8 | `mCategory` | `u32` |  | The weapon category, 1 to 14 (`SWORD`, `SHIELD`, `GREATSWORD`, `GREATSHIELD`, `ROD`, `DAGGER`, `BOW`, `MAGICK_GAUNTLET`, ...). *(names: the enum through ddon-extractor)* |
| 0x10 | `mComment` | `MtString` | 8 | A designer's comment; not read from the file. *(the load does not read it)* |
| 0x18 | `mArcTag` | `MtString` | 8 | The category's archive tag, `wep300` to `wep313`. *(values)* |
| 0x20 | `mpEffRes` | `cResPath<rEffectProvider>` | 8 | The category's shared effect provider. *(DWARF type)* |
| 0x28 | `mpSndRes` | `cResPath<rSoundRequest>` | 8 | The category's shared sound request. *(DWARF type)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWepCateResTbl` records: 28 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCategory` | 0x8 | 28 | 14 | `1` | `14` | `1` (2), `10` (2), `11` (2) |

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
