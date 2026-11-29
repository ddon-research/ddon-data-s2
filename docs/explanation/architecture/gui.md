# About the GUI

Every screen of the game, from the title to the game menu, is drawn by one GUI framework. A screen is a unit like any other, built from a layout file into trees of objects and instances, and its texts and fonts are resources of their own. This page explains how those parts work together, then how the game builds its menus on top and which code opens which screen. It assumes [units](game-logic.md#units-and-move-lines) and the [resource system](../resources/lifecycle.md).

!!! warning "Partial"
    The classes and their links are [DWARF](../../reference/glossary.md#dwarf) declarations. Of the GUI code's methods with code (the `sGUI`, `uGUI`, `rGUI`, `cGUI`, `nGUI`, menu, layout, dialog and font files), 6,732 of 10,892 have a [rendered body](../../reference/glossary.md#rendered-body), real code in place of an empty one. How a frame lays out and draws a screen rests mostly on structure.

## The pieces

| Piece | Classes | Where |
| --- | --- | --- |
| The system | `sGUI : cSystem`, `sGUIExt : sGUI` | [`XFramework/sGUI.h`](/recompilation/src/XFramework/sGUI.h), [`DD_ONLINE/prog/sGUIExt.h`](/recompilation/src/DD_ONLINE/prog/sGUIExt.h) |
| A screen | `uGUI : uCoord`, a unit; the game's `uGUIBase : uGUI` and 179 `uGUI*` classes such as `uGUIMenuComm` | [`XFramework/uGUI.h`](/recompilation/src/XFramework/uGUI.h), [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |
| Its data | `rGUI : cResource`, the layout a `uGUI` is built from | [`XFramework/rGUI.h`](/recompilation/src/XFramework/rGUI.h) |
| Objects | `cGUIObject` and its kinds: `cGUIObjRoot`, `cGUIObj2D`, `cGUIObjNull`, `cGUIObjPolygon`, `cGUIObjTexture`, `cGUIObjTextureSet`, `cGUIObjTextureRef`, `cGUIObjMessage`, `cGUIObjText`, `cGUIObjScissorMask`, `cGUIObjColorAdjust`, `cGUIObjChildAnimationRoot` | [`XFramework/cGUIObject.h`](/recompilation/src/XFramework/cGUIObject.h) |
| Instances | `cGUIInstance` and its kinds: `cGUIInstRoot`, `cGUIInstNull`, `cGUIInstScissorMask`, `cGUIInstAnimation`, `cGUIInstAnimVariable`, `cGUIInstAnimControl` | [`XFramework/cGUIInstance.h`](/recompilation/src/XFramework/cGUIInstance.h) |
| Variables | `cGUIVariable`, `cGUIVarInt`, `cGUIVarFloat` | [`XFramework/cGUIVariable.h`](/recompilation/src/XFramework/cGUIVariable.h) |
| Text | `rGUIFont`, `rGUIMessage` (message tables), `rGUIIconInfo`, `cGUIMessageAnalyzer`, `cGUIFontFilter`, `sSystemFont` | `XFramework/`, [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |
| Menus and dialogs | `cMenuBase` and 190 `cMenu*` classes, `sMenu`, `sDialogBase`, `sCommonDialog`, `sLayout` and `rLayout` | [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/), [`XFramework/sCommonDialog.h`](/recompilation/src/XFramework/sCommonDialog.h) |
| Text input | `sInputText`, `sIME`, `sKeyboardInterface` | [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |

## A screen is a unit

A `uGUI` derives from `uCoord`, so a screen lives on a move line and is stepped and drawn like any other unit. It holds its resource (`mpResource`, an `rGUI`, set by the virtual `setResource`), an instance tree (`mpInstanceRoot` and one list per instance kind) and the objects (one list per object kind, from `mpObjTextList` to `mpObjRootList`). One block of memory holds them all (`mpBatchMemAlloc`), and a screen can be duplicated from another (`pDuplicateInstance`, `mpDuplicateMemAllocBuffer`).

The diagram shows how the GUI's parts refer to each other. An arrow points from a holder to what it holds or reads.

```mermaid
--8<-- "diagrams/architecture-gui-parts.mmd"
```

Legend: blue, objects in memory (XFramework classes); amber, resources loaded from files.

The system, `sGUI`, owns what screens share: up to eight fonts (`mpFontArray[8]`), a layout, icon and ruby font, the icon table (`nGUI::ICON_INFO`), message-tag buffers (`nGUI::MTAG`), the class information for objects and instances (`nGUI::CLASS_INFO`), and the language ids (`nGUI::LANGUAGE`). The frame steps the GUI at `MOVE_PROFILE_290_MOVE_GUI`, finishes it at `550_END_GUI`, and updates the dynamic font at `570_UPDATEDYNAMICFONT_GUI` ([Main loop and threads](main-loop/frame.md)).

## The game's screens

The game puts its interface in `uGUIBase` subclasses (179 `uGUI*` classes in [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/)) and drives menus through `cMenuBase` (190 `cMenu*` classes, among them the session menus `cMenuCreateGameSession` and `cMenuJoinGameSession`). `uGUIBaseExt : uGUIBase` is the game's extension point. Executors such as `cGUIContentsExecutor`, `cGUIClanExecutor` and `cGUIControlMgr` derive from `cUIObject`.

### Who opens a screen

A screen opens when code creates it and puts it on a move line, or hands it to `sGUIExt`. The reconstruction's bodies show four ways: `sGUIExt::newSingletonMenu(&uGUIX::DTI)`, `sGUIExt::setSingletonMenu(uGUIX::DTI.newInstance())`, `cMenuBase::registerGUI(uGUIX::DTI, line, group)`, and `new uGUIX` followed by `sUnit::addBottom(line, unit, group)` or `mUnitWatcher.addUnit(unit, line, group)`. An opener counts as proven when its body is proven from the [ELF](../../reference/glossary.md#elf) or is a [recorded body](../../reference/glossary.md#recorded-body), written by hand, that is proven equivalent to the ELF's code again on every check: 33 such edges open 27 screens.

There is no state diagram of the screens. A screen joins a move line beside the one that opened it, several run at once, and no body shows a return or an exit edge, so states that exclude each other would be a claim without evidence.

The game menu is the largest hub. `sGUIExt::createGameMenu` makes `uGUIGameMenu` the singleton menu, and each of its `evSelect*` handlers adds one screen with `mUnitWatcher.addUnit(new …, 18u, sUnitExt::GPT_UI_SUB)`: on move line 18, in the sub-screen group, beside the menu itself.

The diagram shows the screens the game menu opens. An arrow points from the opener to the screen it creates, labelled with the method that does it.

```mermaid
--8<-- "diagrams/architecture-gui-game-menu.mmd"
```

Legend: green, the game's classes ([`DD_ONLINE/prog`](/recompilation/src/DD_ONLINE/prog)). Eight more handlers (the map, the options twice, the communication menu three times, the tutorial and the login bonus) open screens through bodies the reconstruction renders only approximately; they are drawn once those bodies are proven.

### The screen catalogue

232 `uGUI*` classes have a [DTI](../../reference/glossary.md#dti): the screens and their bases. Each one's header is DWARF's declaration file, under [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) unless the path says otherwise. 40 have an opener in a rendered body: 27 proven, and 13 only *[inferred](../../reference/glossary.md#inferred)* (an [approximate body](../../reference/glossary.md#approximate-body), or a factory that returns the screen to a caller not yet identified).

| Screen | Header | Opened by |
| --- | --- | --- |
| `uGUIActionPalette` | `uGUIActionPalette.h` | `sGUIExt::createActionPalette` *(inferred)* |
| `uGUIAnnounce` | `uGUIAnnounce.h` | `sGUIExt::createEntryReadyAnnounce` |
| `uGUIArisenCardPop` | `uGUIArisenCardPop.h` | `uGUIArisenCard::startEditTitle` |
| `uGUIBazaar` | `uGUIBazaar.h` | `cMenuBazaarMenu::initBazaarMenu` *(inferred)* |
| `uGUIBoughtBox` | `uGUIBoughtBox.h` | `uGUIGameMenu::evSelectMenuBoughtBox` |
| `uGUIBoxGachaInfo` | `uGUIBoxGachaInfo.h` | `cMenuTreasuresLot::initTreasuresLotMenu` |
| `uGUIClanScout` | `uGUIClanScout.h` | `cMenuClanScoutEntryList::initClanScoutEntryList` |
| `uGUIClanScoutEntry` | `uGUIClanScout.h` | `cMenuClanScoutEntry::initClanScoutEntry` |
| `uGUIClanSearch` | `uGUIClanSearch.h` | `cMenuClanList::initClanList` |
| `uGUIClanStatus` | `uGUIClanStatus.h` | `cMenuClanInfoManager::initClanInfoManager` *(inferred)* |
| `uGUICraft` | `uGUICraft.h` | `cMenuCraftMenu::initCraftMenu` |
| `uGUIEntryBoard` | `uGUIEntryBoard.h` | `cMenuEntryBoardItemList::initEntryBoardItemList` |
| `uGUIGameMenu` | `uGUIGameMenu.h` | `sGUIExt::createGameMenu` |
| `uGUIGPShop` | `uGUIGPShop.h` | `uGUIGameMenu::evSelectShopGP`, `uGUIItemBase01::updateOnlineShop` |
| `uGUIGPShopDialog` | `uGUIGPShopDialog.h` | `uGUIGameMenu::evSelectShopCharge` |
| `uGUIHudCustomSkillPallet` | `uGUIHudCustomSkillPallet.h` | `sGUIExt::createHudCustomSkillPallet` |
| `uGUIItem01` | `uGUIItem01.h` | `uGUIStorage::createShareUnit` *(inferred)* |
| `uGUILoginBonus` | `uGUILoginBonus.h` | `uGUIGameMenu::evSelectLoginBonus` *(inferred)* |
| `uGUIMap` | `uGUIMap.h` | `uGUIGameMenu::evSelectMap` *(inferred)* |
| `uGUIMenuAreaInfo` | `uGUIMenuAreaInfo.h` | `uGUIGameMenu::evSelectAreaInfo` |
| `uGUIMenuCmdPawn` | `uGUIMenuCmdPawn.h` | `uGUIGameMenu::evSelectPawnOrder` |
| `uGUIMenuComm` | `uGUIMenuComm.h` | `uGUIGameMenu::evSelectMenuCommEmotion`, `evSelectMenuCommMyPhrase`, `evSelectMenuCommTmpPhrase` *(inferred)* |
| `uGUIMenuTutorial` | `uGUIMenuTutorial.h` | `uGUIGameMenu::evSelectTutorial` *(inferred)* |
| `uGUIMissionInfo` | `uGUIMissionInfo.h` | `cMenuInviteEntryBoardItem::initInviteEntryBoardItem` *(inferred)* |
| `uGUIMyRoomPopup` | `uGUIMyRoom.h` | `cFurnitureMenuFlow::onListInputEventDecide` |
| `uGUINewspaper` | `uGUINewspaper.h` | `uGUIGameMenu::evSelectNewsPaper` |
| `uGUIOption` | `uGUIOption.h` | `uGUIGameMenu::evSelectOptionChr`, `evSelectOptionSys` *(inferred)* |
| `uGUIPhoto` | `uGUIPhoto.h` | `uGUIGameMenu::evSelectPhoto` |
| `uGUIPhotoAlbum` | `uGUIPhotoAlbum.h` | `uGUIGameMenu::evSelectPhotoAlbum` |
| `uGUIPopDetail01` | `uGUIPopDetail01.h` | `uGUIArisenCard::initItemDetail` *(inferred)* |
| `uGUIPopTopSel` | `uGUIPopTopSel.h` | `cMenuBaggageMenu::initBaggageMenu`, `cMenuTreasuresLot::initTreasuresLotMenu` |
| `uGUIPSStore` | `uGUIPSStore.h` | `uGUIGameMenu::evSelectPSStore` |
| `uGUIQuestBoard` | `uGUIQuestBoard.h` | `sGUIExt::createQuestBoard` |
| `uGUIQuestDelivery` | `uGUIQuestDelivery.h` | `sGUIExt::createDelivery` *(inferred)* |
| `uGUIQuestList` | `uGUIQuestList.h` | `uGUIGameMenu::evSelectQuest` |
| `uGUIRankingBoard` | `uGUIRankingBoard.h` | `sGUIExt::createRankingBoard` |
| `uGUIRetry` | `uGUIRetry.h` | `cMenuPawnRevive::initPawnRevive` |
| `uGUISystemMsg` | `uGUISystemMsg.h` | `sGUIExt::createSystemMsg`, `uGUIAreaMaster::makeNotice`, `uGUIBoxGachaInfo::setupDialogResetMes`, `uGUINewspaper::setupDialog`, `uGUIQuestDelivery::setupDeliveryComplete` |
| `uGUITelop` | `uGUITelop.h` | `sGUIExt::createTelopFSM` |
| `uGUITutorialPop` | `uGUITutorialPop.h` | `aStage::execGameMenuOpen` *(inferred)* |

The other 192 have no opener in a rendered body. For 132, a function the reconstruction does not render calls the screen's constructor or loads its DTI (*lead*: a disassembly line, which points where to look and proves nothing). 60 show neither (*none*), among them 17 bases such as `uGUIBase` and `uGUIPopBase`; a screen with no reference outside its own code is probably created from a DTI chosen at run time, which is not measured. † marks a class the export does not render: its header is DWARF's alone.

??? info "The 192 screen classes without an opener in a rendered body"

    | Screen | Header | Opener |
    | --- | --- | --- |
    | `uGUI` | [`XFramework/uGUI.h`](/recompilation/src/XFramework/uGUI.h) | none |
    | `uGUIAchievement` | `uGUIAchievement.h`† | none |
    | `uGUIAim` | `uGUIAim.h` | lead |
    | `uGUIAreaMaster` | `uGUIAreaMaster.h` | lead |
    | `uGUIArisenCard` | `uGUIArisenCard.h` | lead |
    | `uGUIArisenCardPopPawn` | `uGUIArisenCardPopPawn.h` | lead |
    | `uGUIBase` | `uGUIBase.h` | lead |
    | `uGUIBaseExt` | `uGUIBaseExt.h` | none |
    | `uGUIBaseExtHud` | `uGUIBaseExt.h` | none |
    | `uGUIBaseExtWindow` | `uGUIBaseExt.h` | none |
    | `uGUIBazaarDealSheet` | `uGUIBazaarDealSheet.h` | lead |
    | `uGUIBazaarHistory` | `uGUIBazaarHistory.h` | lead |
    | `uGUIBazaarItem` | `uGUIItem01.h` | lead |
    | `uGUIBazaarItemSearch` | `uGUIBazaarItemSearch.h` | lead |
    | `uGUIBazaarPopBuy` | `uGUIBazaarPopBuy.h` | lead |
    | `uGUIBazaarPopInfo` | `uGUIBazaarPopInfo.h` | lead |
    | `uGUIBazaarPopItemList` | `uGUIBazaarPopItemList.h` | lead |
    | `uGUIBazaarPopPriceSetting` | `uGUIBazaarPopPriceSetting.h` | lead |
    | `uGUIBazaarStorage` | `uGUIItem01.h`† | lead |
    | `uGUIBrowserBG` | `uGUIBrowserBG.h` | lead |
    | `uGUICaplinkChat` | `uGUICaplinkChat.h` | lead |
    | `uGUICaplinkFilter` | `uGUICaplinkFilter.h` | lead |
    | `uGUICaplinkFriendList` | `uGUICaplinkFriendList.h` | lead |
    | `uGUICaplinkImageSelect` | `uGUICaplinkImageSelect.h` | lead |
    | `uGUICaplinkMailNotice` | `uGUICaplinkMailNotice.h` | lead |
    | `uGUICaplinkMenuBase` | `uGUICaplinkMenuBase.h` | none |
    | `uGUICaplinkMessage` | `uGUICaplinkMessage.h` | lead |
    | `uGUICaplinkProfile` | `uGUICaplinkProfile.h` | lead |
    | `uGUICaplinkProfileEdit` | `uGUICaplinkProfileEdit.h` | lead |
    | `uGUICaplinkTag` | `uGUICaplinkTag.h` | lead |
    | `uGUICaplinkTalk` | `uGUICaplinkTalk.h` | lead |
    | `uGUICaplinkTopMenu` | `uGUICaplinkTopMenu.h` | none |
    | `uGUICaplinkTrophyList` | `uGUICaplinkTrophyList.h` | lead |
    | `uGUICaplinkTrophyReceive` | `uGUICaplinkTrophyReceive.h` | lead |
    | `uGUICaplinkTrophyTop` | `uGUICaplinkTrophyTop.h` | lead |
    | `uGUICapLogo` | `uGUICapLogo.h`† | lead |
    | `uGUICharacter` | `uGUICharacter.h`† | none |
    | `uGUICharacterEdit` | `uGUICharacterEdit.h` | lead |
    | `uGUICharacterEditDialog` | `uGUICharacterEditDialog.h`† | none |
    | `uGUICharacterEditPopCard` | `uGUICharacterEditPopCard.h` | lead |
    | `uGUICharacterSelect` | `uGUICharacterSelect.h` | lead |
    | `uGUICharaEditPartsWrap` | `uGUICharaEditPartsWrap.h` | none |
    | `uGUIChargesHUD` | `uGUIChargesHUD.h` | lead |
    | `uGUIChat` | `uGUIChat.h` | lead |
    | `uGUIClanCreate` | `uGUIClanEdit.h`† | lead |
    | `uGUIClanEdit` | `uGUIClanEdit.h`† | lead |
    | `uGUIClanEditBase` | `uGUIClanEdit.h` | lead |
    | `uGUIClanEditCommon` | `uGUIClanEdit.h`† | none |
    | `uGUIClanEditInputName` | `uGUIClanEdit.h` | lead |
    | `uGUIClanEditInputNameBase` | `uGUIClanEdit.h` | none |
    | `uGUIClanEditInputNickname` | `uGUIClanEdit.h` | lead |
    | `uGUIClanEmblem` | `uGUIClanEmblem.h` | lead |
    | `uGUIClanList` | `uGUIClanList.h`† | lead |
    | `uGUIClanMemberSelect` | `uGUIClanStatus.h`† | lead |
    | `uGUIClanScoutBase` | `uGUIClanScout.h` | none |
    | `uGUIClanSearchBase` | `uGUIClanSearch.h` | none |
    | `uGUIClanSearchFilter` | `uGUIClanSearch.h`† | none |
    | `uGUIClanShop` | `uGUIClanShop.h`† | lead |
    | `uGUIClanStatusBase` | `uGUIClanStatus.h` | none |
    | `uGUIClock` | `uGUIClock.h`† | lead |
    | `uGUICommunityList` | `uGUICommunityList.h` | lead |
    | `uGUIContentsBoard` | `uGUIContentsBoard.h` | lead |
    | `uGUICredit` | `uGUICredit.h` | lead |
    | `uGUIDamage` | `uGUIDamage.h` | lead |
    | `uGUIDbgRect` | `uGUIDbgRect.h`† | none |
    | `uGUIDialogTextBox` | `uGUIDialogTextBox.h` | lead |
    | `uGUIDogmaOrb` | `uGUIDogmaOrb.h`† | none |
    | `uGUIEmblemEdit` | `uGUIEmblemEdit.h`† | lead |
    | `uGUIEngageInfo` | `uGUIEngageInfo.h` | lead |
    | `uGUIEntryBoardInfo` | `uGUIEntryBoardInfo.h` | lead |
    | `uGUIEntryBoardPopRecruit` | `uGUIEntryBoardPopRecruit.h` | lead |
    | `uGUIEntryBoardRecruit` | `uGUIEntryBoardRecruit.h` | lead |
    | `uGUIEntryBoardSearch` | `uGUIEntryBoardSearch.h`† | none |
    | `uGUIEventSkip` | `uGUIEventSkip.h` | lead |
    | `uGUIExHint` | `uGUIExHint.h`† | none |
    | `uGUIFKeyPalette` | `uGUIFKeyPalette.h` | lead |
    | `uGUIFreeGroupChat` | `uGUIFreeGroupChat.h` | none |
    | `uGUIGachaAnnounce` | `uGUIGachaAnnounce.h`† | lead |
    | `uGUIGainInfo` | `uGUIGainInfo.h` | lead |
    | `uGUIGauge` | `uGUIGauge.h` | lead |
    | `uGUIGaugeArts` | `uGUIGaugeArts.h` | lead |
    | `uGUIGaugeArtsV01_03` | `uGUIGaugeArtsV01_03.h` | lead |
    | `uGUIGaugeEnemy` | `uGUIGaugeEnemy.h` | lead |
    | `uGUIGaugeEnemyBoss` | `uGUIGaugeEnemyBoss.h` | lead |
    | `uGUIGaugeExp` | `uGUIGaugeExp.h` | lead |
    | `uGUIGaugeNpc` | `uGUIGaugeNpc.h` | lead |
    | `uGUIGaugeNpcBase` | `uGUIGaugeNpc.h` | none |
    | `uGUIGaugeSkill` | `uGUIGaugeSkill.h` | lead |
    | `uGUIGaugeSorcery` | `uGUIGaugeSorcery.h` | lead |
    | `uGUIGiveAndTake` | `uGUIGiveAndTake.h` | lead |
    | `uGUIGPConfirm` | `uGUIGPConfirm.h` | lead |
    | `uGUIHudJob10Gauge` | `uGUIHudJob10Gauge.h` | lead |
    | `uGUIIndicator` | `uGUIIndicator.h` | lead |
    | `uGUIInfo` | `uGUIInfo.h` | lead |
    | `uGUIInputText` | `uGUIInputText.h` | lead |
    | `uGUIItemAppraise` | `uGUIItemAppraise.h`† | none |
    | `uGUIItemBaggageEx` | `uGUIItemBaggageEx.h`† | lead |
    | `uGUIItemBase01` | `uGUIItem01.h` | none |
    | `uGUIItemIcon` | `uGUIUseItemBase.h`† | none |
    | `uGUIItemKeyItem01` | `uGUIItem01.h`† | none |
    | `uGUIJobExam` | `uGUIJobActivateTask.h`† | lead |
    | `uGUIJobMaster` | `uGUIJobMaster.h`† | lead |
    | `uGUIJobOrbTree` | `uGUIJobOrbTree.h`† | none |
    | `uGUIJobSelect` | `uGUIJobSelect.h` | lead |
    | `uGUIJobSelectCommon` | `uGUIJobSelectCommon.h`† | lead |
    | `uGUIKeyConfig` | `uGUIKeyConfig.h` | lead |
    | `uGUILoading` | `uGUILoading.h` | lead |
    | `uGUIMail` | `uGUIMail.h` | none |
    | `uGUIMailCreate` | `uGUIMailCreate.h`† | none |
    | `uGUIMailDetail` | `uGUIMailDetail.h` | none |
    | `uGUIMapMini` | `uGUIMapMini.h` | lead |
    | `uGUIMissionResult` | `uGUIMissionResult.h` | lead |
    | `uGUIMouseOverCursor` | `uGUIMouseOverCursor.h` | lead |
    | `uGUIMousePointer` | `uGUIMousePointer.h` | lead |
    | `uGUIMyRoom` | `uGUIMyRoom.h` | lead |
    | `uGUIMyRoomBase` | `uGUIMyRoom.h` | none |
    | `uGUINpcWindow` | `uGUINpcWindow.h` | lead |
    | `uGUIPartyList` | `uGUIPartyList.h` | none |
    | `uGUIPawnExpedition` | `uGUIPawnExpedition.h`† | none |
    | `uGUIPawnExpeditionResult` | `uGUIPawnExpeditionResult.h`† | lead |
    | `uGUIPawnReview` | `uGUIPawnReview.h` | none |
    | `uGUIPawnReviewEdit` | `uGUIPawnReviewEdit.h`† | none |
    | `uGUIPhotoUpload` | `uGUIPhotoUpload.h` | lead |
    | `uGUIPick01` | `uGUIPick01.h` | none |
    | `uGUIPlace` | `uGUIPlace.h` | lead |
    | `uGUIPointer` | `uGUIPointer.h` | lead |
    | `uGUIPopBase` | `uGUIPopBase.h` | none |
    | `uGUIPopBuffBonus` | `uGUIPopBuffBonus.h`† | lead |
    | `uGUIPopCmd01` | `uGUIPopCmd01.h` | lead |
    | `uGUIPopCnvWnd` | `uGUIPopCnvWnd.h` | lead |
    | `uGUIPopCraftDetail` | `uGUIPopCraftDetail.h` | lead |
    | `uGUIPopEventTop` | `uGUIPopEventTop.h` | lead |
    | `uGUIPopFilter` | `uGUIPopFilter.h` | lead |
    | `uGUIPopItemSelect` | `uGUIPopItemSelect.h`† | lead |
    | `uGUIPopListDialog` | `uGUIPopListDialog.h` | lead |
    | `uGUIPopNumber01` | `uGUIPopNumber01.h` | lead |
    | `uGUIPopPartyList` | `uGUIPopPartyList.h` | lead |
    | `uGUIPopPartyMember` | `uGUIPopPartyMember.h` | none |
    | `uGUIPopPawnList` | `uGUIPopPawnList.h` | none |
    | `uGUIPopPawnPoint` | `uGUIPopPawnPoint.h` | none |
    | `uGUIPopPlayerSearch` | `uGUIPopPlayerSearch.h`† | none |
    | `uGUIPopProfile` | `uGUIPopProfile.h` | lead |
    | `uGUIPopRimStone` | `uGUIPopRimStone.h`† | none |
    | `uGUIPopRmcQuestInfo` | `uGUIPopRmcQuestInfo.h` | lead |
    | `uGUIPopSkillInfo` | `uGUIPopSkillInfo.h` | lead |
    | `uGUIPPShop` | `uGUIPPShop.h`† | none |
    | `uGUIPPShopBuy` | `uGUIPPShopBuy.h`† | lead |
    | `uGUIPresetEquip` | `uGUIPresetEquip.h`† | lead |
    | `uGUIQuestActive` | `uGUIQuestActive.h` | lead |
    | `uGUIQuestBoardBase` | `uGUIQuestBoardBase.h` | none |
    | `uGUIQuestHistory` | `uGUIQuestHistory.h`† | none |
    | `uGUIQuestInfo` | `uGUIQuestInfo.h` | lead |
    | `uGUIQuestReward` | `uGUIQuestReward.h`† | lead |
    | `uGUIQueueAnnounce` | `uGUIQueueAnnounce.h` | none |
    | `uGUIQueueAnnounceCaution` | `uGUIQueueAnnounce.h`† | lead |
    | `uGUIQueueAnnounceLvUp` | `uGUIQueueAnnounceLvUp.h` | lead |
    | `uGUIQueueAnnouncePawn` | `uGUIQueueAnnounce.h`† | lead |
    | `uGUIQueueAnnounceQuest` | `uGUIQueueAnnounce.h`† | lead |
    | `uGUIQueueAnnounceQuestAllClear` | `uGUIQueueAnnounce.h`† | lead |
    | `uGUIQuickParty` | `uGUIQuickParty.h` | lead |
    | `uGUIQuickPartyCancel` | `uGUIPopPartyList.h` | none |
    | `uGUIRankUp` | `uGUIRankUp.h` | lead |
    | `uGUIRetrySelect` | `uGUIRetrySelect.h` | lead |
    | `uGUIRimStone` | `uGUIRimStone.h` | none |
    | `uGUIRimWarp` | `uGUIRimWarp.h` | lead |
    | `uGUISaveListComment` | `uGUISaveListComment.h` | lead |
    | `uGUIScheduler` | [`XFramework/uGUI.h`](/recompilation/src/XFramework/uGUI.h)† | none |
    | `uGUIServerSelect` | `uGUIServerSelect.h`† | none |
    | `uGUIServerSelectBase` | `uGUIServerSelect.h` | none |
    | `uGUIServerSelectSMENU` | `uGUIServerSelect.h` | none |
    | `uGUIServerSelectSMENUserver` | `uGUIServerSelect.h` | none |
    | `uGUIServerUIBase` | `uGUIServerUIBase.h` | none |
    | `uGUIServerUIDialog` | `uGUIServerUIDialog.h` | lead |
    | `uGUIServerUITimeEvent` | `uGUIServerUITimeEvent.h`† | lead |
    | `uGUIShakeEnemy` | `uGUIShakeEnemy.h` | lead |
    | `uGUIShakeStick` | `uGUIShakeStick.h` | lead |
    | `uGUIShop` | `uGUIShop.h`† | none |
    | `uGUIShopBuy` | `uGUIShopBuy.h` | lead |
    | `uGUIShopItem` | `uGUIItem01.h`† | lead |
    | `uGUIShopTitle` | `uGUIShopTitle.h` | lead |
    | `uGUISkill` | `uGUISkill.h` | none |
    | `uGUISkillLvUp` | `uGUISkillLvUp.h` | lead |
    | `uGUIsMenuBase` | `uGUIsMenuBase.h` | none |
    | `uGUIStorage` | `uGUIStorage.h` | none |
    | `uGUIStorageEx` | `uGUIStorageEx.h`† | lead |
    | `uGUISubtitles` | [`XFramework/uGUI.h`](/recompilation/src/XFramework/uGUI.h)† | none |
    | `uGUITextHud` | `uGUITextHud.h` | lead |
    | `uGUITitle` | `uGUITitle.h` | lead |
    | `uGUITouchTargetSelector` | `uGUIGaugeNpc.h` | lead |
    | `uGUITutorialAnnounce` | `uGUITutorialAnnounce.h` | lead |
    | `uGUIUseItemBase` | `uGUIUseItemBase.h` | none |
    | `uGUIWarehouseSelect` | `uGUIWarehouseSelect.h`† | lead |

The openers and their verdicts are measured on the reconstruction's rendered bodies, and the headers of the classes outside the export come from DWARF's declaration files.

## Resources

A screen's layout is an `rGUI` file; its texts come from `rGUIMessage` files; fonts are `rGUIFont`. The [PC client](../../reference/glossary.md#pc-client)'s `rGUI` and indexed `rGUIMessage` files differ from the PS4 layout and are translated ([PS4 and PC layouts](../resources/ps4-and-pc.md)). Each has its class page: [rGUI](../../reference/resource-classes/gui-and-text/rGUI.md), [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md), [rGUIFont](../../reference/resource-classes/gui-and-text/rGUIFont.md) and, for the icon tables, [rGUIIconInfo](../../reference/resource-classes/gui-and-text/rGUIIconInfo.md).
