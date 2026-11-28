# `cHumanEnemyEquip`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cHumanEnemyEquip : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rHumanEnemyEquip.h` |
| Reached from | [`rHumanEnemyEquip`](../../resource-classes/game-data-tables/rHumanEnemyEquip.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mMainWeaponId` | `u32` |  |  |
| 0x10 | `mSubWeaponId` | `u32` |  |  |
| 0x14 | `mWearTopId` | `u32` |  |  |
| 0x18 | `mWearBottomId` | `u32` |  |  |
| 0x1c | `mHeadId` | `u32` |  |  |
| 0x20 | `mArmorId` | `u32` |  |  |
| 0x24 | `mHandId` | `u32` |  |  |
| 0x28 | `mLegId` | `u32` |  |  |
| 0x2c | `mAccessoryId` | `u32` |  |  |
| 0x30 | `mJewelry` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEquipData::setHumanEnemyEquip` (`shared/cEquipData.cpp`)
- `cHumanEnemyEquip::MyDTI::newInstance` (`rHumanEnemyEquip/rHumanEnemyEquip.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rHumanEnemyEquip/rHumanEnemyEquip.cpp`)
- `getDataNum` (`rHumanEnemyEquip/rHumanEnemyEquip.cpp`)
- `load` (`rHumanEnemyEquip/rHumanEnemyEquip.cpp`)
- `loadCore` (`rHumanEnemyEquip/rHumanEnemyEquip.cpp`)
- `rHumanEnemyEquip::loadData` (`rHumanEnemyEquip/rHumanEnemyEquip.cpp`)
- `sEnemyManager::getHumanEnemyEquipData` (`shared/sEnemyManager.cpp`)
- `save` (`derived/rHumanEnemyEquip.save.cpp`)
- `~rTbl2` (`rHumanEnemyEquip/rHumanEnemyEquip.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rHumanEnemyEquip`](../../resource-classes/game-data-tables/rHumanEnemyEquip.md)

<!-- data-model:generated end -->
