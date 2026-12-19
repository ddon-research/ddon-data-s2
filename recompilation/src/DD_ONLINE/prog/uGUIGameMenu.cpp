// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "uGUIGameMenu.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cEndContentsManager.h"
#include "cGUIClanExecutor.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuBaseClan.h"
#include "cMenuEntryBoard.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBrowser.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sPad.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIBoughtBox.h"
#include "uGUICaplinkTopMenu.h"
#include "uGUIGPShop.h"
#include "uGUIGPShopDialog.h"
#include "uGUIInfo.h"
#include "uGUILoginBonus.h"
#include "uGUIMap.h"
#include "uGUIMenuAreaInfo.h"
#include "uGUIMenuCmdPawn.h"
#include "uGUIMenuComm.h"
#include "uGUIMenuTutorial.h"
#include "uGUINewspaper.h"
#include "uGUIOption.h"
#include "uGUIPSStore.h"
#include "uGUIPhoto.h"
#include "uGUIPhotoAlbum.h"
#include "uGUIQuestList.h"
#include "uGUIRimWarp.h"
#include "uGUISystemMsg.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 CONTENTS_NUM[7] = {
    8,
    6,
    4,
    8,
    7,
    6,
    7,
};

static const s32 tblMsgIdxGameMenu[55] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    10,
    11,
    12,
    13,
    14,
    15,
    16,
    17,
    18,
    19,
    20,
    21,
    22,
    23,
    24,
    25,
    26,
    27,
    28,
    29,
    30,
    31,
    32,
    33,
    34,
    35,
    36,
    37,
    38,
    39,
    40,
    41,
    42,
    43,
    44,
    45,
    46,
    47,
    48,
    49,
    50,
    51,
    22,
    52,
    54,
};

const MtDTI& uGUIGameMenu::getDTI() const {
    return uGUIGameMenu::DTI;
}

__attribute__((noinline)) uGUIGameMenu::~uGUIGameMenu() {
    DDON_STUB("uGUIGameMenu::~uGUIGameMenu")
    /* stub */
}

f32 uGUIGameMenu::getMenuIconFixFrameFromMsgIdx(u32 uMsgIdx) {
    // Approximate from the ELF
    float v0_4 = -1.0f;
    u32 i = 0;
    unsigned int i1_0;
    for (;;) {
        const PARAM* v1_2 = uGUIGameMenu::mpParamList[i];
        i1_0 = 0;
        for (;;) {
            if (v1_2[i1_0].msgIndex == uMsgIdx) {
                if (uMsgIdx == 13) {
                    return 7.0f;
                } else {
                    return static_cast<float>(i);
                }
            } else {
                if ((i1_0 + 1u) < CONTENTS_NUM[i]) {
                    i1_0 += 1u;
                } else {
                    break;
                }
            }
        }
        if ((i + 1u) <= 6u) {
            i = i + 1u;
        } else {
            break;
        }
    }
    return v0_4;
}

s32 uGUIGameMenu::getMsgIdxFromSCMMenuId(u32 uSCMMenuId) {
    if (uSCMMenuId <= 54u) {
        return tblMsgIdxGameMenu[uSCMMenuId];
    } else {
        return -1;
    }
}

u32 uGUIGameMenu::getSCMMenuIdFromMsgIdx(u32 uMsgIdx) {
    // Approximate from the ELF
    u32 i = 0;
    const int* p2 = tblMsgIdxGameMenu;
    do {
        if ((*p2) == static_cast<int>(uMsgIdx)) {
            return i;
        }
        i += 1u;
        p2 += static_cast<int>(1);
    } while (i <= 54u);
    return 0xFFFFFFFF;
}

void uGUIGameMenu::move() {
    mIsEnableExtraMenu = false;
    mUnitWatcher.uGUIBase::cUnitWatcher::update();
    this->uGUIBase::move();
}

void uGUIGameMenu::evSelectPawnOrder() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuCmdPawn), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectOptionSys() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIOption), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 2400) = 0;
}

void uGUIGameMenu::evSelectOptionChr() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIOption), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 2400) = 2;
}

void uGUIGameMenu::evSelectMap() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMap), 18u, sUnitExt::GPT_UI_SUB);
    uGUIMap* pMap = static_cast<uGUIMap*>(mUnitWatcher.getUnit());
    if (pMap == nullptr) {
        return;
    }
    sGUI* t6 = sGUI::getInstance();
    static_cast<sGUIExt*>(t6)->setFocusMap(pMap);
    sGame* t8 = sGame::getInstance();
    s32 t9 = t8->getStageNo();
    u32 t10 = t8->getLandIdFromStage(t9);
    pMap->mLandType = static_cast<s32>(t10);
}

