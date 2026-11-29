# Item names

!!! note "Where the text comes from"
    *Name (JP)* is the game's own Japanese text, read from the message files of an unpatched client (build 02030010 for the stage, area, spot, land, job and item names, build 01010004, [season](../../glossary.md#season) 1, for the enemy, NPC and [quest](../../glossary.md#quest) names; a name that a table row points at comes through that build's own copy of the table, so it is the same id's). *Name (EN)* is the text the documented client, build 02030004, carries in the same message file under the same key: a translation patch wrote it there (the community's riftcrystal DDON-Translation data, which has no licence file), so it is that client's text as it stands, not the game's. A name the patch left in Japanese (often with its message index after it, `〈231〉`) has no *Name (EN)*: it is the game's Japanese, so it is *Name (JP)* where neither unpatched build gives the id one. How the names resolve: [Names](../index.md).

Every item of the catalogue (`base/etc/itemlist.ipa`, rItemList) with its name: the record's `mNameId` is the index of its name in `ui/gui_cmn/ui/00_message/common/item_name.gmd` (key `ITEM_NAME_<mNameId>`, not the item id). The category is the record's `mCategory` ([item ids](../../items/ids.md)). 13,459 ids; 12,455 with an English name, 13,449 with the Japanese. One page per category, a category of more than 2,500 items split by id range; the category is the game's name (DWARF's `rItemList::ITEM_CATEGORY` where the ELF has the value, else ddon-extractor's).

| `mCategory` | Category | Page | Items | Lowest id | Highest id | With the Japanese |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | `CATEGORY_USE_ITEM` | [Use items](use-item.md) | 330 | 34 | 17,107 | 330 |
| 2 | `CATEGORY_MATERIAL_ITEM` | [Material items](material-item.md) | 1,224 | 1,053 | 16,834 | 1,224 |
| 3 | `CATEGORY_ARMS` | [Arms, ids 62 to 3,141](arms-62-3141.md) | 2,337 | 62 | 3,141 | 2,331 |
| 3 | `CATEGORY_ARMS` | [Arms, ids 3,142 to 5,620](arms-3142-5620.md) | 2,337 | 3,142 | 5,620 | 2,333 |
| 3 | `CATEGORY_ARMS` | [Arms, ids 5,621 to 10,773](arms-5621-10773.md) | 2,337 | 5,621 | 10,773 | 2,337 |
| 3 | `CATEGORY_ARMS` | [Arms, ids 10,774 to 14,030](arms-10774-14030.md) | 2,337 | 10,774 | 14,030 | 2,337 |
| 3 | `CATEGORY_ARMS` | [Arms, ids 14,031 to 17,154](arms-14031-17154.md) | 2,335 | 14,031 | 17,154 | 2,335 |
| 4 | `CATEGORY_KEY_ITEM` | [Key items](key-item.md) | 21 | 1,026 | 7,578 | 21 |
| 5 | `CATEGORY_JOB_ITEM` | [Job items](job-item.md) | 19 | 9,858 | 15,672 | 19 |
| 6 | `CATEGORY_FURNITURE` | [Furniture](furniture.md) | 90 | 11,760 | 17,105 | 90 |
| 7 | `CATEGORY_CRAFT_RECIPE` | [Craft recipes](craft-recipe.md) | 58 | 13,316 | 17,108 | 58 |
| 8 | `ITEM_CATEGORY_PROFILE_BG` | [Profile backgrounds](profile-bg.md) | 20 | 13,193 | 13,212 | 20 |
| 9 | `ITEM_CATEGORY_EDIT_PARTS` | [Edit parts](edit-parts.md) | 4 | 13,213 | 13,216 | 4 |
| 10 | `ITEM_CATEGORY_EMOTION` | [Emotions](emotion.md) | 5 | 13,257 | 13,261 | 5 |
| 12 | `ITEM_CATEGORY_PAWN_TALK` | [Pawn talk](pawn-talk.md) | 5 | 13,254 | 16,238 | 5 |

## Fields holding these ids

The fields whose values are these ids, each with what shows it: *Meaning* quotes the field's *Meaning* on its class page, a join is one the names above rest on, and *N of M values* counts, of the field's distinct non-zero values over the client's files, those that are ids of the space. A field that matches by its values alone is not listed, since small ids are also small counts and indices. The class pages show these fields' values with their names.

| Field | Holds | Evidence |
| --- | --- | --- |
| [`cEquipPreset`](../../data-classes/game-data-tables/cEquipPreset.md)`::mItemId` | an item id | *Meaning* "item id"; 69 of 69 values |
| [`cFurnitureItem`](../../data-classes/game-data-tables/cFurnitureItem.md)`::mItemId` | an item id | *Meaning* "item id"; 90 of 90 values |
| [`cGatheringItem`](../../data-classes/game-data-tables/cGatheringItem.md)`::mItemNo` | an item id | *Meaning* "item id"; 9 of 9 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mMainWeaponId` | an item id | *Meaning* "item id"; 33 of 33 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mSubWeaponId` | an item id | *Meaning* "item id"; 9 of 9 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mWearTopId` | an item id | *Meaning* "item id"; 13 of 13 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mWearBottomId` | an item id | *Meaning* "names: the item list"; 10 of 10 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mHeadId` | an item id | *Meaning* "names: the item list"; 11 of 11 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mArmorId` | an item id | *Meaning* "names: the item list"; 27 of 27 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mHandId` | an item id | *Meaning* "names: the item list"; 14 of 14 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mLegId` | an item id | *Meaning* "names: the item list"; 14 of 14 values |
| [`cHumanEnemyEquip`](../../data-classes/game-data-tables/cHumanEnemyEquip.md)`::mAccessoryId` | an item id | *Meaning* "names: the item list"; 11 of 11 values |
| [`cRoomWearParam`](../../data-classes/game-data-tables/cRoomWearParam.md)`::mAB_M` | an item id | *Meaning* "item id"; 9 of 9 values |
| [`rItemList`](../../resource-classes/game-data-other/rItemList.md)`::ItemId` | an item id | the item join of the name index (itemlist.ipa) and *Meaning* "item id"; 10,000 of 10,000 values kept |
