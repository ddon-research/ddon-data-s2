// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

extern "C" int snj_browser_system_is_load_finish();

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

uGUIGameMenu::uGUIGameMenu() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mSubMenuRno = 0u;
    memset(mCategoryItem, 0, sizeof(mCategoryItem));
    mpInstNullAll = nullptr;
    mpObjPolyBannerMouseCollision = nullptr;
    mpInstAnimCursorBack = nullptr;
    mIsEntryBoard = false;
    mIsClanManager = false;
    mIsCaplink = false;
    mIsServerUI = false;
    mForceEnd = false;
    mIsMouseMode = false;
    mIsEnableExtraMenu = false;
    mIsRimWarp = false;
    mIsMenuSystem = false;
    mIsBrowser = false;
    mIsInitBrowser = false;
    mIsGacha = false;
    mCategoryPos = 0.0f;
    mContentsPos = 0.0f;
    mpBannerCloseCtrl = nullptr;
    mpBannerOpenCtrl = nullptr;
    mpLRCtrl = nullptr;
    mpHorizonCtrl = nullptr;
    for (u32 i = 0; i < CATEGORY_NUM; i++) {
        mpVerticalCtrl[i] = nullptr;
    }
    mReqMenuIdSCM = 0xffffffffu;
    mReqMenuInfoFlag = -1;
    mReqMenuInfoId = 0u;
    mIsGachaInit = false;
    mSubMode = SUBMODE_NONE;
    mFlowNo = 0;
    mpGUICaplinkMenu = nullptr;
    mpGUISystemMsg = nullptr;
    mEndSelect = SELECT_NONE;
    mEndSelectReq = SELECT_NONE;
    mpMoveSMenu = nullptr;
    mpGUIClanExecutor = nullptr;
    mBrowserSize = MtSize::Zero;
    mIsEnableBanner = false;
    mIsDispBanner = false;
    orBaseF(BASEF_AAM);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIGameMenu"), 0u, false);
}

__attribute__((noinline)) uGUIGameMenu::~uGUIGameMenu() {
    DDON_STUB("uGUIGameMenu::~uGUIGameMenu")
    /* stub */
}

f32 uGUIGameMenu::getMenuIconFixFrameFromMsgIdx(u32 uMsgIdx) {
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
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIOption), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 2400) = 0;
}

void uGUIGameMenu::evSelectOptionChr() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIOption), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 2400) = 2;
}

void uGUIGameMenu::evSelectMap() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMap), 18u, sUnitExt::GPT_UI_SUB);
    uGUIMap* pMap = static_cast<uGUIMap*>(mUnitWatcher.getUnit());
    if (pMap == nullptr) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(pMap);
    pMap->mLandType = static_cast<s32>(sGame::getInstance()->getLandIdFromStage(sGame::getInstance()->getStageNo()));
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

void uGUIGameMenu::evSelectRimWarp() {
    uGUIRimWarp* pRimWarp = new (16) uGUIRimWarp();
    // workaround
    constexpr size_t t1 = 0x8f0;
    constexpr size_t t2 = 0x90c;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pRimWarp) + t1) = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pRimWarp) + t2) = 0;
    mUnitWatcher.addUnit(pRimWarp, 18, sUnitExt::GPT_UI_SUB);
    mIsRimWarp = true;
}

void uGUIGameMenu::evSelectReturnExitGame() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mChatMacro.isCmdF(sGUIExt::cChatMacro::CMD_LOGOUT)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mChatMacro.clrCmdF(sGUIExt::cChatMacro::CMD_LOGOUT);
        createDialogLogOut(SELECT_LAUNCHER);
        return;
    }
    mEndSelectReq = SELECT_EXITGAME;
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->exitGUI();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->setMode(1);
        mpGUISystemMsg->setText(getGameMenuMsg(0x13), -1);
        mpGUISystemMsg->addChoiceInfo(getGameMenuMsg(0x2c), 0, nHuman::JOB_ID_NONE, -1, true);
        mpGUISystemMsg->addChoiceInfo(getGameMenuMsg(0x2d), 0, nHuman::JOB_ID_NONE, -1, true);
        mpGUISystemMsg->addChoiceInfo(getCmnMsg(5), 0, nHuman::JOB_ID_NONE, -1, true);
        mpGUISystemMsg->setDefaultChoicePos(2, -1);
        mpGUISystemMsg->setCancelChoicePos(2, -1);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
        mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
        mpGUISystemMsg->setOpenSE(0x26);
    }
}