void uGUIGameMenu::evSelectAreaInfo() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuAreaInfo), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectNewsPaper() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUINewspaper), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectQuest() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIQuestList), 18u, sUnitExt::GPT_UI_SUB);
}

__attribute__((weak)) void uGUIGameMenu::evSelectRimWarp() {
    uGUIRimWarp* pRimWarp = new (16) uGUIRimWarp();
    // workaround
    constexpr size_t t1 = 0x8f0;
    constexpr size_t t2 = 0x90c;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pRimWarp) + t1) = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pRimWarp) + t2) = 0;
    mUnitWatcher.addUnit(pRimWarp, 18, sUnitExt::GPT_UI_SUB);
    mIsRimWarp = true;
}

__attribute__((weak)) void uGUIGameMenu::evSelectReturnExitGame() {
    DDON_STUB("uGUIGameMenu::evSelectReturnExitGame")
    /* stub */
}

void uGUIGameMenu::evSelectTutorial() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuTutorial), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    if (mSubMode != 1) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 6344) = 1;
}

__attribute__((weak)) void uGUIGameMenu::evSelectManual() {
    MtString str;
    cGUIUtility::setURL(str, 1u, nullptr);
    MT_CTSTR t1 = str.ptr();
    mIsBrowser = true;
    mIsInitBrowser = false;
    mBrowserSize.w = 480;
    mBrowserSize.h = 500;
    if (mBrowserUrl.mStr != t1) {
        s32 t2 = static_cast<s32>(strlen(t1));
        u32 t3 = t2 <= 255 ? static_cast<u32>(t2) : 255u;
        mBrowserUrl.mLength = t3;
        if (t3 != 0u) {
            memcpy(mBrowserUrl.mStr, t1, t3);
            mBrowserUrl.mStr[t3] = 0;
        } else {
            mBrowserUrl.mStr[0] = 0;
        }
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 38u);
}

void uGUIGameMenu::evSelectSupport() {
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGameMenu::reportUrlRequestServer);
        mServerCommandStatusRsv = 485;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGameMenu::reportUrlCallBack);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGameMenu::reportUrlRequestServer);
        mServerCommandStatus = 485;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGameMenu::reportUrlCallBack);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
    mIsBrowser = true;
    static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 38u);
}

void uGUIGameMenu::evSelectPhoto() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIPhoto), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectPhotoAlbum() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIPhotoAlbum), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectShopGP() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIGPShop), 18u, sUnitExt::GPT_UI_SUB);
}

__attribute__((weak)) void uGUIGameMenu::evSelectShopStatus() {
    uGUIGPShop* pshop = new (16u) uGUIGPShop;
    if (pshop != nullptr) {
        pshop->setStartType(uGUIGPShop::SHOPMENU_USED);
    }
    mUnitWatcher.addUnit(pshop, 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectShopCharge() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIGPShopDialog), 18u, sUnitExt::GPT_UI_SUB);
}

__attribute__((weak)) void uGUIGameMenu::evSelectInputCode() {
    uGUIGPShopDialog* pcode = new (16u) uGUIGPShopDialog;
    if (pcode) {
        pcode->setStartType();
    }
    mUnitWatcher.addUnit(pcode, 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectPSStore() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIPSStore), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectMenuCommMyPhrase() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuComm), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 13768) = 0;
}

void uGUIGameMenu::evSelectMenuCommTmpPhrase() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuComm), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 13768) = 1;
}

void uGUIGameMenu::evSelectMenuCommEmotion() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuComm), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 13768) = 2;
}

void uGUIGameMenu::evSelectMenuBoughtBox() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIBoughtBox), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectLoginBonus() {
    // Approximate from the ELF
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUILoginBonus), 19u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 11800) = 1;
}

void uGUIGameMenu::evSelectTimeEvent() {
    static_cast<sGUIExt*>(sGUI::getInstance())->requestOpenServerUI(0u);
    mIsServerUI = true;
}

