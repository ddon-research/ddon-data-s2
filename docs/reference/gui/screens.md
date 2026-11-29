# GUI screens

Every `uGUI*` class that has a [DTI](../glossary.md#dti) in the PS4 build 02020005, with its header and the function that opens it. The explanation of how a screen opens, and why a screen is a unit, is on [About the GUI](../../explanation/architecture/gui.md#who-opens-a-screen).

232 `uGUI*` classes have a DTI: the screens and their bases, the game's 179 that the export defines, the framework's, and 50 that the export does not render (†). Each one's header is DWARF's declaration file, under [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) unless the path says otherwise. 40 have an opener in a rendered body: 27 proven, and 13 only *[inferred](../glossary.md#inferred)* (an [approximate body](../glossary.md#approximate-body), or a factory that returns the screen to a caller not identified).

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