void uGUIGameMenu::evSelectTutorial() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuTutorial), 18u, sUnitExt::GPT_UI_SUB);
    if (mUnitWatcher.getUnit() == nullptr) {
        return;
    }
    if (mSubMode != 1) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mUnitWatcher.getUnit()) + 6344) = 1;
}

void uGUIGameMenu::evSelectManual() {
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

void uGUIGameMenu::evSelectShopStatus() {
    uGUIGPShop* pshop = new (16u) uGUIGPShop;
    if (pshop != nullptr) {
        pshop->setStartType(uGUIGPShop::SHOPMENU_USED);
    }
    mUnitWatcher.addUnit(pshop, 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectShopCharge() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIGPShopDialog), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectInputCode() {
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
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuComm), 18u, sUnitExt::GPT_UI_SUB);
    uGUIMenuComm* pGUI = static_cast<uGUIMenuComm*>(mUnitWatcher.getUnit());
    if (pGUI == nullptr) {
        return;
    }
    pGUI->mVarFlow = 0;
}

void uGUIGameMenu::evSelectMenuCommTmpPhrase() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuComm), 18u, sUnitExt::GPT_UI_SUB);
    uGUIMenuComm* pGUI = static_cast<uGUIMenuComm*>(mUnitWatcher.getUnit());
    if (pGUI == nullptr) {
        return;
    }
    pGUI->mVarFlow = 1;
}

void uGUIGameMenu::evSelectMenuCommEmotion() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIMenuComm), 18u, sUnitExt::GPT_UI_SUB);
    uGUIMenuComm* pGUI = static_cast<uGUIMenuComm*>(mUnitWatcher.getUnit());
    if (pGUI == nullptr) {
        return;
    }
    pGUI->mVarFlow = 2;
}

void uGUIGameMenu::evSelectMenuBoughtBox() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUIBoughtBox), 18u, sUnitExt::GPT_UI_SUB);
}

void uGUIGameMenu::evSelectLoginBonus() {
    mUnitWatcher.addUnit(static_cast<uGUIBase*>(new (16u) uGUILoginBonus), 19u, sUnitExt::GPT_UI_SUB);
    uGUILoginBonus* pGUI = static_cast<uGUILoginBonus*>(mUnitWatcher.getUnit());
    if (pGUI == nullptr) {
        return;
    }
    pGUI->mIsCallFromMenu = true;
}

void uGUIGameMenu::evSelectTimeEvent() {
    static_cast<sGUIExt*>(sGUI::getInstance())->requestOpenServerUI(0u);
    mIsServerUI = true;
}

void uGUIGameMenu::evSelectUnitCreate() {
    const PARAM* pParam = getContents(getCategoryNo(), getContentsNo()).mpParam;
    if (pParam == nullptr) {
        return;
    }
    if (pParam->pDti == nullptr) {
        return;
    }
    uGUIBase* pUnit;
    MtObject* pObj = pParam->pDti->newInstance();
    kindCast<uGUIBase>(pUnit, pObj);
    if (pUnit != nullptr) {
        mUnitWatcher.addUnit(pUnit, 18, sUnitExt::GPT_UI_SUB);
    } else {
        delete pObj;
    }
}

__attribute__((weak)) void uGUIGameMenu::evSelectMenuSystem() {
    DDON_STUB("uGUIGameMenu::evSelectMenuSystem")
    /* stub */
}

void uGUIGameMenu::evGacha() {
    mIsGachaInit = false;
    mIsGacha = true;
}

void uGUIGameMenu::evEntryBoard() {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardItem()) {
        sMenu::getInstance()->mMenuContentsExecutor.initContentsExecutor(cMenuContentsExecutor::NONE_CONTENTS_TYPE, cMenuContentsExecutor::MENU_OPEN, 0u);
        mIsEntryBoard = true;
    } else {
        if (sPad::getInstance()->mPad[0].Data.On != 0) {
            mIsMouseMode = false;
            if (mpHorizonCtrl != nullptr) {
                adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
            } else {
                adjustContentsPos(0u, false);
            }
        }
        if (mUnitWatcher.isEnd()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
            sleep();
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
        }
    }
}