__attribute__((weak)) void uGUIGameMenu::evSelectUnitCreate() {
    DDON_STUB("uGUIGameMenu::evSelectUnitCreate")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::evSelectMenuSystem() {
    DDON_STUB("uGUIGameMenu::evSelectMenuSystem")
    /* stub */
}

void uGUIGameMenu::evGacha() {
    mIsGachaInit = false;
    mIsGacha = true;
}

__attribute__((weak)) void uGUIGameMenu::evEntryBoard() {
    DDON_STUB("uGUIGameMenu::evEntryBoard")
    /* stub */
}

void uGUIGameMenu::wakeup(u32 uMenuId, bool changeFunc, s32 infoFlag, u32 infoId) {
    // Approximate from the ELF
    if (uMenuId == 0xFFFFFFFFu) {
        if (infoFlag <= -1) {
            wakeupPrivate(changeFunc);
        } else {
            mReqMenuInfoFlag = infoFlag;
            mReqMenuInfoId = infoId;
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
    } else {
        mReqMenuIdSCM = uMenuId;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
}

__attribute__((weak)) void uGUIGameMenu::sleep() {
    DDON_STUB("uGUIGameMenu::sleep")
    /* stub */
}

bool uGUIGameMenu::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GAMEMENU_GUI"), 129u, 1454328857l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGameMenu::setup() {
    DDON_STUB("uGUIGameMenu::setup")
    /* stub */
}

void uGUIGameMenu::kill() {
    // Approximate from the ELF
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUICaplinkMenu != nullptr) {
        mpGUICaplinkMenu->kill();
        mpGUICaplinkMenu = nullptr;
    }
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    if (mpGUIClanExecutor != nullptr) {
        delete mpGUIClanExecutor;
        mpGUIClanExecutor = nullptr;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo() != nullptr) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo()->mFlowId != 1) {
            static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo()->setFlowId(0u);
        }
    }
    if (mIsDispBanner) {
        if (!mIsBrowser) {
            static_cast<sGUIExt*>(sGUI::getInstance())->sleepEventBanner();
        }
        mIsDispBanner = false;
    }
    sBrowser::getInstance()->resetJSCallback_jumpSetPosSize();
    this->uGUIBase::kill();
}

void uGUIGameMenu::updatePtr() {
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUICaplinkMenu == nullptr) {
        return;
    }
    if (mpGUICaplinkMenu->isEnable()) {
        return;
    }
    mpGUICaplinkMenu = nullptr;
}

