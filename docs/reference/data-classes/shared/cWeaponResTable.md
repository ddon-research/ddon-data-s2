# `cWeaponResTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeaponResTable : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeaponResTable.h` |
| Held by | `cpEquip::cEquipInfo::mpWepResData` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md), [`rWeaponResTable`](../../resource-classes/game-data-tables/rWeaponResTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mResVer` | `u16` |  | *Not in the file:* `rWeaponResTable::loadData` reads the tag and resource members only; 256 in every record. A resource version. *(inferred: the name)* |
| 0xa | `mIsCheck` | `bool` |  | *Not in the file:* `rWeaponResTable::loadData` does not read it; false in every record. |
| 0xc | `mMTag` | `u32` |  |  |
| 0x10 | `mComment` | `MtString` | 8 | *Not in the file:* a designer's comment, which `rWeaponResTable::loadData` does not read. *(inferred: the name)* |
| 0x18 | `mArcTag` | `MtString` | 8 |  |
| 0x20 | `mSex` | `u32` |  |  |
| 0x28 | `mpModelRes` | `cResPath<rModel>` | 8 |  |
| 0x30 | `mpModelRes2` | `cResPath<rModel>` | 8 |  |
| 0x38 | `mpDeformWeightMapRes` | `cResPath<rDeformWeightMap>` | 8 |  |
| 0x40 | `mpEffRes` | `cResPath<rEffectProvider>` | 8 |  |
| 0x48 | `mpSndRes` | `cResPath<rSoundRequest>` | 8 |  |
| 0x50 | `mpMontageRes` | `cResPath<rDDOModelMontage>` | 8 |  |
| 0x58 | `mpMontageRes2` | `cResPath<rDDOModelMontage>` | 8 |  |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWeaponResTable` records: 3,906 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mResVer` | 0x8 | 3,906 | 1 | `256` | `256` | `256` (3,906) |
| `mIsCheck` | 0xa | 3,906 | 1 |  |  | `false` (3,906) |
| `mMTag` | 0xc | 3,906 | 1,367 | `0` | `1394` | `1` (4), `10` (4), `100` (4) |
| `mSex` | 0x20 | 3,906 | 3 | `0` | `2` | `0` (1,488), `1` (1,212), `2` (1,206) |

## Where the code reads it

- `cPlayerLoadManager::createProtectorEx` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::createWeaponEx` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::getWeaponArcTagEx` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::setProtectorSeType` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cpEquip::changeArmor` (`recompilation/src/DD_ONLINE/prog/cpEquip.cpp`)
- `cpEquip::changeWeapon` (`recompilation/src/DD_ONLINE/prog/cpEquip.cpp`)
- `rTbl2<cWeaponResTable>::deleteData` (`recompilation/src/DD_ONLINE/prog/rWeaponResTable.cpp`)
- `rWeaponResTable::loadData` (`recompilation/src/DD_ONLINE/prog/rWeaponResTable.cpp`)
- `sEventManager::setTagIdHaveOM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sGame::createWepResIndex` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getWepResData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sSoundExt::getSndWepResource` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeaponResTable`, which the export leaves out
- `uArmor::createArmorModel` (`recompilation/src/DD_ONLINE/prog/uArmor.cpp`)
- `uArmor::createArmorModelHumanEnemy` (`recompilation/src/DD_ONLINE/prog/uArmor.cpp`)
- `uDDOActorModelPl::createGunUnit` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uDDOActorModelPl::initWeapon` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelPl.cpp`)
- `uMockUpModel::requestLoadEquipCore` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uWeapon::createWeaponModel` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)
- `uWeapon::createWeaponModelCore` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)
- `uWeapon::getNpcItemArcTag` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)

## Related

- Base: `MtObject`
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md), [`rWeaponResTable`](../../resource-classes/game-data-tables/rWeaponResTable.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
