# `cWeaponResTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeaponResTable : MtObject` |
| Size | 96 bytes (0x60), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeaponResTable.h` |
| Held by | `cpEquip::cEquipInfo::mpWepResData` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md), [`rWeaponResTable`](../../resource-classes/game-data-tables/rWeaponResTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mResVer` | `u16` |  |  |
| 0xa | `mIsCheck` | `bool` |  |  |
| 0xc | `mMTag` | `u32` |  |  |
| 0x10 | `mComment` | `MtString` | 8 |  |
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

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWeaponResTable` records: 3906 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mResVer` | 0x8 | 3906 | 1 | `256` | `256` | `256` (3906) |
| `mIsCheck` | 0xa | 3906 | 1 |  |  | `false` (3906) |
| `mMTag` | 0xc | 3906 | 1367 | `0` | `1394` | `1` (4), `10` (4), `100` (4) |
| `mSex` | 0x20 | 3906 | 3 | `0` | `2` | `0` (1488), `1` (1212), `2` (1206) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cPlayerLoadManager::createProtectorEx` (`shared/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::createWeaponEx` (`shared/cPlayerLoadManager.cpp`)
- `cPlayerLoadManager::getWeaponArcTagEx` (`shared/cPlayerLoadManager.cpp`)
- `cWeaponResTable::MyDTI::newInstance` (`rWeaponResTable/rWeaponResTable.cpp`)
- `cpEquip::changeWeapon` (`shared/cpEquip.cpp`)
- `deleteData` (`rWeaponResTable/rWeaponResTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rWeaponResTable/rWeaponResTable.cpp`)
- `getDataNum` (`rWeaponResTable/rWeaponResTable.cpp`)
- `load` (`rWeaponResTable/rWeaponResTable.cpp`)
- `loadCore` (`rWeaponResTable/rWeaponResTable.cpp`)
- `rWeaponResTable::loadData` (`rWeaponResTable/rWeaponResTable.cpp`)
- `sGame::getWepResData` (`shared/sGame.cpp`)
- `sSoundExt::getSndWepResource` (`shared/sSoundExt.cpp`)
- `save` (`derived/rWeaponResTable.save.cpp`)
- `uArmor::createArmorModel` (`shared/uArmor.cpp`)
- `uArmor::createArmorModelHumanEnemy` (`shared/uArmor.cpp`)
- `uWeapon::createWeaponModel` (`shared/uWeapon.cpp`)
- `uWeapon::createWeaponModelCore` (`shared/uWeapon.cpp`)
- `uWeapon::getNpcItemArcTag` (`shared/uWeapon.cpp`)
- `~rTbl2` (`rWeaponResTable/rWeaponResTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)
- The resource: [`rWeaponResTable`](../../resource-classes/game-data-tables/rWeaponResTable.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).