bool uGUIGameMenu::isGameMenuCreate(uGUIBase* pGUI) {
    if (mUnitWatcher.getUnit() == nullptr) {
        if (mIsMenuSystem) {
            if (mpMoveSMenu != nullptr) {
                if (sMenu::getInstance()->checkMoveMenu(mpMoveSMenu, false)) {
                    if (mpMoveSMenu->mpGUIMenu == nullptr) {
                        return pGUI == mpMoveSMenu->mpRefGUI;
                    } else {
                        return pGUI == mpMoveSMenu->mpGUIMenu;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return pGUI == mUnitWatcher.getUnit();
    }
}

__attribute__((weak)) void uGUIGameMenu::wakeupPrivate(bool changeFunc) {
    // Approximate from the ELF
    if (mIsAttachedResource) {
        adjustCategoryPos(3);
        setFocusCategory();
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
    if ((t0 & 18439u) == 18434) {
        if (((t0 | 2048u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    s32 v2_7;
    if (mpHorizonCtrl == nullptr) {
        v2_7 = 0;
    } else {
        v2_7 = mpHorizonCtrl->getCurrentPos();
    }
    if (mpVerticalCtrl[0] != nullptr) {
        mpVerticalCtrl[0]->setFocus(true);
    }
    if (mpVerticalCtrl[1] != nullptr) {
        mpVerticalCtrl[1]->setFocus(true);
    }
    if (mpVerticalCtrl[2] != nullptr) {
        mpVerticalCtrl[2]->setFocus(true);
    }
    if (mpVerticalCtrl[3] != nullptr) {
        mpVerticalCtrl[3]->setFocus(true);
    }
    if (mpVerticalCtrl[4] != nullptr) {
        mpVerticalCtrl[4]->setFocus(true);
    }
    if (mpVerticalCtrl[5] != nullptr) {
        mpVerticalCtrl[5]->setFocus(true);
    }
    if (mpVerticalCtrl[6] != nullptr) {
        mpVerticalCtrl[6]->setFocus(true);
    }
    if (mpVerticalCtrl[(static_cast<unsigned int>(v2_7) <= 5) ? static_cast<unsigned int>(v2_7) : 6u] != nullptr) {
        mpVerticalCtrl[(static_cast<unsigned int>(v2_7) <= 5) ? static_cast<unsigned int>(v2_7) : 6u]->::cControl::mCtrlF = mpVerticalCtrl[(static_cast<unsigned int>(v2_7) <= 5) ? static_cast<unsigned int>(v2_7) : 6u]->::cControl::mCtrlF & 0xFFFFFFF7u;
    }
    if (mpHorizonCtrl != nullptr) {
        mpHorizonCtrl->setFocus(true);
    }
    if (mpLRCtrl != nullptr) {
        mpLRCtrl->setFocus(true);
    }
    mResult = RESULT_NONE;
    mForceEnd = false;
    mEndSelect = SELECT_NONE;
    if (changeFunc) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateWakeup);
    }
}

__attribute__((weak)) void uGUIGameMenu::updateInit() {
    DDON_STUB("uGUIGameMenu::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateWait() {
    DDON_STUB("uGUIGameMenu::updateWait")
    /* stub */
}

void uGUIGameMenu::updateExit() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo() != nullptr) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo()->mFlowId != 1) {
            static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo()->setFlowId(0u);
        }
    }
    if (mIsDispBanner) {
        if (!mIsBrowser) {
            static_cast<sGUIExt*>(sGUI::getInstance())->sleepEventBanner();
        }
        mIsDispBanner = false;
    }
    sBrowser::getInstance()->resetJSCallback_jumpSetPosSize();
    end();
}

__attribute__((weak)) void uGUIGameMenu::updateInfo() {
    DDON_STUB("uGUIGameMenu::updateInfo")
    /* stub */
}

__attribute__((weak)) bool uGUIGameMenu::startMenuFromInfo(u32 info_flag, u32 info_id) {
    DDON_STUB("uGUIGameMenu::startMenuFromInfo")
    return {};
}

void uGUIGameMenu::updateJoinPartyWait() {
    if (mSubMenuRno == 1) {
        if ((sMenu::getInstance()->mReadyCheck.moveReadyCheck() & -2) == 2) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
        }
    } else {
        if (mSubMenuRno == 0) {
            sMenu::getInstance()->mReadyCheck.initReadyCheck(0u);
            mSubMenuRno = mSubMenuRno + 1u;
        }
    }
}

void uGUIGameMenu::updateQuickReadyWait() {
    if (mSubMenuRno == 1) {
        if ((sMenu::getInstance()->mReadyCheck.moveReadyCheck() & -2) == 2) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
        }
    } else {
        if (mSubMenuRno == 0) {
            sMenu::getInstance()->mReadyCheck.initReadyCheck(1u);
            mSubMenuRno = mSubMenuRno + 1u;
        }
    }
}

void uGUIGameMenu::updateEntryBoardReadyWait() {
    if (mSubMenuRno == 1) {
        if ((sMenu::getInstance()->mReadyCheck.moveReadyCheck() & -2) == 2) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
        }
    } else {
        if (mSubMenuRno == 0) {
            sMenu::getInstance()->mReadyCheck.initReadyCheck(2u);
            mSubMenuRno = mSubMenuRno + 1u;
        }
    }
}

void uGUIGameMenu::updateInviteEntry() {
    if (mSubMenuRno == 1) {
        if (sMenu::getInstance()->mMenuContentsExecutor.moveContentsExecutor() == nMenu::MENU_RET_EXIT) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
        }
    } else {
        if (mSubMenuRno == 0) {
            sMenu::getInstance()->mMenuContentsExecutor.initContentsExecutor(cMenuContentsExecutor::NONE_CONTENTS_TYPE, cMenuContentsExecutor::INVITATION_OPEN, 0u);
            mSubMenuRno = mSubMenuRno + 1u;
        }
    }
}

