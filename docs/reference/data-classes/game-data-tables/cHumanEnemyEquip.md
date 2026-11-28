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
| 0x8 | `mId` | `u32` |  | The list's id, which a [`cHumanEnemyPreset`](cHumanEnemyPreset.md)`::mEquipListId` names. *(inferred: the field names)* |
| 0xc | `mMainWeaponId` | `u32` |  | The main weapon, an item id (10012: a human-enemy item, model `wp300000`; category WEP_MAIN); 0: none. *(names: the item list)* |
| 0x10 | `mSubWeaponId` | `u32` |  | The sub weapon, an item id (10014: model `wp301000`, WEP_SUB). *(names: the item list)* |
| 0x14 | `mWearTopId` | `u32` |  | The clothing top, an item id (9929: model `wb240024`, WEAR_BODY). *(names: the item list)* |
| 0x18 | `mWearBottomId` | `u32` |  | The clothing bottom (9932: `wl250000`, WEAR_LEG). *(names: the item list)* |
| 0x1c | `mHeadId` | `u32` |  | The helm (10003: `ah220030`, ARMOR_HELM). *(names: the item list)* |
| 0x20 | `mArmorId` | `u32` |  | The body armour (9910: `ab210060`, ARMOR_BODY). *(names: the item list)* |
| 0x24 | `mHandId` | `u32` |  | The arm armour (9872: `aa200024`, ARMOR_ARM). *(names: the item list)* |
| 0x28 | `mLegId` | `u32` |  | The leg armour (10067: `al230002`, ARMOR_LEG). *(names: the item list)* |
| 0x2c | `mAccessoryId` | `u32` |  | The accessory (9916: `ac260062`, ACCESSORY). *(names: the item list)* |
| 0x30 | `mJewelry` | `u32` |  | The jewellery item; 0 in all 57 lists. *(inferred: the field name)* |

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
