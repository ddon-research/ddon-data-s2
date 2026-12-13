# Shops, the bazaar, the gacha and GP

How buying and selling are built in the client: the NPC shops, the bazaar where players sell to each other, the gacha and box gacha, and the [GP](../../reference/glossary.md#gp) shop and courses bought with real money. The client holds the menus and the item catalogue; the server holds almost everything else, so this page leans on the [packets](../../reference/glossary.md#packet) and says where the client's knowledge ends. Item ids are the [items page](items.md#item-ids)'s; this page does not repeat them. For readers who know the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The shop units of the reconstruction (every class whose unit names a shop, the bazaar, a gacha, GP, DLC or a course, and the methods of `cNetGameServer` and its connection that do) hold 1,062 methods with code in 53 classes: 727 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 335 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). `uGUIGPShop` has 177 (107 rendered), `cSeedGameSvConnection`'s shop methods 101 (42), `cNetGameServer`'s 88 (65), `sBazaarManager` 86 (61), `uGUIBoxGachaInfo` 72 (37) and `uGUIShopBuy` 39 (31). The requests are rendered (`cNetGameServer::getShopGoodsList`, `getBazaarItemInfo`, `getGachaList`, `getGPShopLineup`, `sBazaarManager::reqGetAnExhibitItemList`); the code that turns an answer into the shop's list is mostly stubs (`sItemManager::cShop::setGoodsList`, `buyGoodsFunc`, `cNetGameServer::buyShopGoods`, `sBazaarManager::setBazaar...ToServer`). Where this page tells what a stub does, it cites its DWARF locals, or [IDA](../../reference/glossary.md#ida)'s decompilation of the ELF as corroboration, and says so.

## At a glance

| | Client side (files) | Server side (packets) |
| --- | --- | --- |
| What an item is, its name and catalogue price | [rItemList](../../reference/resource-classes/game-data-other/rItemList.md) ([items](items.md)) | |
| What an NPC shop sells, at what price, how many are left | 7 [rShopGoods](../../reference/resource-classes/game-data-tables/rShopGoods.md) tables in `sg300000`, which this build's shop code does not read (below) | `S2C_GET_SHOP_GOODS_LIST_RES`: a `CDataGoodsParam` per line (index, price, stock, maximum stock, favour, item id) |
| A purchase or a sale | | `C2S_BUY_SHOP_GOODS_REQ` (goods index, number, storage, price), `S2C_BUY_SHOP_GOODS_RES` and `S2C_SELL_ITEM_RES` (the wallet's new balance) |
| The bazaar: who sells what, at what price, the price limits, the proceeds | | `S2C_BAZAAR_GET_ITEM_LIST_RES`, `GET_ITEM_INFO_RES`, `GET_ITEM_PRICE_LIMIT_RES`, `GET_CHARACTER_LIST_RES`, `PROCEEDS_NTC` |
| The gacha and box gacha: what they hold, the odds, the price | the menus (`RES_ID_BOX_GACHA_INFO_GUI`, `RES_ID_GACHA_GMD`) | `S2C_GACHA_LIST_RES` (`CDataGachaInfo`), `S2C_BOX_GACHA_LIST_RES` (`CDataBoxGachaInfo`): items, numbers, stock, `m_dProbability` |
| GP: the balance, the shop's lineup, the courses and their effects | the course effects' names (`E_GP_COURSE_EFFECT`, 37 values) | `S2C_GET_GP_RES`, `GP_SHOP_GET_*_LINEUP_RES`, `GP_COURSE_GET_VALID_LIST_RES`, `L2C_GP_COURSE_GET_INFO_RES` |

So the client draws the menus and checks what it can (the wallet, the bag's room, the buy limit), and the server decides what is on sale, at what price, and what a purchase gives. The ELF holds no server code: everything said of the server is *[inferred](../../reference/glossary.md#inferred)* from the packets' fields and what the client does with them.

## The construction

A shop in memory is a list of goods the server sent, each line pointing at an item of the catalogue. The diagram shows which objects hold that list and where each line comes from. A filled diamond is ownership, the plain arrow a pointer, the dotted arrow a use; the members named are DWARF's.

```mermaid
--8<-- "diagrams/feature-shops-classes.mmd"
```

**The NPC shop.** The shops belong to the items, so their root is the items' singleton, **`sItemManager`** (`sItemManager.h`). At start, its `loadResource`, a rendered body, takes an archive ticket for the shops' archive `sg300000` and keeps it as `mShopArcTicket : TICKET` (`IssueTicket`, `addTagEx(convTagId("sg300000"))`, `attestationTicket`). While a shop is open it is `mActiveShop : cShop*`, and `mShopBuyLimit` caps how many of one line the player buys at once (`ShopBuyLimit = 999`). The manager's request steps, `getShopListFunc`, `getGoodsListFunc`, `buyGoodsFunc` and `sellItemFunc`, drive the exchange with the server.

The open shop is a **`sItemManager::cShop`**. It knows its number (`mShopNo : u32`) and its kind, a `ShopType`: an item shop (`SHOP_TYPE_ITEM` 0), arms (`ARMS` 1), materials (`MATERIAL` 2), a general store (`GENERAL` 3) or one of three dogma shops (`DOGMA01` 4, `DOGMA02` 5, `DOGMA03` 6), with `SHOP_TYPE_NUM` 7. It holds the lines on sale (`mGoods : MtTypedArray<cShopGoods>`) and the goods table they came from (`mpGoodsList : rShopGoods*`), and whether a request is in flight and how it ended (`mIsBusy`, `mResult`). Its requests are templates, one per thing the player does: `getGoodsListReq(ShopNo)`, `buyGoodsReq(targetNo, goodsIndex, dealNum)` and `sellItemReq(StorageItemUIDListVec&)`. Four more, `canBuy(goodsIndex)`, `searchGoods`, `reduceStock` and `isAvailableCategory(ITEM_CATEGORY)`, are declared but have no code in the ELF.

Each line on sale is a **`cShopGoods : MtObject`** (`rShopGoods.h`). It points into the catalogue by category and item id (`mCategory : u8`, a `CATEGORY_TYPE`; `mID : u32`) and gives the price and the currency (`mPrice : u64`, `mGoldType : u8`). The server numbers the lines itself (`mGoodsIndex : u32`, which the file does not hold), and the purchase refers to that number. The rest says when and to whom the line is sold: how it is sold (`mSaleType`, a `SALE_TYPE`), the favour it requires (`mRequiedFavorite : u16`), its sale window (`mStartDate`, `mEndDate`), its stock and how it refills (`mStockNum`, `mMaxStockNum`, `mReplenishRate`, `mReplenishType`, `mInGameDays`), and `mRealDate`. The file form is an **`rShopGoods : rTable`**, a table of `cShopGoods` read by `loadData` (a [recorded body](../../reference/glossary.md#recorded-body), written by hand and checked against the ELF's code); the [class page](../../reference/resource-classes/game-data-tables/rShopGoods.md) has its layout.

The player sees the shop through **`uGUIShopBuy`**, the buy and sell menu, whose `loadResource` takes `RES_ID_SHOP_BUY_GUI` and `RES_ID_SHOP_GMD`. Its setup and the money display are recovered (`setupBuy`, `setupSell`, `setBuy`, `updateMoney` and `sellCallBack` are rendered), while `initBuy`, `setInfoBuy`, `setDecide` and `checkEnableUse` are stubs. Above it, `uGUIShop` and `uGUIShopTitle` head the shop (the ELF names `RES_ID_SHOP_GUI` and `RES_ID_SHOP_TITLE_GMD`), and `uGUIShopTitle` shows the wallet (`changeMoneyType`, `updateMoney`, both stubs).

**The bazaar.** Players trade with each other through **`sBazaarManager : cSystem`** (`sBazaarManager.h`), which keeps a control object for each view of the market:

- the player's own exhibits, at most five (`mCharInfoCtrl : cBazaarCharListCtrl`, each a `cBazaarCharListData`: `mState`, `mItemId`, `mNum`, `mPrice`, `mTime`, `mProceeds`, `mBazaarId`, `mSequence`; `DATA_MAX = 5`);
- the items on sale (`mItemListCtrl`, each a `cBazaarItemListData`: `mItemId`, `mEventNum`);
- one item's offers and its history of sales (`mItemInfoCtrl`, with `cBazaarItemInfoData` and `cBazaarItemHistoryData`: `mNum`, `mPrice`, `mCreated`);
- the price limits the server sets (`mItemPrimCtrl : cBazaarItemPrimLimit`: `mLow_pri`, `mHigh_pri`, `mNumLimit`);
- the exhibiting and the proceeds (`mExhibitItemCtrl`, `mProceedsCtrl`).

Each request keeps its own result (`mGetAnExhibitItemReqResult`, `mStartExhibitReqResult`, `mCancelExhibitReqResult` and the others). The `uGUIBazaar*` menus draw it: `DealSheet`, `History`, `ItemSearch`, `PopBuy`, `PopInfo`, `PopItemList` and `PopPriceSetting`.

**The gacha and GP.** The gacha is all menu and packet. `uGUIBoxGachaInfo` (72 methods) shows a box gacha, and its `GACHA_BTN_FLAG` bits say why the draw button is off: the box limit is reached (`BOUGHT_BOX_MAX` 1), there is not enough GP or not enough of the other currency (`GP_NOT_ENOUGH` 2, `CT_NOT_ENOUGH` 4), the price is not offered (`GP_NOT_LINEDUP` 8, `CT_NOT_LINEDUP` 16), or the box or the draw failed or is full (`BOX_FAIL` 32, `BOX_FULL` 64, `DRAW_FAIL` 128) *(the readings: inferred from the names)*. No client class holds a gacha's contents. `cLeverGacha`, despite its name, is a stick-input helper (`mOldLvLx`, `mOldMouseX`) and not part of the feature.

GP, the paid currency (`WALLET_POINT_TYPE_GP` 5), has its own menu, `uGUIGPShop`, the feature's largest class with 177 methods, with `uGUIGPShopDialog` and `uGUIGPConfirm` beside it. The player reaches it from the game menu, whose `uGUIGameMenu::GP_CONTENTS` lists what GP opens: `GP_SHOP` 0, `GP_STATUS` 1, `GP_CHARGE` 2, `GP_GACHA` 3, `GP_LOGIN_BONUS` 4, `GP_PSSTORE` 5 and `GP_CODE_INPUT` 6.

**The requests.** Whatever the shop, the request goes out through **`cNetGameServer`**, which sends it and keeps the answer. The goods list is `getShopGoodsList(shopId)`, a proven body that sends `Send_C2S_GET_SHOP_GOODS_LIST_REQ(shopId)` in request slot 357, its index in the game server's table of pending requests ([Parties](parties.md) explains it). The NPC shop has `buyShopGoods(goodsIndex, dealNum, storageType, price)` and `sellItem` besides; the bazaar `getBazaarItemInfo`, `getBazaarItemPrimLimit`, `cancelBazaarExhibit` and `restartBazaarExhibit`; the gacha `getGachaList`, `setGachaBuy` and `getBoxGachaItem`; the GP shop `getGPShopLineup`, `reqGPShopBuyItem` and `getGPValidList`; and the DLC `reqDLCLineupUse`.

Grouped by class name, the feature has 18 classes, 15 of them menus and GUI, and of its packets this page keeps 56 packets (51 [S2C](../../reference/glossary.md#packet-direction), 4 C2S, 1 L2C) of 67 the name tokens matched; the 11 dropped are the [clan](../../reference/glossary.md#clan) shop's, the job value shop's and a [quest](../../reference/glossary.md#quest)'s ([shop packets](../../reference/shops/packets.md)).

## How a purchase goes

This section follows a purchase from talking to a shopkeeper to the item landing in the bag; the server takes part at every step. In the diagram, boxes are the client's steps, the external ones the packets.

```mermaid
--8<-- "diagrams/feature-shops-life.mmd"
```

1. **The shop opens.** The NPC's shop is a `ShopType`; `getGoodsListReq(ShopNo)` queues a request whose `getGoodsListFunc` (a stub; IDA's decompilation of 0x7d8b10 corroborates) reads the number from the request's first parameter. For any number but 7 it calls `cNetGameServer::getShopGoodsList(shopId)`, which sends `C2S_GET_SHOP_GOODS_LIST_REQ`, and waits. *(Which NPC opens which number is the [stage](../../reference/glossary.md#stage)'s and the server's: the client code does not name it.)*
2. **The list.** The server answers `S2C_GET_SHOP_GOODS_LIST_RES` (`m_nResult`, `m_GoodsParamList : CDataGoodsParam[]`). `cShop::setGoodsList` (a stub of 1,320 bytes; its locals are `pPacket`, `list`, `pResParam`, `pGoods`, `category`) empties `mGoods` and, for each entry, looks the item up in the catalogue (`m_unItemID`) and builds a `cShopGoods` with `mID` the item id, `mPrice` the server's `m_unPrice`, `mGoodsIndex` the server's `m_unIndex`, `mCategory` taken from the item's `ITEM_CATEGORY` through a five-entry table (`USE_ITEM` to `CATEGORY_ITEM`, `MATERIAL_ITEM` to `CATEGORY_ELEMENT`, `ARMS` to `CATEGORY_ARMOR`, `KEY_ITEM` to `CATEGORY_ITEM`, `JOB_ITEM` to `CATEGORY_JOB`), and `mGoldType` 3 (`WALLET_POINT_TYPE_ORB`, the blood orbs) for the shops 4 to 6, `DOGMA01` to `DOGMA03`, and 1 (`WALLET_POINT_TYPE_GOLD`) for the others *(the assignments are IDA's decompilation of 0x7cf8a0, matched to DWARF's member offsets; the server's `m_unStock`, `m_unMaxStock` and `m_unRequireFavorite` are not copied there)*.
3. **Shop 7.** For `SHOP_TYPE_NUM` (7) the client sends nothing: `setGoodsList` lists every catalogue record whose `mGrade` is 0 *(IDA; a debug or test shop is inferred from its taking the enum's count as a number)*.
4. **The menu.** `uGUIShopBuy` shows the lines, their prices and the wallet (`updateMoney`), and caps the number at `mShopBuyLimit` *(inferred from the name; `setShopBuyLimit` stores 999 whatever it is given, an inlined body)*.
5. **A purchase.** `buyGoodsReq(targetNo, goodsIndex, dealNum)` queues `buyGoodsFunc` (a stub; locals `goodsIndex`, `dealNum`, `storageType`, `price`, `pGoods`), which finds the line by its index (`getGoodsInfo`, inlined there) and calls `cNetGameServer::buyShopGoods(goodsIndex, dealNum, storageType, price)`: `C2S_BUY_SHOP_GOODS_REQ` carries `m_unGoodsIndex`, `m_unNum`, `m_ucStorageType` and `m_unPrice`. The server answers `S2C_BUY_SHOP_GOODS_RES` with `m_ucPointType` and `m_unPoint`, the wallet that paid and its new balance; the item itself arrives as the items' update (`ITEM_NOTICE_TYPE_SHOP_GOODS_BUY` is the notice's type, an ELF string) *(the order is inferred from the packets and the request's locals)*.
6. **A sale.** `sellItemReq(StorageItemUIDListVec&)` sends the stacks' UIDs; `S2C_SELL_ITEM_RES` answers with the same wallet pair. The client sends no price: what an item fetches is the server's *(inferred from the request's members; the catalogue's `mPrice` is the one the menu can show)*.

### The bazaar

The bazaar follows the same pattern through `sBazaarManager`, whose requests are rendered and whose answers are stubs: `reqGetAnExhibitItemList` (the items on sale, `S2C_BAZAAR_GET_ITEM_LIST_RES`: `CDataBazaarItemNumOfExhibitionInfo`, an item id and how many offers), `reqGetAnExhibitItemInfo` (one item's offers, `GET_ITEM_INFO_RES`: `CDataBazaarItemInfo`, `m_ullBazaarId`, `m_usSequence`, the item, number and price, `m_llExhibitionTime`), `reqGetAnExhibitItemHistory` (`GET_ITEM_HISTORY_INFO_RES`, the past sales), `reqGetPrimLimit` (`GET_ITEM_PRICE_LIMIT_RES`, the lowest and highest price the server allows), `reqBazaarCharList` (one's own exhibits, `GET_CHARACTER_LIST_RES`: `CDataBazaarCharacterInfo`, `m_ucState`, `m_unProceeds`, `m_llExpire`), `reqStartExhibitItem`, `reqReStartExhibitItem`, `reqCancelExhibitItem` (`EXHIBIT_RES` returns the new `m_ullBazaarId`), and `reqGetBazaarProceeds` (`PROCEEDS_RES`; `C2S_BAZAAR_PROCEEDS_REQ` names the exhibit, the item and the storages to receive into). A purchase is `cNetGameServer::purchaseBazaarItem` (a stub). The prices, the limits, the expiry and the proceeds are all the server's; the client checks a price against `mLow_pri` and `mHigh_pri` before it asks *(inferred from the members; `setExhibitItemPrice` is a stub)*. Two GP course effects lengthen and shorten the exhibits (`GP_COURSE_EFFECT_BAZAAR_EXHIBIT_EXTEND` 9, `BAZAAR_RE_EXHIBIT_SHORTEN` 10).

### The gacha, the box gacha and GP

- **The gacha:** `S2C_GACHA_LIST_RES` sends each gacha whole (`CDataGachaInfo`: `m_unId`, the window `m_llBegin`, `m_llEnd`, the texts, `m_wstrListAddr`, `m_wstrImageAddr`, and the draw groups: `CDataGachaSettlementInfo`, the price, `m_unBasePrice`, the purchase counts and their caps; `CDataGachaDrawInfo`, the number drawn, `m_bIsBonus`, and the items with `m_unRank`, `m_unEffect` and `m_dProbability`). The draw goes through `cNetGameServer::setGachaBuy` (rendered); `S2C_GACHA_BUY_RES` returns what was drawn (`m_GachaItemList`). The odds the menu shows are the server's numbers.
- **The box gacha** is a gacha with a finite box (`CDataBoxGachaItemInfo::m_unItemStock`, `m_usDrawNum`); `C2S_BOX_GACHA_BUY_REQ` sends `m_unId`, `m_unDrawId`, `m_unSettlementId` and `m_unPrice`, and `S2C_BOX_GACHA_RESET_RES` refills it.
- **GP:** the balance (`S2C_GET_GP_RES`, `GET_GP_DETAIL_RES`: `CDataGPDetail`, `m_unGP`, `m_bIsFree`, `m_ullExpire`), the GP shop's lineups (items, [pawns](../../reference/glossary.md#pawn), courses: `GP_SHOP_GET_ITEM_LINEUP_RES`, `GET_PAWN_LINEUP_RES`, `GET_COURSE_LINEUP_RES`), and the courses: `CDataGPCourseInfo` (`m_unCourseID`, `m_wstrCourseName`, `m_ucAnnounceType`, a `E_GP_COURSE_ANNOUNCE_TYPE`, and `m_EffectUIDList`) and `CDataGPCourseValid` (one course a character holds, with `m_ullStartTime` and `m_ullEndTime`). The login server sends the course table itself at login (`L2C_GP_COURSE_GET_INFO_RES`, see [the session](session.md)); `S2C_GP_COURSE_START_NTC` and `END_NTC` start and end one. CAP, Capcom's own currency, converts to GP (`S2C_GET_CAP_TO_GP_CHANGE_LIST_RES`, `CHANGE_CAP_TO_GP_RES`).

## The resources

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rShopGoods](../../reference/resource-classes/game-data-tables/rShopGoods.md) | 7 | `sg300000: etc\goods_{item,equip,material,general,dogma01,dogma02,dogma03}.spg_tbl` | the archive, through `sItemManager::loadResource`'s ticket; no code of the shop reads them (below) |
| [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | | the menus' texts | `RES_ID_SHOP_GMD`, `RES_ID_SHOP_TITLE_GMD`, `RES_ID_BAZAAR_GMD`, `RES_ID_GACHA_GMD`, `RES_ID_GPSHOP_RES_GMD` |
| [rGUI](../../reference/resource-classes/gui-and-text/rGUI.md) | | the menus | `RES_ID_SHOP_GUI`, `RES_ID_SHOP_BUY_GUI`, `RES_ID_BOX_GACHA_INFO_GUI`, `RES_ID_GACHA_ANNOUNCE_GUI`, `RES_ID_GPSHOP_GUI`, `RES_ID_GPSHOP_DIALOG_GUI` |

The `RES_ID_` names are the ELF's strings. The seven tables are the feature's only data files; the whole feature has one resource class (`rShopGoods`, 7 files).

### The goods files

The seven files' names are the seven `ShopType`s: `goods_item` is `SHOP_TYPE_ITEM`, `goods_equip` `ARMS`, `goods_material` `MATERIAL`, `goods_general` `GENERAL`, and `goods_dogma01` to `03` the three `DOGMA` shops *(the pairing is inferred from the names and the order; no code joins them)*. Over their 104 records ([the full table](../../reference/shops/goods.md)):

- the four gold shops' 78 records all have the price 0, the dogma shops' 26 a price of 1 to 15 with `GoldType` 3, which is the code's `WALLET_POINT_TYPE_ORB` for those shops;
- the goods' `Category` follows the item's kind as the code's table does, `CATEGORY_ITEM` for 15 consumables and `CATEGORY_ELEMENT` for a material, except the weapons: of the 42 equipment records 16 are `CATEGORY_WEAPON` 1, which the code's table never gives;
- 46 of the 104 item ids (all the dogma shops', 16 of `goods_material`'s and 4 of `goods_general`'s) are not in the dump's catalogue;
- every record has `SALE_NORMAL` and `REPLENISH_GAME_DAYS`.

In build 02020005 the shop takes its lines from the server's packet (step 2), and no rendered body or stub's locals set `cShop::mpGoodsList`: the rendered `sItemManager` bodies only release it, and the ELF holds no `goods_` path. So the tables are *inferred* to be an earlier, client-side design of the shops that the server's list replaced: their zero prices and their ids missing from the catalogue fit that, and the members the packet does not carry (`mSaleType`, the dates, the replenishing) are the ones the server now decides. The tables carry no buy price for the server to take, and the season 1 client (build 01010004) holds the same `sg300000.arc` byte for byte.

What a server can take from the client for a shop is therefore which items it may sell, not at what price. The item list's `Price` ([rItemList](../../reference/resource-classes/game-data-other/rItemList.md)) is what a shop pays when the player sells, not what it asks. The tables' stock is 0 to 99 where the season 3 captures' goods lists carry 1 to 255; the 18 goods lists in those captures belong to two season 3 shops, neither of which the tables describe. Prices and stock for a 2.3 shop come from the server's own data, gathered from the players' wikis of the time.

**Data classes.** The classes these files hold are under [Game data tables](../../reference/data-classes/game-data-tables/index.md) ([`cShopGoods`](../../reference/data-classes/game-data-tables/cShopGoods.md), [`cShopGoods::rDate`](../../reference/data-classes/game-data-tables/cShopGoods.rDate.md)).

## Types and categories

The enums sort the shops and their currencies. They are DWARF's:

- **`sItemManager::cShop::ShopType`**, the seven NPC shops (above), and **`cShopGoods::CATEGORY_TYPE`** (`ITEM` 0, `WEAPON` 1, `ARMOR` 2, `ELEMENT` 3, `JOB` 4), the menu's tabs *(inferred from the names)*.
- **`cShopGoods::SALE_TYPE`** (`NORMAL` 0, `LIMITED` 1, `FAVORITE` 2) and **`REPLENISH_TYPE`** (`GAME_DAYS` 0, `REAL_DATE` 1): a line on sale always, for a time, or for an NPC's favour (`mRequiedFavorite`, and the packet's `m_unRequireFavorite`), and stock that comes back after in-game days or on a real date. Only the files use them.
- **`nCharacter::E_WALLET_POINT_TYPE`**, the currencies: `GOLD` 1, `RIM` 2, `ORB` 3 (blood orbs), `TICKET` 4, `GP` 5, `SUPPORT` 6, `JP_RESET` 7, `CP_RESET` 8. A shop's `mGoldType` and the buy and sell answers' `m_ucPointType` are one of them; `cShop::getPointType` returns one (inlined into `setGoodsList`).
- **`E_GP_COURSE_EFFECT`**, 37 effects a GP course grants ([`generated/shared/GpCourseEffect.h`](/recompilation/src/generated/shared/GpCourseEffect.h)): `INFINITE_REVIVE` 1, `STRAGE_EXTEND` 2, warp discounts, `SHOP_DISCOUNT` 8, the bazaar's two, experience and reward raises (`ENEMY_EXP_UP` 18, `JOB_POINT_UP` 24), `BLOOD_ORB_UP` 37. `CDataGPCourseEffectParam` carries one with two parameters (`m_unParam0`, `m_unParam1`) *(what each parameter means is the server's)*.
- **`uGUIBoxGachaInfo::GACHA_BTN_FLAG`** (above) and **`uGUIGameMenu::GP_CONTENTS`** (above), the menus' own.

## Client side and server side

Putting the pieces together, each side decides its own part of a purchase, as far as the evidence reaches.

- **The client decides** how a shop and the bazaar look, which tab a line goes in (from the catalogue's kind), which currency a shop is shown in (gold, or orbs for the dogma shops), the most of a line one buys at once (999), and, before it asks, whether the bag has room and the wallet enough *(inferred: `canBuy` has no code in the ELF and `checkEnableUse` is a stub)*.
- **The server decides** which lines a shop has, their prices, stock and favour; what a sale fetches; everything in the bazaar (the offers, the limits, the expiry, the proceeds); every gacha's contents, odds and prices; the GP balance and which courses a character holds. The ELF holds no server code: all of it is *inferred* from the packets.
- **Where the evidence stops:** the steps that apply an answer (`setGoodsList`, `buyGoodsFunc`, the bazaar's `set...ToServer`, `cNetGameServer::buyShopGoods`) are stubs, so this page reads them through their DWARF locals and IDA's decompilation; which NPC opens which shop number is not in the client's code.

## Two purchases, file by file

Two purchases make the rest concrete: one at an ordinary shop and one at a dogma shop, which takes orbs.

### A potion at the item shop

- **The shop:** `ShopType` `SHOP_TYPE_ITEM` 0; the request is `C2S_GET_SHOP_GOODS_LIST_REQ(0)`, and a line of the answer is a `CDataGoodsParam` with `m_unItemID` 34.
- **The line:** `setGoodsList` finds item 34 in the catalogue (`itemlist.ipa`'s record 0, "Healing Potion", `CATEGORY_USE_ITEM`) and builds a `cShopGoods` with `mID` 34, `mCategory` `CATEGORY_ITEM`, `mGoldType` 1 (gold), and the server's price and index.
- **The file beside it:** `goods_item.spg_tbl`'s first record has the same item, 34, with price 0, `MaxStockNum` 99, `StockNum` 30, `ReplenishRate` 5 and `InGameDays` 1: the stock rules the packet no longer carries.
- **The purchase:** `C2S_BUY_SHOP_GOODS_REQ` with the line's `m_unGoodsIndex`, the number, the storage (`m_ucStorageType`, an `nItem::E_STORAGE_TYPE`) and the price; the answer's `m_ucPointType` 1 and `m_unPoint`, the gold left.

### A crest at a dogma shop

- **The shop:** `SHOP_TYPE_DOGMA02` 5. Its lines get `mGoldType` 3, `WALLET_POINT_TYPE_ORB`: the dogma shops sell for blood orbs (`GP_COURSE_EFFECT_BLOOD_ORB_UP` raises what one earns).
- **The file beside it:** `goods_dogma02.spg_tbl`, 17 records, all `CATEGORY_ELEMENT` with `GoldType` 3 and prices 5 to 10, for items 1,293 to 1,311, none of which is in the dump's catalogue.
- **The tab:** a crest is a material in the catalogue (`ITEM_CATEGORY` 2), and the code's table puts a material under `CATEGORY_ELEMENT`, the tab the file gives it.

## Sources and method

- The classes, members, enums and parameter names: the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`sItemManager.h`, `rShopGoods.h`, `sBazaarManager.h`, `uGUIShopBuy.h`, `uGUIBoxGachaInfo.h`, `uGUIGameMenu.h`, `Protocol/PacketData/Shop.h`, `Bazaar.h`, `Gacha.h`, `BoxGacha.h`, `GP.h`, `Character.h`, `Protocol/UserSession/S2C.h`, `C2S.h`), and [`generated/shared/GpCourse.h`](/recompilation/src/generated/shared/GpCourse.h), `GpCourseEffect.h`.
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names. IDA 9.5 on a private copy of the database, read-only, decompiled `sItemManager::cShop::setGoodsList` (0x7cf8a0) and `sItemManager::getGoodsListFunc` (0x7d8b10), both stubs in the reconstruction, as corroboration.
- The packets: DWARF's packet classes whose names belong to the feature. The files: the seven tables and the catalogue of the [PC client](../../reference/glossary.md#pc-client)'s files (build 02030004) through [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s JSON.
- The ELF's strings: the `RES_ID_` names, `ITEM_NOTICE_TYPE_SHOP_GOODS_BUY`, and the absence of any `goods_` path.