__attribute__((weak)) void uGUIGameMenu::setupMoney(uGUIGameMenu::stMoney& money, u64 val) {
    DDON_STUB("uGUIGameMenu::setupMoney")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateSelect() {
    DDON_STUB("uGUIGameMenu::updateSelect")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateMenuSystem() {
    DDON_STUB("uGUIGameMenu::updateMenuSystem")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateRimWarp() {
    DDON_STUB("uGUIGameMenu::updateRimWarp")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateBrowser() {
    DDON_STUB("uGUIGameMenu::updateBrowser")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateBanner() {
    DDON_STUB("uGUIGameMenu::updateBanner")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::wakeupBanner() {
    DDON_STUB("uGUIGameMenu::wakeupBanner")
    /* stub */
}

void uGUIGameMenu::jumpSetPosSizeCallback(s32& PosX, s32& PosY, s32& Width, s32& Height, MT_CTSTR Url) {
    // Approximate from the ELF
    s32 t0 = Width;
    s32 t1 = Height;
    mIsBrowser = true;
    mIsInitBrowser = false;
    mBrowserSize.w = t0;
    mBrowserSize.h = t1;
    if (Url != nullptr) {
        if (Url != (&mBrowserUrl.mStr[0])) {
            size_t t2 = strlen(Url);
            mBrowserUrl.mLength = (static_cast<int>(t2) <= 255) ? static_cast<unsigned int>(t2) : 255u;
            if (((static_cast<int>(t2) <= 255) ? static_cast<unsigned int>(t2) : 255u) != 0) {
                memcpy(static_cast<void*>(&mBrowserUrl.mStr[0]), static_cast<const void*>(Url), static_cast<size_t>((static_cast<int>(t2) <= 255) ? static_cast<unsigned int>(t2) : 255u));
                mBrowserUrl.mStr[(static_cast<int>(t2) <= 255) ? static_cast<unsigned int>(t2) : 255u] = 0;
            } else {
                mBrowserUrl.mStr[0] = 0;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 35u);
            sleep();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 35u);
            sleep();
        }
    } else {
        mBrowserUrl.mStr[0] = 0;
        mBrowserUrl.mLength = 0;
        static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 35u);
        sleep();
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateBrowser);
}

__attribute__((weak)) void uGUIGameMenu::updateGacha() {
    DDON_STUB("uGUIGameMenu::updateGacha")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateEntryBoard() {
    DDON_STUB("uGUIGameMenu::updateEntryBoard")
    /* stub */
}

void uGUIGameMenu::updateWakeup() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->getGUIInfo()->setFlowId(2u);
    }
    wakeupBanner();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateWait);
    setWindowActive(true);
    if (mCursor.mpInstance == nullptr) {
        return;
    }
    mCursor.mpInstance->setVisible(true);
}

__attribute__((weak)) void uGUIGameMenu::evSelectClanManager() {
    cGUIClanExecutor* const gui_clan_executor = new (16u) cGUIClanExecutor;
    if (gui_clan_executor != nullptr) {
        gui_clan_executor->start(cGUIClanExecutor::FLAG_GAME_MENU);
        mpGUIClanExecutor = gui_clan_executor;
        mIsClanManager = true;
    }
}

__attribute__((weak)) void uGUIGameMenu::updateClanManager() {
    DDON_STUB("uGUIGameMenu::updateClanManager")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateServerUI() {
    DDON_STUB("uGUIGameMenu::updateServerUI")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::setAllContentsVisible() {
    DDON_STUB("uGUIGameMenu::setAllContentsVisible")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::adjustCategoryPos(s32 center_category) {
    DDON_STUB("uGUIGameMenu::adjustCategoryPos")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::adjustContentsPos(u32 category_no, bool isImmediate) {
    DDON_STUB("uGUIGameMenu::adjustContentsPos")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::setFocusCategory() {
    DDON_STUB("uGUIGameMenu::setFocusCategory")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateMoveContents(f32 delta_time) {
    DDON_STUB("uGUIGameMenu::updateMoveContents")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateCategoryFocus() {
    DDON_STUB("uGUIGameMenu::updateCategoryFocus")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateContentsFocus(u32 categoryNo) {
    DDON_STUB("uGUIGameMenu::updateContentsFocus")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateContentsFocus(uGUIGameMenu::stContentsItem& Contents, bool IsFocus) {
    if (Contents.mpInstAnim != nullptr) {
        const bool isEnable = Contents.mIsEnable && Contents.mIsEnableRT;
        const u32 seq_id = isEnable ? (IsFocus ? 4u : 6u) : (IsFocus ? 1000012u : 1000013u);
        Contents.mpInstAnim->setSequenceId(seq_id);
    
        if (Contents.mpParam != nullptr && Contents.mpParam->msgIndex == 50u) {
            const MtColor color = isEnable
                ? (IsFocus ? MtColor(0xff64aabcu) : MtColor(0xff508c9eu))
                : (IsFocus ? MtColor(0xff468294u) : MtColor(0xff326476u));
            setMessageColor(getObjectFromId(Contents.mpInstAnim, 2u), color);
        }
    }
    
    if (Contents.mpParam != nullptr) {
        const bool t1 = static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.isSCMDataEnable(
            cCharacterData::SCM::EXECTYPE_MENU, Contents.mpParam->msgIndex, 0u, 0.0f);
        if (Contents.mIconSCM.mpInstance != nullptr) {
            Contents.mIconSCM.mpInstance->setVisible(t1);
        }
    }
}

__attribute__((weak)) void uGUIGameMenu::initList() {
    DDON_STUB("uGUIGameMenu::initList")
    /* stub */
}

__attribute__((weak)) void uGUIGameMenu::updateEnableRealTime() {
    DDON_STUB("uGUIGameMenu::updateEnableRealTime")
    /* stub */
}

__attribute__((weak)) u32 uGUIGameMenu::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIGameMenu::evCtrlDecide")
    return {};
}

__attribute__((weak)) u32 uGUIGameMenu::evCtrlCancel(cControl::Message* msg) {
    DDON_STUB("uGUIGameMenu::evCtrlCancel")
    return {};
}

__attribute__((weak)) u32 uGUIGameMenu::evCtrlCheck(cControl::Message* msg) {
    DDON_STUB("uGUIGameMenu::evCtrlCheck")
    return {};
}

__attribute__((weak)) u32 uGUIGameMenu::evCtrlTop(cControl::Message* msg) {
    DDON_STUB("uGUIGameMenu::evCtrlTop")
    return {};
}

u32 uGUIGameMenu::evCtrlBanner(cControl::Message* msg) {
    if (mIsEnableBanner) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setActiveEventBanner(false);
        sBrowser::getInstance()->callJSFunction("activeEnd()");
        wakeupPrivate(true);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 uGUIGameMenu::evCtrlMove(cControl::Message* msg) {
    DDON_STUB("uGUIGameMenu::evCtrlMove")
    return {};
}

void uGUIGameMenu::createDialogLogOut(u32 uReqType) {
    // Approximate from the ELF
    mEndSelectReq = static_cast<SELECT>(uReqType);
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgGameMenu(), static_cast<u32>(static_cast<unsigned long>(uReqType == 4) | 40)), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgGameMenu(), static_cast<u32>(static_cast<unsigned long>(uReqType == 4) | 40)), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

bool uGUIGameMenu::reportUrlRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReportSiteAddress();
}

void uGUIGameMenu::reportUrlCallBack() {
    mIsBrowser = true;
    mIsInitBrowser = false;
    mBrowserSize.w = 480;
    mBrowserSize.h = 500;
    mBrowserUrl.mStr[0] = 0;
    mBrowserUrl.mLength = 0;
    static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
}

__attribute__((weak)) void uGUIGameMenu::adjustScale() {
    DDON_STUB("uGUIGameMenu::adjustScale")
    /* stub */
}

inline uGUIGameMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGameMenu::MyDTI uGUIGameMenu::DTI("uGUIGameMenu", &::uGUIBase::DTI, 10592ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIGameMenu::MyDTI::newInstance() const {
    return new (16u) uGUIGameMenu;
}

uGUIGameMenu::stCategoryItem::stCategoryItem() {
    DDON_STUB("uGUIGameMenu::stCategoryItem::stCategoryItem")
    /* stub */
}

const MtDTI& uGUIGameMenu::cGameMenuUnitWatcher::getDTI() const {
    return uGUIGameMenu::cGameMenuUnitWatcher::DTI;
}

void uGUIGameMenu::cGameMenuUnitWatcher::update() {
    this->uGUIBase::cUnitWatcher::update();
}

inline uGUIGameMenu::cGameMenuUnitWatcher::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGameMenu::cGameMenuUnitWatcher::MyDTI uGUIGameMenu::cGameMenuUnitWatcher::DTI("uGUIGameMenu::cGameMenuUnitWatcher", &::uGUIBase::cUnitWatcher::DTI, 56ul, 0u, 0u);

MtObject* uGUIGameMenu::cGameMenuUnitWatcher::MyDTI::newInstance() const {
    return new (16u) uGUIGameMenu::cGameMenuUnitWatcher;
}