void uGUIGameMenu::wakeup(u32 uMenuId, bool changeFunc, s32 infoFlag, u32 infoId) {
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

void uGUIGameMenu::sleep() {
    setDraw(false);
    for (u32 i = 0; i < 7; i++) {
        if (mpVerticalCtrl[i] != nullptr) {
            mpVerticalCtrl[i]->setFocus(false);
        }
    }
    if (mpHorizonCtrl != nullptr) {
        mpHorizonCtrl->setFocus(false);
    }
    if (mpLRCtrl != nullptr) {
        mpLRCtrl->setFocus(false);
    }
    if (mpBannerOpenCtrl != nullptr) {
        mpBannerOpenCtrl->setFocus(false);
    }
    endInfoWindow();
    sleepBanner();
    static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(0);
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

void uGUIGameMenu::wakeupPrivate(bool changeFunc) {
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

void uGUIGameMenu::setupMoney(uGUIGameMenu::stMoney& money, u64 val) {
    if (money.mVal != val) {
        MtString str;
        cGUIUtility::makeNumberString(str, val, false);
        setObjectMessage(money.mpObjMsgVal, str.ptr(), 0, false);
        if (money.mpObjMsgVal != nullptr && money.mpObjMsgUnit != nullptr && money.mpObjTexCenter != nullptr && money.mpObjTexLeft != nullptr) {
            const f32 margin = getVariableInitParamS32FromId(7);
            const f32 width = margin + money.mpObjMsgVal->mMsgWidth;
            MtFloat2 size = money.mpObjTexCenter->getSize();
            size.x = width;
            money.mpObjTexCenter->setSize(size);
            money.mpObjTexLeft->setPositionX(money.mpObjTexCenter->getPositionX() - width);
        }
        money.mVal = val;
    }
}

void uGUIGameMenu::updateSelect() {
    // Approximate from the ELF
    if (!mUnitWatcher.isEnd()) {
        return;
    }
    uGUIBase* pGUIUnit = mUnitWatcher.getUnit();
    if (pGUIUnit != nullptr) {
        bool t0 = pGUIUnit->isStartEnd();
        if (mReqMenuIdSCM != 0xFFFFFFFFu) {
            mUnitWatcher.clear();
            if (sPad::getInstance()->mPad[0].Data.On != 0) {
                mIsMouseMode = false;
                if (mpHorizonCtrl != nullptr) {
                    adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                } else {
                    adjustContentsPos(0u, false);
                }
            }
            if (mUnitWatcher.isEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                sleep();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
            }
        } else {
            s32 t1 = mReqMenuInfoFlag;
            mUnitWatcher.clear();
            if (!t0 && (t1 <= -1)) {
                wakeupPrivate(true);
            } else {
                if (sPad::getInstance()->mPad[0].Data.On != 0) {
                    mIsMouseMode = false;
                    if (mpHorizonCtrl != nullptr) {
                        adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                    } else {
                        adjustContentsPos(0u, false);
                    }
                }
                if (mUnitWatcher.isEnd()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                    sleep();
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
                }
            }
        }
    } else {
        if (mReqMenuIdSCM != 0xFFFFFFFFu) {
            mUnitWatcher.clear();
            if (sPad::getInstance()->mPad[0].Data.On != 0) {
                mIsMouseMode = false;
                if (mpHorizonCtrl != nullptr) {
                    adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                } else {
                    adjustContentsPos(0u, false);
                }
            }
            if (mUnitWatcher.isEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                sleep();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
            }
        } else {
            s32 t1 = mReqMenuInfoFlag;
            mUnitWatcher.clear();
            if ((static_cast<unsigned long>(t1 <= -1) & 1) != 0) {
                wakeupPrivate(true);
            } else {
                if (sPad::getInstance()->mPad[0].Data.On != 0) {
                    mIsMouseMode = false;
                    if (mpHorizonCtrl != nullptr) {
                        adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                    } else {
                        adjustContentsPos(0u, false);
                    }
                }
                if (mUnitWatcher.isEnd()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                    sleep();
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIGameMenu::updateMenuSystem() {
    DDON_STUB("uGUIGameMenu::updateMenuSystem")
    /* stub */
}

void uGUIGameMenu::updateRimWarp() {
    // Approximate from the ELF
    if (!mUnitWatcher.isEnd()) {
        return;
    }
    uGUIRimWarp* pRimWarp = static_cast<uGUIRimWarp*>(mUnitWatcher.getUnit());
    if (pRimWarp != nullptr) {
        if (pRimWarp->mWarpResult != 0) {
            bool t0 = pRimWarp->isStartEnd();
            if (mReqMenuIdSCM == 0xFFFFFFFFu) {
                if (!t0 && (mReqMenuInfoFlag <= -1)) {
                    wakeupPrivate(true);
                } else {
                    if (sPad::getInstance()->mPad[0].Data.On != 0) {
                        mIsMouseMode = false;
                        if (mpHorizonCtrl != nullptr) {
                            adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                        } else {
                            adjustContentsPos(0u, false);
                        }
                    }
                    if (mUnitWatcher.isEnd()) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                        sleep();
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
                    }
                }
            } else {
                if (sPad::getInstance()->mPad[0].Data.On != 0) {
                    mIsMouseMode = false;
                    if (mpHorizonCtrl != nullptr) {
                        adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                    } else {
                        adjustContentsPos(0u, false);
                    }
                }
                if (mUnitWatcher.isEnd()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                    sleep();
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
                }
            }
            mUnitWatcher.clear();
        } else {
            mEndSelect = SELECT_WARP;
            mForceEnd = true;
            mUnitWatcher.mForceEnd = true;
            if (sPad::getInstance()->mPad[0].Data.On != 0) {
                mIsMouseMode = false;
                if (mpHorizonCtrl != nullptr) {
                    adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                } else {
                    adjustContentsPos(0u, false);
                }
            }
            if (mUnitWatcher.isEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                sleep();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
            }
            mUnitWatcher.clear();
        }
    } else {
        if (mReqMenuIdSCM == 0xFFFFFFFFu) {
            if ((static_cast<unsigned long>(mReqMenuInfoFlag <= -1) & 1) != 0) {
                wakeupPrivate(true);
            } else {
                if (sPad::getInstance()->mPad[0].Data.On != 0) {
                    mIsMouseMode = false;
                    if (mpHorizonCtrl != nullptr) {
                        adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                    } else {
                        adjustContentsPos(0u, false);
                    }
                }
                if (mUnitWatcher.isEnd()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                    sleep();
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
                }
            }
        } else {
            if (sPad::getInstance()->mPad[0].Data.On != 0) {
                mIsMouseMode = false;
                if (mpHorizonCtrl != nullptr) {
                    adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                } else {
                    adjustContentsPos(0u, false);
                }
            }
            if (mUnitWatcher.isEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                sleep();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
            }
        }
        mUnitWatcher.clear();
    }
    mIsRimWarp = false;
}

void uGUIGameMenu::updateBrowser() {
    // Approximate from the ELF
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        return;
    } else {
        if (!mIsInitBrowser) {
            f32 t0 = getScaleForDefaultResolution(1.0f);
            if (mBrowserUrl.mLength != 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->startBrowser(&mBrowserUrl.mStr[0], (-97.0f * t0) + static_cast<float>(sRender::getInstance()->mScreenSize.w), 114.0f * t0, static_cast<float>(mBrowserSize.w), static_cast<float>(mBrowserSize.h), true, true, 0u);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->startBrowser(static_cast<MT_CTSTR>(nullptr), (-97.0f * t0) + static_cast<float>(sRender::getInstance()->mScreenSize.w), 114.0f * t0, static_cast<float>(mBrowserSize.w), static_cast<float>(mBrowserSize.h), true, true, 0u);
            }
            mIsInitBrowser = true;
        }
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isExecBrowser()) {
            return;
        } else {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getBrowserResult() == nGUIExt::BROWSER_RESULT_CANCEL) {
                u32 v0_0 = mReqMenuIdSCM;
                for (unsigned int i0_1 = 1;;) {
                    if ((i0_1 - 1u) != 0) {
                        i0_1 += 0xFFFFFFFFu;
                    } else {
                        break;
                    }
                }
                if (v0_0 != 16) {
                    for (unsigned int i2_1 = 2;;) {
                        if ((i2_1 - 1u) != 0) {
                            i2_1 += 0xFFFFFFFFu;
                        } else {
                            break;
                        }
                    }
                    if (v0_0 != 17) {
                        wakeupPrivate(true);
                        mIsBrowser = false;
                        return;
                    }
                }
            }
        }
    }
    if (sPad::getInstance()->mPad[0].Data.On != 0) {
        mIsMouseMode = false;
        if (mpHorizonCtrl != nullptr) {
            adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
        } else {
            adjustContentsPos(0u, false);
        }
    }
    if (mUnitWatcher.isEnd()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
        sleep();
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
    }
    mIsBrowser = false;
}

void uGUIGameMenu::updateBanner() {
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & 16) || static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
        if (mpBannerCloseCtrl != nullptr) {
            mpBannerCloseCtrl->execute();
        }
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->setActiveEventBanner(false);
    sBrowser::getInstance()->callJSFunction("activeEnd()");
    wakeupPrivate(true);
}

void uGUIGameMenu::wakeupBanner() {
    // Approximate from the ELF
    bool t0 = mIsEnableBanner;
    if (!t0) {
        return;
    }
    sGUI* t1 = sGUI::getInstance();
    static_cast<sGUIExt*>(t1)->wakeupEventBanner();
    cGUIObjPolygon* t3 = mpObjPolyBannerMouseCollision;
    if (t3 != nullptr) {
        sGUI* t4 = sGUI::getInstance();
        s32 t5 = static_cast<sGUIExt*>(t4)->mBannerDispRect.r;
        s32 t6 = static_cast<sGUIExt*>(t4)->mBannerDispRect.t;
        MtVector4 frame72;
        frame72.x = static_cast<float>(t5);
        frame72.y = static_cast<float>(t6);
        frame72.z = 0.0f;
        frame72.w = 0.0f;
        t3->setPosition(frame72);
        cGUIObjPolygon* t7 = mpObjPolyBannerMouseCollision;
        unsigned int t8 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 8128);
        unsigned int t9 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 8132);
        unsigned int t10 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 8120);
        unsigned int t11 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t4) + 8124);
        MtFloat2 frame80;
        frame80.x = static_cast<float>(static_cast<int>(t8 - t10));
        frame80.y = static_cast<float>(static_cast<int>(t9 - t11));
        t7->setSize(frame80);
    }
    mIsDispBanner = true;
    sBrowser* t13 = sBrowser::getInstance();
    t13->resetJSCallback_jumpSetPosSize();
}

