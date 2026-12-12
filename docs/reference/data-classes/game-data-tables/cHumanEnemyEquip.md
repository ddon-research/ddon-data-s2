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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cHumanEnemyEquip` records: 57 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 57 | 57 | `2` | `68` | `13` (1), `14` (1), `15` (1) |
| `mMainWeaponId` | 0xc | 57 | 34 | `0` | `11392` (人敵用_wp311024_28 *(JP)*) | `0` (15), `10012` (人敵用_wp300000_1 *(JP)*) (2), `10017` (人敵用_wp303000_2 *(JP)*) (2) |
| `mSubWeaponId` | 0x10 | 57 | 10 | `0` | `11387` (人敵用_wp304021_28 *(JP)*) | `0` (46), `10014` (人敵用_wp301000_4 *(JP)*) (2), `10019` (人敵用_wp304000_1 *(JP)*) (2) |
| `mWearTopId` | 0x14 | 57 | 14 | `0` | `11203` (人敵用wb240020_1_1 *(JP)*) | `0` (25), `9929` (人敵用wb240024_0_0 *(JP)*) (9), `10041` (人敵用wb240003_0_0 *(JP)*) (6) |
| `mWearBottomId` | 0x18 | 57 | 11 | `0` | `11207` (人敵用wl250020_1_1 *(JP)*) | `0` (28), `9932` (人敵用wl250000_0_0 *(JP)*) (9), `9930` (人敵用wl250004_0_0 *(JP)*) (8) |
| `mHeadId` | 0x1c | 57 | 12 | `0` | `11184` (人敵用ah220030_1_1 *(JP)*) | `0` (39), `11184` (人敵用ah220030_1_1 *(JP)*) (4), `10003` (人敵用ah220030_0_0 *(JP)*) (2) |
| `mArmorId` | 0x20 | 57 | 28 | `0` | `11406` (人敵用np400015_7 *(JP)*) | `0` (21), `9910` (人敵用ab210060_0_0 *(JP)*) (5), `9909` (人敵用ab210061_0_0 *(JP)*) (4) |
| `mHandId` | 0x24 | 57 | 15 | `0` | `11193` (人敵用aa200027_1_1 *(JP)*) | `0` (31), `9872` (人敵用aa200024_0_0 *(JP)*) (9), `9865` (人敵用aa200009_0_0 *(JP)*) (2) |
| `mLegId` | 0x28 | 57 | 15 | `0` | `11198` (人敵用al230027_1_1 *(JP)*) | `0` (28), `10067` (人敵用al230002_0_1 *(JP)*) (9), `9923` (人敵用al230005_0_1 *(JP)*) (4) |
| `mAccessoryId` | 0x2c | 57 | 12 | `0` | `11209` (人敵用ac260010_1_1 *(JP)*) | `0` (38), `9916` (人敵用ac260062_0_0 *(JP)*) (5), `9911` (人敵用ac260010_0_0 *(JP)*) (2) |
| `mJewelry` | 0x30 | 57 | 1 | `0` | `0` | `0` (57) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `cEquipData::setHumanEnemyEquip` (`recompilation/src/DD_ONLINE/prog/cEquipData.cpp`)
- `rHumanEnemyEquip::loadData` (`recompilation/src/DD_ONLINE/prog/rHumanEnemyEquip.cpp`)
- `sEnemyManager::getHumanEnemyEquipData` (`recompilation/src/DD_ONLINE/prog/sEnemyManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rHumanEnemyEquip`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rHumanEnemyEquip`](../../resource-classes/game-data-tables/rHumanEnemyEquip.md)

<!-- data-model:generated end -->

## Sample

A file of [`rHumanEnemyEquip`](../../resource-classes/game-data-tables/rHumanEnemyEquip.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/hmem/equiplist.hmeq.json`](/client/02030004-v2/game_common/param/hmem/equiplist.hmeq.json).
