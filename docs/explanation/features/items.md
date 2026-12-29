# Items, equipment and crafting

Every item in the game, from a healing potion to a weapon, is one record in a catalogue the client loads once. What a character owns, how many and where, is the server's: the client asks for it and shows it. This page explains how the two meet: the objects that hold an item from its catalogue record to a stack in a bag, how an item moves between storages and onto a character's equipment slots, how crafting works, the files the items read, and how item ids and weapon archives are numbered. It assumes the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../reference/glossary.md#stub)): `sItemManager::useItemsFunc`, `noticeItemUpdate` and `setEquipToServer`, `sCraftManager::moveCraftRecipeQue` and `reqCraftRecipe`, `sGUIExt::requestChangeEquip`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## At a glance

| | Client side (files) | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| Which items exist: kind, name, price, stack, level, jobs, stats | [rItemList](../../reference/resource-classes/game-data-other/rItemList.md) (`itemlist.ipa`, 13,459 items), names in `item_name.gmd` | |
| What a character owns, where, how many | | `S2C_GET_STORAGE_ITEM_LIST_RES` and the other lists: a `CDataItemList` per stack (storage, slot, UID, item id, number) |
| What a character wears | the presets of the character editor ([rEquipPreset](../../reference/resource-classes/game-data-tables/rEquipPreset.md)) | `S2C_GET_CHARACTER_EQUIP_LIST_RES`, `CHANGE_CHARACTER_EQUIP_RES` (`CDataEquipItemInfo`) |
| A piece's upgrades, crests (elements), colour | the craft tables' experience and caps | `CDataItemList::m_EquipElementParamList`, `m_ucPlusValue`, `m_ucColor` |
| Recipes: what can be made, from what, for how much | | `S2C_GET_CRAFT_RECIPE_RES` (`CDataMDataCraftRecipe`) |
| Crafting progress and the [pawns](../../reference/glossary.md#pawn)' craft skills | the rates and caps ([rCraftSkillSpd](../../reference/resource-classes/game-data-tables/rCraftSkillSpd.md), [rCraftSkillCost](../../reference/resource-classes/game-data-tables/rCraftSkillCost.md), [rCraftCapPass](../../reference/resource-classes/game-data-tables/rCraftCapPass.md)) | `S2C_START_CRAFT_RES`, `S2C_FINISH_CRAFT_NOTICE`, `S2C_CRAFT_RANK_UP_NOTICE` |
| What a weapon looks like | [rWeaponResTable](../../reference/resource-classes/game-data-tables/rWeaponResTable.md) and the archives `wp3CCnnn` | |
| What a drop or a gathering point gives | which tool opens a point ([rGatheringItem](../../reference/resource-classes/game-data-tables/rGatheringItem.md)) | `S2C_GET_GATHERING_ITEM_LIST_RES`, `S2C_GET_DROP_ITEM_LIST_RES` |

So the client holds the catalogue, the models and the rates, and the server holds every item a character has: which, how many, in which slot, and with which upgrades. The client asks for each change (use, move, equip, craft) and applies what the server answers.

## The construction

An item exists in memory twice over: once as its catalogue record, which never changes, and once per stack a character owns, which points back at the record. Crafting has objects of its own beside them. The diagram shows both and how they link. A filled diamond is ownership, the plain arrow a pointer, the dotted arrow a use; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-items-classes.mmd"
```

At the top stands **`sItemManager : cSystem`** (`sItemManager.h`), the singleton every item passes through. It holds the catalogue (`mpItemParamList : rItemList*`) and, beside it, everything that belongs to the character: the bags (`mBag : MtTypedArray<cItemBag>`), the equipment lists (`mEquipList : MtTypedArray<cEquipList>`), the wallet (`mPoint : u64[9]`) and the jewelry limits (`mJewelryEquipLimit[4]`). Because every change goes through the server, it also keeps the requests in flight (`mRequest : MtTypedArray<stRequest>`). The rest serves the screens: the item name and info messages (`mprItemNameGmd`, `mprItemInfoGmd`), the shop (`mActiveShop`, `mShopArcTicket`) and the sort data (`mSortData[12]`). `sCraftManager` is its friend.

The catalogue is loaded once, at start. **`sItemManager::loadResource`**, a body proven equivalent to the ELF's code, loads it as `createRes(convTagId("base"), convSearchId("RES_ID_ITEM_PARAM"))`, calls `createIndexTable` on it and opens the shop archive `sg300000`; `loadItemNameGmd` loads the names, `RES_ID_ITEM_NAME_GMD`, from `gui_cmn`.

**`rItemList : cResource`** is the catalogue itself. It holds the item records (`mpItemList : rItemParam*`, `mArrayDataNum`) and five pools the records point into: the item parameters (`rParam`), the versus-enemy parameters (`rVsEnemyParam`), the weapon parameters (`rWeaponParam`), the armour parameters (`rProtectorParam`) and the per-kind equipment parameters (`rEquipParamS8`). Its index explains how an item id behaves. `createIndexTable`, a [recorded body](../../reference/glossary.md#recorded-body) (written by hand and checked against the ELF's code), finds the largest item id, allocates `mpIndexTbl : u16[maxId + 1]`, fills it with 0xffff and writes each record's index at its id; `getItemList(no)` reads `mpIndexTbl[no]` when `no <= mMaxId` and returns the record if the index is below the count. So an item id is a key into a sparse table, not an index.

Each record is an **`rItemList::rItemParam`**, one item. It carries the id (`mItemId`) and the name's message in `item_name.gmd` (`mNameId`: `getItemName` returns `getItemNameGmd()->getMessage(mNameId)`). Its kind is two fields: `mCategory : u8`, an `ITEM_CATEGORY`, and `mCategory2`, a union that is `mUseCategory`, `mMaterialCategory`, or for equipment `mEquipCategory : u8` and `mEquipSubCategory : u16`. Then come its price and stack size (`mPrice`, `mStackMax`), its rank, grade and icon (`mRank`, `mGrade`, `mIconNo`), who may use it (`mIsUseLv`, `mIsUseJob`; `getUseJob(jobType)` tests bit `jobType` of `mIsUseJob`), its flags (`mFlag`), and pointers to its weapon or armour parameters and its `rParam` list.

What a character owns is held per stack. **`sItemManager::cItemBag`** is a group of bags: seven arrays of stacks by category (`mItem : MtTypedArray<cItemParam>[7]`, and the same for the sort data), the number of slots per kind (`mUseItemSlotNum`, `mMaterialItemSlotNum`, `mKeyItemSlotNum`, `mJobItemSlotNum`, `mEquipItemSlotNum`), and the request data of each operation (`cGetItemListData`, `cGatheringItemData`, `cCraftStartData`, `cCraftUpGradeData`, `cCraftColorChange`, `cAreaMasterSuppyData`). Each stack is a **`cItemParam`**: the item id and number (`mItemParam : nCharacterData::stItemParam`), the server's UID for the stack (`mWstrUID`), its upgrades (`mCraftParam : cCraftParam`: `mCraftElementItemNo[4]`, `mCraftPlusParam`), who wears it (`mEquipCharID`, `mEquipPoint`, `mEquipCharType`), its colour and slot, and the catalogue record it points back at (`mpItemResParam`). A change of equipment in progress is a **`sItemManager::cEquipList`**, one per character or pawn (`mPawnId`, `mStorageType`, `mEquipList : cEquipData[]` with `mCategory`, `mTargetNo`), sent as `C2SChangeCharacterEquipInfoVec`.

Crafting sits beside the items in **`sCraftManager : cSystem`** (`sCraftManager.h`). It keeps the craft in progress (`mCraftCtrl : cCraftPawnCtrl`: the main pawn and three support pawns, `mRecipeId`, `mCreateCount`, the material, element and colour lists) and the recipes the server sent (`mCraftRecipe`, `mCraftRecipeUpGrade : cCraftRecipe`, and `mRecipeControl[27]`, `mGradeupRecipeControl[27]`, one per recipe category). It also follows the pawns' rank-ups (`mCraftRankUp`) and the finished-craft notices (`mNoticeList`), and holds the craft tables (`mpCraftCap`, `mpCraftupGradeExp`, `mpCraftElementExp`, `mpCraftColorExp`, `mpCraftExp`).

The item feature's closure, every class its types reach, holds 79 classes, of which 29 are menus and GUI; [rEquipPartsInfo](../../reference/resource-classes/game-data-other/rEquipPartsInfo.md) and [rPlPartsInfo](../../reference/resource-classes/game-data-other/rPlPartsInfo.md) reach 65 types each, the largest data closures of the feature.

## How an item moves

This section follows an item from the catalogue's loading to the moment it changes hands, which always goes through the server. In the diagram, boxes are the client's steps, the external ones the packets.

```mermaid
--8<-- "diagrams/feature-items-life.mmd"
```

1. **The catalogue.** At start, `sItemManager::loadResource` loads `itemlist.ipa` from `base` and indexes it by id (above). Every later lookup, `getItemParam(ItemNo)`, goes through that index.
2. **The lists.** The server sends what a character owns, storage by storage: `S2C_GET_STORAGE_ITEM_LIST_RES` carries `m_ItemList : CDataItemList[]`, each with `m_ucStorageType` (an `nItem::E_STORAGE_TYPE`), `m_usSlotNo`, `m_wstrUID`, `m_unItemID`, `m_unItemNum`, `m_unEquipCharacterID`, `m_unEquipPawnID`, `m_unEquipPoint`, `m_ucColor`, `m_EquipElementParamList`, `m_ucPlusValue` and `m_bBind`. The bag keeps a `cItemParam` per slot. `getItemBagType(E_STORAGE_TYPE)` (a proven body) maps a storage to its bag: `STORAGE_TYPE_POST` to `ITEM_BAG_TYPE_POST`, `STORAGE_EX1_ALL` to `ITEM_BAG_TYPE_EX_STORAGE`, `TEMPORARY_USE_BAG` to `ITEM_BAG_TYPE_TEMPORARY`, the baggage storages to theirs.
3. **A request.** Each operation is a template that queues an `stRequest` (`mpFunc`, `mpRecvFunc`, `mpParam[4]`, `mStatus`, `mUID`, `mErrCode`): `useItemReq(UID, Num)`, `deleteItemReq(StorageItemUIDListVec&)`, `moveItemsReq(targetNo, MoveItemUIDFromToVec&)` (`CDataMoveItemUIDFromTo`: UID, number, source and destination storage, slot), `setEquipItemReq(cEquipList*)`, `changeJobReq(cChangeJob*)`, `addGatheringItemsReq`, `addDropItemsReq`, `deliverItemsReq(scheduleId, list, processNo)` (a [quest](../../reference/glossary.md#quest)'s delivery), `getRewardBoxItemsReq`, and the craft requests below. When the server's answer is in, the request's function calls its `mpRecvFunc`. A request that changes what is held, such as a purchase, a sale, a move or a use, first waits for the items' update too (`mIsWaitNotice`, which the handler of `S2C_UPDATE_CHARACTER_ITEM_NOTICE` clears). Every `...Func` with a body ends with that call; `getItemListFunc` and `useItemsFunc` are stubs.
4. **The answer.** A response or notice carries `CDataItemUpdateResult` (`m_ItemInfo : CItemList`, `m_nUpdateItemNum`): the stack and the change of its count, which the bag applies (`noticeItemUpdate`, a stub).
5. **Equipment.** A piece is equipped by `setEquipItemReq` and the server's `CHANGE_CHARACTER_EQUIP_RES` or `CHANGE_PAWN_EQUIP_RES`. Its slot is an `nCharacterData::EQUIP_CATEGORY`: `WEP_MAIN` 1, `WEP_SUB` 2, `ARMOR_HELM` 3, `ARMOR_BODY` 4, `WEAR_BODY` 5, `ARMOR_ARM` 6, `ARMOR_LEG` 7, `WEAR_LEG` 8, `ACCESSORY` 9, `JEWELRY` 10, `LANTERN` 11, `COSTUME` 12. `rItemParam::getEquipCategory` reads it from the record (a costume, 12, counts as `ARMOR_BODY` 4, and anything that is not equipment as 13, `EQUIP_CATEGORY_END`); `sItemManager::isWeaponCategory` is true for 1 and 2, from a two-entry table in the ELF's read-only data.
6. **A craft.** `sCraftManager` holds the recipes the server sent (`S2C_GET_CRAFT_RECIPE_RES`, `m_ucCategory`, `m_RecipeList : CDataMDataCraftRecipe[]`: `m_unRecipeID`, `m_unItemID`, `m_unTime`, `m_unNum`, `m_unCost`, `m_unExp`, `m_unNeedRank`, `m_nNpcAct`, `m_CraftMaterialList`). The player picks a recipe, a main pawn and up to three support pawns (`cCraftPawnCtrl`), and `sItemManager::startCraftReq(cCraftStartData&, CraftMaterialVec&, CraftSupportPawnIDVec&)` sends it; `cCraftStartData` holds `mRecipeId`, `mMainPawnId`, `mToppingUID` and `mCreateCount`. Upgrades, crests and colours go the same way (`startCraftUpGradeReq`, `startCraftAttachElementReq`, `startCraftDetachElementReq`, `startCraftColorChangeReq`). The pawn crafts for a while; the server's `S2C_FINISH_CRAFT_NOTICE` (`m_unPawnID`) ends it, `S2C_GET_CRAFT_PRODUCT_RES` hands the product over, and `CRAFT_EXP_UP_NOTICE` and `CRAFT_RANK_UP_NOTICE` raise the pawn's craft rank (`cCraftRankUp`: `mAddExp`, `mBonusExp`, `mIsRankUp`, `mCraftRank`, `mAddCraftPoint`) *(the order is inferred from the packet names and the members, not checked against the body of `setRecipe`; `sCraftManager::move` is rendered, and `moveCraftRecipeQue` is a stub)*.

The client files hold no recipe. The class `rCraftRecipe` (`cCraftRecipe`: `mRecipeId`, `mItemId`, `mCreateTime`, `mCreateNum`, `mGold`, `mExp`, `mRank`, `mNpcAction`, `mIsBaggage`, `cMaterialData` of `mItemId`, `mNum`, `mIsSp`) mirrors `CDataMDataCraftRecipe` field for field, but no file of the dump is one and it is not among the 291 resource roots; the recipes come from the server.

### Who the equipment notices dress

Three answers can change what a character wears, and they do not treat the player's own character alike:

- **`CHANGE_CHARACTER_EQUIP_NTC`** (handler 0x3104A0) passes its lists to `sItemManager::setEquipToServer` (0x7DAB50). For the character forms, that function compares the notice's character with the player's own and, when they match, skips to its end: the notice dresses other players' characters, never the player's own. A real 2.3 client confirmed it: the own character's worn set and Status panel stayed as they were.
- **`CHANGE_CHARACTER_EQUIP_RES`** (0x30F1A0) only stores the list. The change is the client's own request (`sGUIExt::requestChangeEquip` 0x7A0220), so an answer the client did not ask for applies nothing.
- **`CHANGE_JOB_NTC`** (0x31FC70) applies to every context of the character, the player's own included: the job's data and stats, the worn set (`sItemManager::setEquipContext` 0x7DB170), the set custom skills and abilities (each list reset, then set), the core skills and job items it lists (added, never removed), then the status and the job's archive. A server that must dress the player's own character sends this notice for the current job.

### Quest rewards

A quest's gold and rim arrive before its completion notice, in `S2C_UPDATE_CHARACTER_ITEM_NOTICE` (10.10.16, handler 0x315B80) with `m_usUpdateType` 16, no items and two wallet entries (`CDataUpdateWalletPoint`: type 1 gold, type 2 rim, each with the new balance and the amount added). Season 3 recordings show it for main and board quests alike, as the server's answer to the last `QUEST_PROGRESS_REQ` and 1 to 28 packets before `QUEST_COMPLETE_NTC` ([the order](quests.md#listing-ordering-and-clearing)). The same update type, with items and no wallet entries, follows each collection from the reward box. *Not seen in a 2.3 recording; the client's name for type 16 is not known.*

### Crafting and the pawn

A craft starts from a pawn. The craft menu first asks the server for the crafts under way (`cNetGameServer::getCraftProgressList`), then shows the player's own pawns to choose from (`cMenuCraftMyPawnList::moveCraftMyPawnList` 0x10D190); a character with no pawn has no one to craft. The recipe list is asked from the server, category by category (`cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer` 0x1337C0, `sCraftManager::reqCraftRecipe` 0x765D30), and arrives as the `CDataMDataCraftRecipe` records above. A quest step that waits on a craft passes at once: the check `checkCraft` (159, 0x1B2E80) returns true ([the commands the client runs alone](../../reference/quests/lists-and-orders.md#check-and-result-commands)).

## The resources

The items read one large catalogue and a set of tables beside it, for weapons, crafting and equipment. The table gives every class the items read, with its path. The counts are files of the [PC client](../../reference/glossary.md#pc-client), build 02030004; "loose" are the files the extractor wrote out of their archives.

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rItemList](../../reference/resource-classes/game-data-other/rItemList.md) | 1 | `base: etc\itemlist.ipa` | `sItemManager::loadResource`, `RES_ID_ITEM_PARAM` |
| [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | 1 each | `gui_cmn: ui\00_message\common\item_name.gmd`, and the item info | `loadItemNameGmd` (`RES_ID_ITEM_NAME_GMD`), `RES_ID_ITEM_INFO_GMD` |
| [rCraftCapPass](../../reference/resource-classes/game-data-tables/rCraftCapPass.md) | 3 | `craft_common: craft\craf_cap.ccp`, twins in two UI archives | `sCraftManager::loadCraftResource` (local `pCapRes`) |
| [rCraftSkillSpd](../../reference/resource-classes/game-data-tables/rCraftSkillSpd.md) | 3 | `craft_common: craft\craftskill_spd.cks` | `loadCraftResource` (`pSpd`), `RES_ID_SKILL_SPD` |
| [rCraftSkillCost](../../reference/resource-classes/game-data-tables/rCraftSkillCost.md) | 3 | `craft_common: craft\craftskill_cost.ckc` | `loadCraftResource` (`pCost`), `RES_ID_SKILL_COST` |
| [rCraftUpGradeExp](../../reference/resource-classes/game-data-tables/rCraftUpGradeExp.md) | 3 | `craft_common: craft\craft_upgrade_exp.cuex` | `loadCraftResource` (`pExpRes`), `RES_ID_CRAFT_UPGRADE_EXP_CUEX` |
| [rCraftElementExp](../../reference/resource-classes/game-data-tables/rCraftElementExp.md) | 9 | `craft_common: craft\craft_exp.cee`, `craft_element_exp.cee`, `craft_color_exp.cee` | `loadCraftResource` (`pCraftExpRes`, `pEleExpRes`, `pColExpRes`), `RES_ID_CRAFT_EXP_CEE`, `..._ELEMENT_EXP_CEE`, `..._COLOR_EXP_CEE` |
| [rCraftQuality](../../reference/resource-classes/game-data-tables/rCraftQuality.md) | 1 | `game_common: craft\craft_quality.cqr` | `sCraftManager::loadCommonCraftResource` (`RES_ID_CRAFT_QUALITY_CQR`, a proven body) |
| [rEquipPreset](../../reference/resource-classes/game-data-tables/rEquipPreset.md) | 21 in 14 archives | `equip_preset_job<2>: obj\pl\pl000000\edit\preset\equip\job<2>`, `equip_preset_coordinate<2>`, and the character editor's | `RES_ID_EQUIP_PRESET` |
| [rEquipPresetPalette](../../reference/resource-classes/game-data-tables/rEquipPresetPalette.md) | 3 (no extractor JSON) | `character_edit: obj\pl\pl000000\edit\palette\common\{pl,pw,salon}_equipPresetPalette.epp` | the character editor |
| [rEquipPartsInfo](../../reference/resource-classes/game-data-other/rEquipPartsInfo.md) | 1 (no extractor JSON) | `character_edit_common: obj\pl\pl000000\param\etc\equip_parts.epi` | `RES_ID_EQUIP_PARTS_EPI` |
| [rPlPartsInfo](../../reference/resource-classes/game-data-other/rPlPartsInfo.md) | 2 | `game_common` and `character_edit_common: obj\pl\pl000000\param\etc\pl_parts.psi` | `RES_ID_PL_PARTS_PSI` |
| [rWeaponResTable](../../reference/resource-classes/game-data-tables/rWeaponResTable.md) | 2 | `wep_res_table: etc\wepResTable.wrt` (1,367 rows in its JSON), and the character select's | the weapon models |
| [rWepCateResTbl](../../reference/resource-classes/game-data-tables/rWepCateResTbl.md) | 2 | `wep_res_table: etc\wepCateResTbl.wcrt` | the weapon categories' resources |
| [rWeaponOffset](../../reference/resource-classes/game-data-tables/rWeaponOffset.md) | 3 | `Human: obj\pl\pl000000\param\weapon_offset\{primary,secondary,other}.wpn_ofs` | the human's weapon placement |
| [rGatheringItem](../../reference/resource-classes/game-data-tables/rGatheringItem.md) | 1 | `game_common: param\gathering_item.gat` | the gathering points |
| [rNpcConstItem](../../reference/resource-classes/game-data-tables/rNpcConstItem.md) | 1 | `npc_common: etc\npc\npcConstItem.nci` | `RES_ID_NPC_CONST_ITEM` |

Who loads what is DWARF's (the loaders' locals), a rendered body where one is named, or the ELF's strings (the `RES_ID_` names); `loadCraftResource`'s seven locals name the seven craft tables. The weapon archives are 453 `wp/wp3CCnnn.arc` files of models; the [item reference](../../reference/items/ids.md#weapon-archives) has how their names follow the weapon's category.

**Data classes.** The classes these files hold are under [Game data (other)](../../reference/data-classes/game-data-other/index.md) ([`cDDMaterialCtrl`](../../reference/data-classes/game-data-other/cDDMaterialCtrl.md), [`cDDMaterialCtrl::cShaderDataSdlData`](../../reference/data-classes/game-data-other/cDDMaterialCtrl.cShaderDataSdlData.md), [`cpEquip`](../../reference/data-classes/game-data-other/cpEquip.md)), [Game data tables](../../reference/data-classes/game-data-tables/index.md) ([`cWeaponOffset`](../../reference/data-classes/game-data-tables/cWeaponOffset.md), [`cCraftCapPassData`](../../reference/data-classes/game-data-tables/cCraftCapPassData.md), [`cCraftSkillCostData`](../../reference/data-classes/game-data-tables/cCraftSkillCostData.md)) and [Shared](../../reference/data-classes/shared/index.md) ([`cWeaponResTable`](../../reference/data-classes/shared/cWeaponResTable.md), [`cBakeModel`](../../reference/data-classes/shared/cBakeModel.md)).

## Item ids

The catalogue is keyed by one number, and knowing how that number behaves lets a reader find any item's record and texts. An item is one number, `rItemParam::mItemId : u32`, a key into the catalogue's index (above). Over the 13,459 items of `itemlist.ipa`, the ids run from 34 to 17,154, each used once, and every record's `mNameId` equals its index in the file, so the name package is in catalogue order. The [item reference](../../reference/items/ids.md) has the full measured tables:

| Category (`mCategory`) | Items | Ids | Runs of consecutive ids |
| --- | --- | --- | --- |
| 1 `CATEGORY_USE_ITEM` | 330 | 34 to 17,107 | 31 |
| 2 `CATEGORY_MATERIAL_ITEM` | 1,224 | 1,053 to 16,834 | 69 |
| 3 `CATEGORY_ARMS` | 11,683 | 62 to 17,154 | 163 |
| 4 `CATEGORY_KEY_ITEM` | 21 | 1,026 to 7,578 | 10 |
| 5 `CATEGORY_JOB_ITEM` | 19 | 9,858 to 15,672 | 4 |
| 6 `CATEGORY_FURNITURE` | 90 | 11,760 to 17,105 | 13 |
| 7 `CATEGORY_CRAFT_RECIPE` | 58 | 13,316 to 17,108 | 5 |
| 8, 9, 10, 12 | 20, 4, 5, 5 | 13,193 to 16,238 | 5 |

The ids do not encode the kind. Every category spans most of the range, in short runs: the ids were handed out in batches as content was added, each batch a block of equipment with its materials and consumables beside it (the block 13,000 to 13,999 holds nine categories). The client never compares an id by range: it looks the id up and reads `mCategory`. The values 8 to 12 are in the dump's file but not in this build's `ITEM_CATEGORY`, which ends at `CATEGORY_NUM` 8; the extractor names them `PROFILE_BG`, `EDIT_PARTS`, `EMOTION` and `PAWN_TALK`, and the storages `STORAGE_TYPE_PROFILE_BG` 24, `EDIT_PARTS` 25 and `EMOTION` 26 of `nItem::E_STORAGE_TYPE` match three of them *(inferred from the names: the dump is build 02030004, newer than the ELF's 02020005)*.

## Types and categories

The enums are DWARF's ([all 57 of the feature, with their values and the code that names each](../../reference/items/enums.md)):

- **`rItemList::ITEM_CATEGORY`** is the item's kind: `NONE` 0, `USE_ITEM` 1, `MATERIAL_ITEM` 2, `ARMS` 3, `KEY_ITEM` 4, `JOB_ITEM` 5, `FURNITURE` 6, `CRAFT_RECIPE` 7. The record keeps it as a `u8` (`mCategory`), and the code tests the number: `getEquipCategory`, `isWeapon`, `isArmor` and `isCostume` all start with `mCategory == 3`.
- **The sub-category** depends on the kind, a union in the record: `USE_CATEGORY` for a consumable (`NONE` 298 of the 330, `DOOR_KEY` 14, `THROW` 9, `MINE` 3, `LUMBER` 3, `KEY` 3), `MATERIAL_CATEGORY` for a material (33 values from `METAL` to `SPECIALTY_GOODS`; the most used are `ELEMENT_ARMOR` 453 and `ELEMENT_WEP` 177, the crests), and `nCharacterData::EQUIP_CATEGORY` with `rItemParam::EQUIP_SUB_CATEGORY` (the jewelry: `RING`, `BRACELET`, `PIERCE`) for equipment. Of the 11,683 pieces: 4,171 main weapons, 672 sub weapons, 1,295 helms, 1,576 body armours, 1,092 arms, 1,174 legs, 406 and 396 under-wear tops and legs, 472 accessories, 219 jewels, 204 costumes and 6 lanterns.
- **The weapon's category**, `rWeaponParam::mWepCategory`, is a `nWeapon::WEAPON_CATEGORY`: `SWORD` 1, `SHIELD` 2, `GSWORD` 3, `SHIELD_L` 4, `MACE` 5, `DAGGER` 6, `BOW` 7, `GUN` 8, `BOW_MG` 9, `QUIVER` 10, `WAND` 11, `WAND_DX` 12, `LANCE` 13, `WIRE` 14. The job masks pair each with a [vocation](../../reference/glossary.md#job): of the 495 swords 488 are the Fighter's, the 427 great swords the Warrior's, the shields `SHIELD_L` and maces the Shield Sage's, the daggers the Seeker's, the bows the Hunter's, the wands the Priest's, the `WAND_DX` the Sorcerer's, the `BOW_MG` the Element Archer's, the `GUN` the Alchemist's and the lances the Spirit Lancer's ([Jobs](jobs.md#the-job-number)). The game's English names for them (great shield, rod, archistaff, magick bow, magick gauntlet) are in the extractor's names, not in DWARF.
- **The parameters** a consumable or a crest carries are `rParam`s typed by **`rParam::PARAM_KIND`** (61 values: `HP_RECOVER`, `ST_RECOVER`, the status cures, `ATTACK_UP` to `ENDURANCE_UP`, `REVIVAL_ONE`, `GOLD_CHANGE`, `CURRENCY`, `JOB_POINT`, `AREA_POINT`, `SKILL_LEARN`, `ABILITY_LEARN`, `PAWN_USE`) and a crest's by **`ELEMENT_PARAM_KIND`** (90). A weapon's or armour's extra stats are `rEquipParamS8`s typed by **`rItemList::KIND_TYPE`** (73 values in four ranges by width: `S8` resistances 1 to 27, `U8` 28 to 31, `S16` element resistances 32 to 36, `U16` the status accumulations 37 to 60). Only `CURRENCY` is named by a rendered body (`sItemManager::getWalletItemToPoint`); the rest are read by number, or in bodies that this page does not describe.
- **`nItem::E_STORAGE_TYPE`** names the places an item can be: the bags (`BAG_USE` 1, `BAG_MATERIAL` 2, `BAG_EQUIP` 3, `BAG_JOB` 13, `KEY` 7), what is worn (`CHAR_EQUIP` 11, `PAWN_EQUIP` 12, the visual equipment 19 and 20), the storage (`STORAGE_ALL` 16, `STORAGE_EX1_ALL` 17), the post (15), the reward box (8), the craft recipes (22), the baggage and the temporary bag. The server's packets carry it (`m_ucStorageType`); `nCharacterData::ITEM_BAG_TYPE` is the client's own grouping.
- **The flags** (`rItemParam::FLAG_TYPE`, bits of `mFlag`): `SELL` (12,939 items), `BAZAAR` (615), `UNUSE_LOBBY` (12), `USE_NPC` (584). **The crafting** enums: `sCraftManager::MENU_TYPE` (`CREATE`, `UPGRADE`, `ELEMENT`, `COLOR`, `POINT`, `TASK`), `RECIPE_TYPE` (`CREATE`, `UPGRADE`, `ELEMENT`, `COLOR`) and `nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE`, 27 recipe categories, the size of `sCraftManager::mRecipeControl[27]` *(that the array is indexed by them is inferred from the two counts)* (one per weapon kind, the armour slots, jewelry, lantern, costume, use, job, material, limit break, furniture).

## Client side and server side

Putting the pieces together, each side decides its own part of an item, as far as the evidence reaches.

- **The client decides** what an item is: its name, kind, price, stack size, the level and jobs that may use it, its stats and model (the catalogue and the weapon tables); whether a piece fits a slot and a job before it asks (`getUseJob`, `isWeaponCategory`, `isCanEquip`, which looks up the slots a piece's kind fits, and the jewelry limits `mJewelryEquipLimit`) *(that a piece is refused before the request is inferred)*; and the rates, caps and costs the craft menu shows (the craft tables).
- **The server decides** what each character owns, in which storage and slot, with which UID, crests, upgrades and colour; which recipes exist and what they cost; how long a craft takes and what it yields; and what a drop, a gathering point, a quest reward or a shop sale adds. The feature has 73 server-to-client and 23 client-to-server packet classes, and 50 `CData` classes in `Item.h`, `Craft.h`, `DispelItem.h` (the dispel exchange: `S2C_GET_DISPEL_ITEM_LIST_RES`, `EXCHANGE_DISPEL_ITEM_RES`) and the others. The ELF holds no server code: everything said of the server is *inferred* from the packets' fields and what the client does with them.
- **Where the evidence stops:** how each answer lands in the bags is told from the names, not from the request functions' bodies (`...Func`); and the item catalogue in the PC client's files is of a newer build than the ELF, with categories the ELF's enum lacks.

## Two items, file by file

Two items make the rest concrete: a consumable, which is little more than its catalogue record, and a weapon, which also has a model and a table of its own.

### A consumable: 34, "Healing Potion"

- **Its record** (`itemlist.ipa`, index 0): `mItemId` 34, `mCategory` 1 (`USE_ITEM`), use category `NONE`, `mPrice` 7, `mStackMax` 10, `mRank` 1, flags `SELL` and `UNUSE_LOBBY`, `mIsUseJob` 0 (any job), one `rParam`: `HP_RECOVER` with the value 200.
- **Its name** is message 0 of `item_name.gmd` ("Healing Potion"), since its `mNameId` is its index 0; its description, "Recovers a portion of the user's health.", is in the item info message.
- **In memory:** the server lists it in a bag (`STORAGE_TYPE_BAG_USE`) as a `CDataItemList` with its UID and count; a use is `useItemReq(UID, 1)`, answered by `S2C_USE_BAG_ITEM_RES` and an update of its count.

### A weapon: 62, "Bronze Sword"

- **Its record:** `mCategory` 3 (`ARMS`), equip category `WEP_MAIN` 1, `mIsUseJob` 2 (bit 1: the Fighter only), `mIsUseLv` 1, `mRank` 1; its `rWeaponParam`: `mWepCategory` 1 (`SWORD`), `mAttack` 121, `mPowerRev` 25, `mWeight` 80, `mEleSlot` 1 (one crest slot), `mPhysicalType` 1, `mSex` 1 (both), `mModelTagId` 125, and one `rEquipParamS8` (`KIND_TYPE` 60, `STAN_SAV`, 15).
- **Its model:** `wepResTable.wrt`'s row with `Mtag` 125 names the archive `wp300000` and its model and montage resources; `rItemList::getItemListByArcTagNo(arcTagNo)` (rendered) walks the records for the one whose weapon or armour parameters carry that tag. Every one of the 4,835 weapons with a table row lies in an archive `wp3CC`, where `CC` is its `mWepCategory` minus one: `wp300` swords, `wp301` shields, ..., `wp312` lances ([weapon archives](../../reference/items/ids.md#weapon-archives)).
- **In a preset:** the Fighter's `job01.equip_preset` puts nine pieces on the character, one per slot in `EQUIP_CATEGORY` order: slot 1 the Benefit Sword (9873), 2 the Benefit Shield, 3 the helm, 4 the mail, 5 the wear, 6 the gloves, 7 the legs, 8 the hose, 9 the cloak. In all 21 presets, each of the 145 filled slots holds a piece whose `EQUIP_CATEGORY` is the slot's index.

## Sources and method

- The classes, members, enums and parameter names: the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`sItemManager.h`, `sCraftManager.h`, `rItemList.h`, `cItemParam.h`, `nCharacterData.h`, `rCraftRecipe.h`, `cCraftRecipe.h`, `Protocol/PacketData/Item.h`, `Craft.h`, `DispelItem.h`, `Protocol/UserSession/S2C.h`), and [`generated/shared/nWeapon.h`](/recompilation/src/generated/shared/nWeapon.h).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names.
- The files: every file of the PC client (build 02030004) through [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s JSON. The extractor names some values its own way (`ITEM_CATEGORY_EQUIP`, `GREATSHIELD`, `JEWELRY_EARRING`); this page gives DWARF's names where both exist.
- The ELF's strings: the `RES_ID_` names and the archive names (`sg300000`, `craft_common`).