void uGUIGameMenu::jumpSetPosSizeCallback(s32& PosX, s32& PosY, s32& Width, s32& Height, MT_CTSTR Url) {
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
                memcpy(static_cast<void*>(&mBrowserUrl.mStr[0]), static_cast<const void*>(Url), (static_cast<int>(t2) <= 255) ? static_cast<unsigned int>(t2) : 255u);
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

void uGUIGameMenu::updateGacha() {
    if (!mIsGachaInit) {
        sMenu::getInstance()->getMenuTreasuresLot()->initTreasuresLotMenu(0, sUnit::getInstance()->getNextMoveLineId(getMoveLine()));
        mIsGachaInit = true;
    }
    if (sMenu::getInstance()->getMenuTreasuresLot()->moveTreasuresLotMenu() == 3) {
        mIsGacha = false;
        if (isImmediateMenu()) {
            evCtrlCancel(nullptr);
        } else {
            wakeupPrivate(true);
        }
    }
}

void uGUIGameMenu::updateEntryBoard() {
    // Approximate from the ELF
    if (sMenu::getInstance()->mMenuContentsExecutor.moveContentsExecutor() != nMenu::MENU_RET_EXIT) {
        return;
    }
    if (sPad::getInstance()->mPad[0].Data.On != 0) {
        mIsMouseMode = false;
        if (mpHorizonCtrl != nullptr) {
            adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
        } else {
            adjustContentsPos(0u, false);
        }
    }
    if (mUnitWatcher.isEnd()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
        sleep();
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
    }
    mIsEntryBoard = false;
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

void uGUIGameMenu::evSelectClanManager() {
    cGUIClanExecutor* const gui_clan_executor = new (16u) cGUIClanExecutor;
    if (gui_clan_executor != nullptr) {
        gui_clan_executor->start(cGUIClanExecutor::FLAG_GAME_MENU);
        mpGUIClanExecutor = gui_clan_executor;
        mIsClanManager = true;
    }
}

void uGUIGameMenu::updateClanManager() {
    // Approximate from the ELF
    if (mpGUIClanExecutor == nullptr) {
        return;
    }
    mpGUIClanExecutor->update();
    if (!mpGUIClanExecutor->isEnd()) {
        return;
    }
    mIsClanManager = false;
    if (mReqMenuIdSCM == 0xFFFFFFFFu) {
        if (mReqMenuInfoFlag <= -1) {
            if (mpGUIClanExecutor->mProc != cGUIClanExecutor::PR_STARTEND) {
                wakeupPrivate(true);
            } else {
                if (sPad::getInstance()->mPad[0].Data.On != 0) {
                    mIsMouseMode = false;
                    if (mpHorizonCtrl != nullptr) {
                        adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                    } else {
                        adjustContentsPos(0u, false);
                    }
                }
                if (mUnitWatcher.isEnd()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                    sleep();
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
                }
            }
        } else {
            if (sPad::getInstance()->mPad[0].Data.On != 0) {
                mIsMouseMode = false;
                if (mpHorizonCtrl != nullptr) {
                    adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
                } else {
                    adjustContentsPos(0u, false);
                }
            }
            if (mUnitWatcher.isEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
                sleep();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
            }
        }
    } else {
        if (sPad::getInstance()->mPad[0].Data.On != 0) {
            mIsMouseMode = false;
            if (mpHorizonCtrl != nullptr) {
                adjustContentsPos(static_cast<u32>((static_cast<unsigned int>(mpHorizonCtrl->getCurrentPos()) <= 5) ? mpHorizonCtrl->getCurrentPos() : 6), false);
            } else {
                adjustContentsPos(0u, false);
            }
        }
        if (mUnitWatcher.isEnd()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 32u);
            sleep();
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateExit);
        }
    }
    if (mpGUIClanExecutor == nullptr) {
        return;
    }
    delete mpGUIClanExecutor;
    mpGUIClanExecutor = nullptr;
}

