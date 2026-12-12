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
| 0x10 | `mComment` | `MtString` | 8 | *Not in the file:* a designer's comment. *(the load does not read it)* |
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

- `rTbl2<cWepCateResTbl>::deleteData` (`recompilation/src/DD_ONLINE/prog/rWepCateResTbl.cpp`)
- `rWepCateResTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rWepCateResTbl.cpp`)
- `sEffectExt::getEpvResourceFromWeaponCategory` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sGame::getWepCateResData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sSoundExt::getSndWepCategoryResource` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWepCateResTbl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rWepCateResTbl`](../../resource-classes/game-data-tables/rWepCateResTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rWepCateResTbl`](../../resource-classes/game-data-tables/rWepCateResTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/etc/wepCateResTbl.wcrt.json`](/client/02030004-v2/character_edit_select/etc/wepCateResTbl.wcrt.json).