void uGUIGameMenu::updateServerUI() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isActiveServerUI()) {
        const u32 t0 = mReqMenuIdSCM;
        u32 t1 = 0xffffffff;
        for (u32 i = 0; i < 0x37; i++) {
            if (i == 0x36) {
                t1 = i;
                break;
            }
        }
        if (t0 == t1) {
            if (sPad::getInstance()->mPad[0].Data.On != 0) {
                mIsMouseMode = false;
                adjustContentsPos(getCategoryNo(), false);
            }
            if (mUnitWatcher.isEnd()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 0x20);
                sleep();
                mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIGameMenu::updateExit);
            }
        } else {
            wakeupPrivate(true);
        }
        mIsServerUI = false;
    }
}

void uGUIGameMenu::setAllContentsVisible() {
    if (mpHorizonCtrl != nullptr) {
        s32 t0 = mpHorizonCtrl->getCurrentPos();
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[0].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[1].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[2].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[3].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[4].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[5].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[6].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[7].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 0);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[0].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 1);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[1].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 1);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[2].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 1);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[3].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 1);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[4].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 1);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[5].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 1);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[0].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 2);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[1].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 2);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[2].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 2);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[3].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 2);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[0].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[1].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[2].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[3].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[4].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[5].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[6].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[7].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 3);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[0].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 4);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[1].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 4);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[2].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 4);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[3].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 4);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[4].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 4);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[5].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 4);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[6].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 4);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[0].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 5);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[1].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 5);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[2].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 5);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[3].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 5);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[4].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 5);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[5].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 5);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[0].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 6);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[1].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 6);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[2].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 6);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[3].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 6);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[4].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 6);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[5].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 6);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[6].mpInstAnim), ((static_cast<unsigned int>(t0) <= 5) ? t0 : 6) == 6);
    } else {
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[0].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[1].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[2].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[3].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[4].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[5].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[6].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[0].mContents[7].mpInstAnim), true);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[0].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[1].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[2].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[3].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[4].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[1].mContents[5].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[0].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[1].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[2].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[2].mContents[3].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[0].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[1].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[2].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[3].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[4].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[5].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[6].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[3].mContents[7].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[0].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[1].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[2].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[3].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[4].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[5].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[4].mContents[6].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[0].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[1].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[2].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[3].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[4].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[5].mContents[5].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[0].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[1].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[2].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[3].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[4].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[5].mpInstAnim), false);
        setInstanceVisible(static_cast<cGUIInstance*>(mCategoryItem[6].mContents[6].mpInstAnim), false);
    }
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

void uGUIGameMenu::updateMoveContents(f32 delta_time) {
    for (u32 i = 0; i < CATEGORY_NUM; i++) {
        uGUIBase::cCalcMovePos& pos_ctrl = mCategoryItem[i].mPosCtrl;
        if (pos_ctrl.update(delta_time)) {
            for (u32 j = 0; j < CONTENTS_NUM[i]; j++) {
                stContentsItem& contents = getContents(i, j);
                const f32 offset = 35.0f * j;
                cGUIUtility::setPosY(contents.mpInstAnim, pos_ctrl.getPos() + offset);
            }
            updateContentsFocus(i);
        }
    }
    mCursor.update();
}

__attribute__((weak)) void uGUIGameMenu::updateCategoryFocus() {
    DDON_STUB("uGUIGameMenu::updateCategoryFocus")
    /* stub */
}

void uGUIGameMenu::updateContentsFocus(u32 categoryNo) {
    const u32 contentsNo = getContentsNo();
    const bool isEndMove = getCategory(categoryNo).mPosCtrl.isEnd();
    for (u32 i = 0; i < CONTENTS_NUM[categoryNo]; i++) {
        updateContentsFocus(getContents(categoryNo, i), contentsNo == i && isEndMove);
    }
}

void uGUIGameMenu::updateContentsFocus(uGUIGameMenu::stContentsItem& Contents, bool IsFocus) {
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

u32 uGUIGameMenu::evCtrlCancel(cControl::Message* msg) {
    checkMouseToPad();
    if (mUnitWatcher.isEnd()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(32);
        sleep();
        setNextFunc(&uGUIGameMenu::updateExit);
    }
    return 0;
}

__attribute__((weak)) u32 uGUIGameMenu::evCtrlCheck(cControl::Message* msg) {
    DDON_STUB("uGUIGameMenu::evCtrlCheck")
    return {};
}

u32 uGUIGameMenu::evCtrlTop(cControl::Message* msg) {
    if (sPad::getInstance()->mPad[0].Data.On != 0) {
        mIsMouseMode = false;
        s32 v0_0;
        if (mpHorizonCtrl == nullptr) {
            v0_0 = 0;
        } else {
            v0_0 = mpHorizonCtrl->getCurrentPos();
        }
        adjustContentsPos((static_cast<unsigned int>(v0_0) <= 5) ? static_cast<unsigned int>(v0_0) : 6u, false);
    }
    u32 b4_8;
    if (!mIsEnableBanner) {
        b4_8 = 0;
    } else {
        bool v2_3;
        if (msg == nullptr) {
            v2_3 = false;
        } else {
            if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                v2_3 = msg->click_vol == 1;
            } else {
                v2_3 = false;
            }
        }
        int t0 = snj_browser_system_is_load_finish();
        if (v2_3) {
            b4_8 = 0;
        } else {
            if (t0 == 0) {
                b4_8 = 0;
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->setActiveEventBanner(true);
                sBrowser::getInstance()->setJSCallback_jumpSetPosSize(static_cast<MtObject*>(this), static_cast<sBrowser::JSCallback_jumpSetPosSize>(&::uGUIGameMenu::jumpSetPosSizeCallback));
                sBrowser::getInstance()->callJSFunction("activeStart()");
                if (mCursor.mpInstance != nullptr) {
                    mCursor.mpInstance->setVisible(false);
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGameMenu::updateBanner);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                b4_8 = 1;
            }
        }
    }
    return b4_8;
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

MtObject* uGUIGameMenu::MyDTI::newInstance() const {
    return new (16u) uGUIGameMenu;
}

uGUIGameMenu::stCategoryItem::stCategoryItem() : mpInstNull(nullptr), mpInstAnimHit(nullptr), mpInstAnim(nullptr), mpObjTexIcon(nullptr), mpObjTexName(nullptr), mpObjPolyHit(nullptr), mpObjPolyHitDummy(nullptr) {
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

