// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIOption.h"
#include "Protocol/PacketData/Character.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cKeyCustom.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../generated/shared/cPCGraphicOption.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenuKeyConfig.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rTblMenuOption.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIOption::getDTI() const {
    return uGUIOption::DTI;
}

void* uGUIOption::operator new(size_t sz, u32 align) {
    return uGUIOption::getAllocator()->memAlloc(sz, align, uGUIOption::DTI.getID());
}

uGUIOption::~uGUIOption() {
    cNetGameServer* v0_3 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_3 != nullptr) {
        if (sGame::getInstance() != nullptr) {
            if (sGame::getInstance()->mCharData.mCharData.mOption.mOnlineStatus != mReqOnlineStatusOld) {
                nCharacter::E_ONLINE_STATUS v0_2;
                if (sGame::getInstance()->mCharData.mCharData.mOption.mOnlineStatus > 3) {
                    v0_2 = nCharacter::ONLINE_STATUS_ONLINE;
                } else {
                    v0_2 = uGUIOption::onlineStatusTblId[sGame::getInstance()->mCharData.mCharData.mOption.mOnlineStatus];
                }
                v0_3->setOnlineStatus(v0_2, true);
            }
        }
    }
    if (sSavedata::getInstance() != nullptr) {
        if ((sGame::mpInstance) != nullptr) {
            updateReflectionData(&static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys, &(sGame::mpInstance)->mCharData.mCharData.mOption);
        }
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpTblMORes != nullptr) {
        mpTblMORes->release();
        mpTblMORes = nullptr;
    }
    if (mpGUIMsg != nullptr) {
        mpGUIMsg->release();
        mpGUIMsg = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUISubWindow != nullptr) {
        mpGUISubWindow->kill();
        mpGUISubWindow = nullptr;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF = static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & 0xFFFFFFFBu;
}

void uGUIOption::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIOption::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_OPTION_GUI"), 129u, 1418969807l))) == nullptr)) {
        return false;
    }
    if (mOptionType != 2) {
        if (mOptionType == 1) {
            if ((mpTblMORes == nullptr) && ((mpTblMORes = static_cast<rTblMenuOption*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENUOPTIONSYS_INTITLE_PS4_TMO"), 129u, 0l))) == nullptr)) {
                return false;
            }
        } else {
            if (mOptionType == 0) {
                if ((mpTblMORes == nullptr) && ((mpTblMORes = static_cast<rTblMenuOption*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENUOPTIONSYS_INSTAGE_PS4_TMO"), 129u, 0l))) == nullptr)) {
                    return false;
                }
            }
        }
    } else {
        if ((mpTblMORes == nullptr) && ((mpTblMORes = static_cast<rTblMenuOption*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENUOPTIONCHARACTER_TMO"), 129u, 0l))) == nullptr)) {
            return false;
        }
    }
    if ((mpGUIMsg == nullptr) && ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_OPTION_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIOption::setup() {
    DDON_STUB("uGUIOption::setup")
    /* stub */
}

void uGUIOption::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpTblMORes != nullptr) {
        mpTblMORes->release();
        mpTblMORes = nullptr;
    }
    if (mpGUIMsg != nullptr) {
        mpGUIMsg->release();
        mpGUIMsg = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUISubWindow == nullptr) {
        return;
    }
    mpGUISubWindow->kill();
    mpGUISubWindow = nullptr;
}

__attribute__((weak)) void uGUIOption::move() {
    DDON_STUB("uGUIOption::move")
    /* stub */
}

u8 uGUIOption::getOnlineStatusIndex(nCharacter::E_ONLINE_STATUS status) {
    // Approximate from the ELF
    u32 i = 0;
    const nCharacter::E_ONLINE_STATUS* p1 = uGUIOption::onlineStatusTblId;
    do {
        if ((*p1) == status) {
            return static_cast<unsigned char>(i);
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 3u);
    return 0;
}

nCharacter::E_ONLINE_STATUS uGUIOption::getOnlineStatus(u32 uIdx) {
    if (uIdx <= 3u) {
        return uGUIOption::onlineStatusTblId[uIdx];
    } else {
        return nCharacter::ONLINE_STATUS_ONLINE;
    }
}

__attribute__((weak)) void uGUIOption::moveInput() {
    DDON_STUB("uGUIOption::moveInput")
    /* stub */
}

void uGUIOption::moveEvent() {
    for (u32 i = 0; i <= 15u; i += 1u) {
        if (mPulldown[i].mpInstNull != nullptr) {
            if ((mPulldown[i].mpInstNull->mAttr & 1u) != 0) {
                if (mPulldown[i].mPulldown.moveEvent()) {
                    return;
                }
            }
        } else {
            if (mPulldown[i].mPulldown.moveEvent()) {
                return;
            }
        }
    }
    switch (getInputEvent() - 66u) {
        case 0:
        {
            if (mOptionType <= 1u) {
                if (memcmp(static_cast<const void*>(&static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mGamma), static_cast<const void*>(&mOptionSysTmp.mGamma), 60ul) == 0) {
                    if (mKeyCustomManagers.isExistChange(true)) {
                        createExitDialog();
                        return;
                    } else {
                        if (mIsEndSave) {
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateSaveData);
                            return;
                        } else {
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateExit);
                            return;
                        }
                    }
                } else {
                    createExitDialog();
                    return;
                }
            } else {
                if (memcmp(static_cast<const void*>(&(sGame::mpInstance)->mCharData.mCharData.mOption.mOnlineStatus), static_cast<const void*>(&mOptionChrTmp.mOnlineStatus), 96ul) != 0) {
                    createExitDialog();
                    return;
                } else {
                    if (mIsEndSave) {
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateSaveData);
                        return;
                    } else {
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateExit);
                        return;
                    }
                }
            }
            break;
        }
        case 1:
        {
            updateTab();
            updateDisp();
            return;
        }
        case 2:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWaitData);
            if (mpVLCtgr != nullptr) {
                if (mpVLCtgr->getCurrentPos() == mpVLCtgr->mOldPos) {
                    updatePage(false, true);
                    updateDisp();
                    return;
                } else {
                    updateTab();
                    updateDisp();
                    return;
                }
            } else {
                updateDisp();
                return;
            }
            break;
        }
        case 3:
        {
            updatePage(false, true);
            updateDisp();
            return;
        }
        case 4:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWait);
            if (mpHLAOI != nullptr) {
                mpHLAOI->setCurrentPos(0, false);
                updateDisp();
                return;
            } else {
                updateDisp();
                return;
            }
            break;
        }
        case 5:
        {
            if (mpHLAOI != nullptr) {
                mpHLAOI->setCurrentPos(0, false);
                updateDisp();
                return;
            } else {
                updateDisp();
                return;
            }
            break;
        }
        case 6:
        {
            evDataDecide();
            return;
        }
        case 7:
        {
            updateDisp();
            return;
        }
        case 8:
        {
            evAOIDecide();
            return;
        }
        case 9:
        {
            if (mOptionType <= 1u) {
                if (memcmp(static_cast<const void*>(&static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mGamma), static_cast<const void*>(&mOptionSysTmp.mGamma), 60ul) == 0) {
                    if (mKeyCustomManagers.isExistChange(true)) {
                        mIsEndSave = true;
                    }
                    saveOptionData();
                    return;
                } else {
                    mIsEndSave = true;
                    saveOptionData();
                    return;
                }
            } else {
                if (memcmp(static_cast<const void*>(&(sGame::mpInstance)->mCharData.mCharData.mOption.mOnlineStatus), static_cast<const void*>(&mOptionChrTmp.mOnlineStatus), 96ul) != 0) {
                    mIsEndSave = true;
                }
                saveOptionData();
                return;
            }
            break;
        }
        default:
        {
            return;
        }
    }
}

void uGUIOption::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWait);
}

void uGUIOption::updateWait() {
    mCsrCtgr.uGUIBase::cReferenceUIVlCursor::update();
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    if (mpVLCtgr != nullptr) {
        mpVLCtgr->mCtrlF = mpVLCtgr->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpHLTab != nullptr) {
        mpHLTab->mCtrlF = mpHLTab->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpHLAOI != nullptr) {
        mpHLAOI->mCtrlF = mpHLAOI->mCtrlF | 8u;
    }
    if (mpVLData != nullptr) {
        mpVLData->mCtrlF = mpVLData->mCtrlF | 8u;
    }
    if (mpCtrlApply != nullptr) {
        mpCtrlApply->mCtrlF = mpCtrlApply->mCtrlF & 0xFFFFFFF7u;
    }
    scrollPageNull();
}

__attribute__((weak)) void uGUIOption::updateWaitData() {
    DDON_STUB("uGUIOption::updateWaitData")
    /* stub */
}

__attribute__((weak)) void uGUIOption::updateWaitDataPulldown() {
    DDON_STUB("uGUIOption::updateWaitDataPulldown")
    /* stub */
}

void uGUIOption::updateWaitCalibration() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWaitData);
}

void uGUIOption::updateWaitKeyConfig() {
    if (sMenu::getInstance()->mMenuKeyConfig.move() != nMenu::MENU_RET_EXIT) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWaitData);
}

void uGUIOption::updateWaitKeyJobLink() {
    if (sMenu::getInstance()->mMenuKeyJobLink.move() != nMenu::MENU_RET_EXIT) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWaitData);
}

__attribute__((weak)) void uGUIOption::setIdxPulldown(u32 pulldownId) {
    DDON_STUB("uGUIOption::setIdxPulldown")
    /* stub */
}

void uGUIOption::updateSaveData() {
    if (mpVLCtgr != nullptr) {
        mpVLCtgr->mCtrlF = mpVLCtgr->mCtrlF | 8u;
    }
    if (mpHLTab != nullptr) {
        mpHLTab->mCtrlF = mpHLTab->mCtrlF | 8u;
    }
    if (mpHLAOI != nullptr) {
        mpHLAOI->mCtrlF = mpHLAOI->mCtrlF | 8u;
    }
    if (mpVLData != nullptr) {
        mpVLData->mCtrlF = mpVLData->mCtrlF | 8u;
    }
    if (mpCtrlApply != nullptr) {
        mpCtrlApply->mCtrlF = mpCtrlApply->mCtrlF | 8u;
    }
    if (mOptionType <= 1u) {
        static_cast<sSavedataExt*>(sSavedata::getInstance())->saveData(SAVEDATA_TYPE_MAIN);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateExit);
}

void uGUIOption::updateExit() {
    end();
}

__attribute__((weak)) void uGUIOption::evDataDecide() {
    DDON_STUB("uGUIOption::evDataDecide")
    /* stub */
}

void uGUIOption::evAOIDecide() {
    if (mpHLAOI != nullptr) {
        if (mpHLAOI->mCurrentPos != 0) {
            createInitializeDialog();
        } else {
            if (mOptionType <= 1u) {
                if (memcmp(static_cast<const void*>(&static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mGamma), static_cast<const void*>(&mOptionSysTmp.mGamma), 60ul) == 0) {
                    if (mKeyCustomManagers.isExistChange(true)) {
                        mIsEndSave = true;
                    }
                } else {
                    mIsEndSave = true;
                }
            } else {
                if (memcmp(static_cast<const void*>(&(sGame::mpInstance)->mCharData.mCharData.mOption.mOnlineStatus), static_cast<const void*>(&mOptionChrTmp.mOnlineStatus), 96ul) != 0) {
                    mIsEndSave = true;
                }
            }
            saveOptionData();
        }
    } else {
        if (mOptionType <= 1u) {
            if (memcmp(static_cast<const void*>(&static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mGamma), static_cast<const void*>(&mOptionSysTmp.mGamma), 60ul) == 0) {
                if (mKeyCustomManagers.isExistChange(true)) {
                    mIsEndSave = true;
                }
            } else {
                mIsEndSave = true;
            }
        } else {
            if (memcmp(static_cast<const void*>(&(sGame::mpInstance)->mCharData.mCharData.mOption.mOnlineStatus), static_cast<const void*>(&mOptionChrTmp.mOnlineStatus), 96ul) != 0) {
                mIsEndSave = true;
            }
        }
        saveOptionData();
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWaitData))) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWaitData);
    }
    updateDisp();
}

u32 uGUIOption::evCtrlCtgrEnd(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIOption::evCtrlCtgrMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIOption::evCtrlCtgrDecide(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIOption::evCtrlTabMove(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender->mItemNum > 1) {
                setInputEvent(69u);
            }
        } else {
            setInputEvent(69u);
        }
    } else {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIOption::evCtrlDataCancel(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIOption::evCtrlDataMove(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

__attribute__((weak)) u32 uGUIOption::evCtrlDataDecide(cControl::Message* msg) {
    DDON_STUB("uGUIOption::evCtrlDataDecide")
    return {};
}

u32 uGUIOption::evCtrlAOIMove(cControl::Message* msg) {
    setInputEvent(73u);
    return 0;
}

u32 uGUIOption::evCtrlApplyApply(cControl::Message* msg) {
    setInputEvent(75u);
    return 0;
}

void* uGUIOption::getOptionParamHandle(u32 uIdx, u32 uType) {
    // Approximate from the ELF
    u8* v0_1;
    u8* v0_2;
    if (uType == 2) {
        v0_1 = &static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mGamma;
        v0_2 = &(sGame::mpInstance)->mCharData.mCharData.mOption.mOnlineStatus;
    } else {
        if (uType == 1) {
            v0_1 = &mOptionSysInit.mGamma;
            v0_2 = &mOptionChrInit.mOnlineStatus;
        } else {
            v0_1 = &mOptionSysTmp.mGamma;
            v0_2 = &mOptionChrTmp.mOnlineStatus;
        }
    }
    u8* v24_0;
    if (static_cast<int>(uIdx) <= 66) {
        switch (uIdx - 1u) {
            case 0:
            {
                v24_0 = v0_1;
                return static_cast<void*>(v24_0);
            }
            case 9:
            {
                v24_0 = &v0_1[1];
                return static_cast<void*>(v24_0);
            }
            case 10:
            {
                v24_0 = &v0_1[2];
                return static_cast<void*>(v24_0);
            }
            case 11:
            {
                v24_0 = &v0_1[3];
                return static_cast<void*>(v24_0);
            }
            case 12:
            {
                v24_0 = &v0_1[4];
                return static_cast<void*>(v24_0);
            }
            case 13:
            {
                v24_0 = &v0_1[5];
                return static_cast<void*>(v24_0);
            }
            case 14:
            {
                v24_0 = &v0_1[6];
                return static_cast<void*>(v24_0);
            }
            case 15:
            {
                v24_0 = &v0_1[7];
                return static_cast<void*>(v24_0);
            }
            case 16:
            {
                v24_0 = &v0_1[8];
                return static_cast<void*>(v24_0);
            }
            case 17:
            {
                v24_0 = &v0_1[9];
                return static_cast<void*>(v24_0);
            }
            case 18:
            {
                v24_0 = &v0_1[11];
                return static_cast<void*>(v24_0);
            }
            case 19:
            {
                v24_0 = &v0_1[12];
                return static_cast<void*>(v24_0);
            }
            case 20:
            {
                v24_0 = &v0_1[13];
                return static_cast<void*>(v24_0);
            }
            case 21:
            {
                v24_0 = &v0_1[14];
                return static_cast<void*>(v24_0);
            }
            case 22:
            {
                v24_0 = &v0_1[16];
                return static_cast<void*>(v24_0);
            }
            case 23:
            {
                v24_0 = &v0_2[38];
                return static_cast<void*>(v24_0);
            }
            case 24:
            {
                v24_0 = &v0_2[41];
                return static_cast<void*>(v24_0);
            }
            default:
            {
                v24_0 = nullptr;
                return static_cast<void*>(v24_0);
            }
        }
    }
    u8* v23_8;
    if (static_cast<int>(uIdx) <= 164) {
        switch (uIdx - 67u) {
            case 0:
            {
                v24_0 = v0_2;
                return static_cast<void*>(v24_0);
            }
            case 1:
            {
                v24_0 = &v0_1[19];
                return static_cast<void*>(v24_0);
            }
            case 2:
            {
                v24_0 = &v0_1[20];
                return static_cast<void*>(v24_0);
            }
            case 3:
            {
                v24_0 = &v0_2[4];
                return static_cast<void*>(v24_0);
            }
            case 4:
            {
                v24_0 = &v0_2[8];
                return static_cast<void*>(v24_0);
            }
            case 5:
            {
                v24_0 = &v0_1[23];
                return static_cast<void*>(v24_0);
            }
            case 7:
            {
                v24_0 = &v0_2[11];
                return static_cast<void*>(v24_0);
            }
            case 8:
            {
                v24_0 = &v0_2[39];
                return static_cast<void*>(v24_0);
            }
            case 9:
            {
                v24_0 = &v0_2[14];
                return static_cast<void*>(v24_0);
            }
            case 10:
            {
                v24_0 = &v0_1[18];
                return static_cast<void*>(v24_0);
            }
            case 12:
            {
                v24_0 = &v0_2[17];
                return static_cast<void*>(v24_0);
            }
            case 13:
            {
                v24_0 = &v0_2[18];
                return static_cast<void*>(v24_0);
            }
            case 14:
            {
                v24_0 = &v0_2[19];
                return static_cast<void*>(v24_0);
            }
            case 15:
            {
                v24_0 = &v0_2[20];
                return static_cast<void*>(v24_0);
            }
            case 16:
            {
                v24_0 = &v0_2[21];
                return static_cast<void*>(v24_0);
            }
            case 17:
            {
                v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[4];
                break;
            }
            case 18:
            {
                v24_0 = &v0_2[28];
                return static_cast<void*>(v24_0);
            }
            case 19:
            {
                v24_0 = &v0_2[29];
                return static_cast<void*>(v24_0);
            }
            case 20:
            {
                v24_0 = &v0_2[30];
                return static_cast<void*>(v24_0);
            }
            case 21:
            {
                v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[6];
                break;
            }
            case 22:
            {
                v24_0 = &v0_2[31];
                return static_cast<void*>(v24_0);
            }
            case 23:
            {
                v24_0 = &v0_2[32];
                return static_cast<void*>(v24_0);
            }
            case 24:
            {
                v24_0 = &v0_2[33];
                return static_cast<void*>(v24_0);
            }
            case 25:
            {
                v24_0 = &v0_2[34];
                return static_cast<void*>(v24_0);
            }
            case 26:
            {
                v24_0 = &v0_2[35];
                return static_cast<void*>(v24_0);
            }
            case 27:
            {
                v24_0 = &v0_2[40];
                return static_cast<void*>(v24_0);
            }
            case 28:
            {
                v24_0 = &v0_2[42];
                return static_cast<void*>(v24_0);
            }
            case 29:
            {
                v24_0 = &v0_2[43];
                return static_cast<void*>(v24_0);
            }
            case 30:
            {
                v24_0 = &v0_2[44];
                return static_cast<void*>(v24_0);
            }
            case 31:
            {
                v24_0 = &v0_2[45];
                return static_cast<void*>(v24_0);
            }
            case 33:
            {
                v24_0 = &v0_2[47];
                return static_cast<void*>(v24_0);
            }
            case 34:
            {
                v24_0 = &v0_2[50];
                return static_cast<void*>(v24_0);
            }
            case 35:
            {
                v24_0 = &v0_2[51];
                return static_cast<void*>(v24_0);
            }
            case 36:
            {
                v24_0 = &v0_2[54];
                return static_cast<void*>(v24_0);
            }
            case 37:
            {
                v24_0 = &v0_2[55];
                return static_cast<void*>(v24_0);
            }
            case 38:
            {
                v24_0 = &v0_2[58];
                return static_cast<void*>(v24_0);
            }
            case 39:
            {
                v24_0 = &v0_2[59];
                return static_cast<void*>(v24_0);
            }
            case 40:
            {
                v24_0 = &v0_2[60];
                return static_cast<void*>(v24_0);
            }
            case 43:
            {
                v24_0 = &v0_2[85];
                return static_cast<void*>(v24_0);
            }
            case 44:
            {
                v24_0 = &v0_2[86];
                return static_cast<void*>(v24_0);
            }
            case 45:
            {
                v24_0 = &v0_2[87];
                return static_cast<void*>(v24_0);
            }
            case 46:
            {
                v24_0 = &v0_2[88];
                return static_cast<void*>(v24_0);
            }
            case 47:
            {
                v24_0 = &v0_2[89];
                return static_cast<void*>(v24_0);
            }
            case 48:
            {
                v24_0 = &v0_2[90];
                return static_cast<void*>(v24_0);
            }
            case 49:
            {
                v24_0 = &v0_2[91];
                return static_cast<void*>(v24_0);
            }
            default:
            {
                v24_0 = nullptr;
                return static_cast<void*>(v24_0);
            }
        }
    } else {
        if (static_cast<int>(uIdx) > 181) {
            if (static_cast<int>(uIdx) > 347) {
                switch (uIdx - 348u) {
                    case 0:
                    {
                        v24_0 = &v0_2[6];
                        return static_cast<void*>(v24_0);
                    }
                    case 3:
                    {
                        v24_0 = &v0_2[7];
                        return static_cast<void*>(v24_0);
                    }
                    case 6:
                    {
                        v24_0 = &v0_2[36];
                        return static_cast<void*>(v24_0);
                    }
                    case 7:
                    {
                        v24_0 = &v0_2[12];
                        return static_cast<void*>(v24_0);
                    }
                    default:
                    {
                        v24_0 = nullptr;
                        return static_cast<void*>(v24_0);
                    }
                }
            }
            if (static_cast<int>(uIdx) <= 332) {
                if (static_cast<int>(uIdx) <= 325) {
                    if (static_cast<int>(uIdx) <= 317) {
                        if (static_cast<int>(uIdx) <= 313) {
                            if (static_cast<int>(uIdx) > 310) {
                                if (uIdx != 311) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[47];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 306) {
                                if (uIdx != 307) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[46];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 300) {
                                if (uIdx != 301) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[45];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 295) {
                                if (uIdx != 296) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[44];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 290) {
                                if (uIdx != 291) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[43];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 286) {
                                if (uIdx != 287) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[42];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 270) {
                                if (uIdx != 271) {
                                    if (uIdx == 272) {
                                        v24_0 = &v0_1[40];
                                    } else {
                                        if (uIdx != 275) {
                                            v24_0 = nullptr;
                                        } else {
                                            v24_0 = &v0_1[41];
                                        }
                                    }
                                } else {
                                    v24_0 = &v0_1[39];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 250) {
                                if (uIdx != 251) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_2[5];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 237) {
                                if (uIdx != 238) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[31];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 232) {
                                if (uIdx != 233) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[29];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 229) {
                                if (uIdx != 230) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[28];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) > 223) {
                                if (uIdx != 224) {
                                    v24_0 = nullptr;
                                } else {
                                    v24_0 = &v0_1[27];
                                }
                                return static_cast<void*>(v24_0);
                            }
                            if (static_cast<int>(uIdx) <= 200) {
                                switch (uIdx - 182u) {
                                    case 0:
                                    {
                                        v23_8 = (uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00);
                                        break;
                                    }
                                    case 1:
                                    {
                                        v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[1];
                                        break;
                                    }
                                    case 2:
                                    {
                                        v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[2];
                                        break;
                                    }
                                    case 3:
                                    {
                                        v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[3];
                                        break;
                                    }
                                    case 4:
                                    {
                                        v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[5];
                                        break;
                                    }
                                    case 10:
                                    {
                                        v24_0 = &v0_2[93];
                                        return static_cast<void*>(v24_0);
                                    }
                                    default:
                                    {
                                        v24_0 = nullptr;
                                        return static_cast<void*>(v24_0);
                                    }
                                }
                            } else {
                                switch (uIdx - 201u) {
                                    case 0:
                                    {
                                        v24_0 = &v0_1[17];
                                        return static_cast<void*>(v24_0);
                                    }
                                    case 3:
                                    {
                                        v24_0 = &v0_2[37];
                                        return static_cast<void*>(v24_0);
                                    }
                                    case 6:
                                    {
                                        v23_8 = reinterpret_cast<u8*>(&mMirrorParam_ScreenMode);
                                        break;
                                    }
                                    case 7:
                                    {
                                        v23_8 = reinterpret_cast<u8*>(&mMirrorParam_ResolutionMode);
                                        break;
                                    }
                                    case 11:
                                    {
                                        v24_0 = &v0_1[24];
                                        return static_cast<void*>(v24_0);
                                    }
                                    case 12:
                                    {
                                        v24_0 = &v0_1[25];
                                        return static_cast<void*>(v24_0);
                                    }
                                    default:
                                    {
                                        v24_0 = nullptr;
                                        return static_cast<void*>(v24_0);
                                    }
                                }
                            }
                        } else {
                            if (uIdx != 314) {
                                v24_0 = nullptr;
                            } else {
                                v24_0 = &v0_1[48];
                            }
                            return static_cast<void*>(v24_0);
                        }
                    } else {
                        if (uIdx != 318) {
                            if (uIdx != 319) {
                                v24_0 = nullptr;
                                return static_cast<void*>(v24_0);
                            }
                            v23_8 = reinterpret_cast<u8*>(&mMirrorParam_IsVSync);
                        } else {
                            v24_0 = &v0_2[46];
                            return static_cast<void*>(v24_0);
                        }
                    }
                } else {
                    if (uIdx != 326) {
                        if (uIdx == 328) {
                            v24_0 = &v0_2[94];
                            return static_cast<void*>(v24_0);
                        }
                        if (uIdx != 329) {
                            v24_0 = nullptr;
                            return static_cast<void*>(v24_0);
                        }
                        v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[8];
                    } else {
                        v24_0 = &v0_1[49];
                        return static_cast<void*>(v24_0);
                    }
                }
            } else {
                if (uIdx != 333) {
                    v24_0 = nullptr;
                    return static_cast<void*>(v24_0);
                } else {
                    v23_8 = &((uType == 1) ? (&mSDTWorkInit.mChatFilter00) : (&mSDTWork.mChatFilter00))[7];
                }
            }
        } else {
            switch (uIdx - 165u) {
                case 0:
                {
                    v24_0 = &v0_1[10];
                    return static_cast<void*>(v24_0);
                }
                case 1:
                {
                    v24_0 = &v0_1[15];
                    return static_cast<void*>(v24_0);
                }
                case 2:
                {
                    v24_0 = &v0_1[21];
                    return static_cast<void*>(v24_0);
                }
                case 3:
                {
                    v24_0 = &v0_1[22];
                    return static_cast<void*>(v24_0);
                }
                case 6:
                {
                    v24_0 = &v0_2[52];
                    return static_cast<void*>(v24_0);
                }
                case 7:
                {
                    v24_0 = &v0_2[57];
                    return static_cast<void*>(v24_0);
                }
                case 8:
                {
                    v24_0 = &v0_2[53];
                    return static_cast<void*>(v24_0);
                }
                case 9:
                {
                    v24_0 = &v0_2[56];
                    return static_cast<void*>(v24_0);
                }
                default:
                {
                    v24_0 = nullptr;
                    return static_cast<void*>(v24_0);
                }
            }
        }
    }
    v24_0 = v23_8;
    return static_cast<void*>(v24_0);
}

void uGUIOption::updateTab() {
    rTblMenuOption* t0 = mpTblMORes;
    if (t0 != nullptr) {
        cVerticalList* t1 = mpVLCtgr;
        if (t1 != nullptr) {
            cHorizontalList* t2 = mpHLTab;
            if (t2 != nullptr) {
                s32 t3 = t1->mCurrentPos;
                u32 t4 = t0->mCtgr.mLength;
                if (static_cast<unsigned int>(t3) < t4) {
                    MtObject* * t5 = t0->mCtgr.getBuffer();
                    MtObject* t6 = t5[t3];
                    u32 uTabNum = static_cast<rTblMenuOption::cCtgr*>(t6)->mTab.mLength;
                    if (uTabNum <= 4u) {
                        t2->resetItemNum(static_cast<s32>(uTabNum), static_cast<const u32*>(nullptr), 0);
                        cHorizontalList* t8 = mpHLTab;
                        t8->setCurrentPos(0, false);
                        if (uTabNum == 1) {
                            mTab.setVisible(false);
                        } else {
                            mTab.setVisible(true);
                            mTab.setVisibleTabMax(uTabNum);
                            if (uTabNum != 0) {
                                unsigned int i0_3 = 0;
                                for (s32 v0_10 = t3;;) {
                                    sGUI* t13 = sGUI::getInstance();
                                    rTblMenuOption* t14 = mpTblMORes;
                                    rGUIMessage* t15 = mpGUIMsg;
                                    MtObject* * t16 = t14->mCtgr.getBuffer();
                                    MtObject* t17 = t16[v0_10];
                                    MtObject* * t18 = static_cast<rTblMenuOption::cCtgr*>(t17)->mTab.mpArray;
                                    MtObject* t19 = t18[static_cast<int>(i0_3)];
                                    unsigned int t20 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t19) + 12);
                                    MT_CTSTR t21 = static_cast<sGUIExt*>(t13)->getMsgFromIdxInfo(t15, t20);
                                    mTab.setTabMessage(i0_3, t21);
                                    if (uTabNum != (i0_3 + 1u)) {
                                        i0_3 += 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            mTab.resizeForVisible();
                        }
                        updatePage(false, true);
                        cGUIInstNull* t28 = mpInstNullPage;
                        if (t28 != nullptr) {
                            t28->setPositionY(0.0f);
                            return;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIOption::updatePage(bool bInit, bool bResetCtrl) {
    DDON_STUB("uGUIOption::updatePage")
    /* stub */
}

__attribute__((weak)) void uGUIOption::saveOptionData() {
    DDON_STUB("uGUIOption::saveOptionData")
    /* stub */
}

void uGUIOption::createInitializeDialog() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mSerialNo = 0;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 176u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->mMode = 2;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 177u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 178u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(1, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            mpGUISystemMsg->mPointerPosPrio = 8;
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mSerialNo = 0;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 176u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->mMode = 2;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 177u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 178u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(1, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            mpGUISystemMsg->mPointerPosPrio = 8;
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
        }
    }
}

void uGUIOption::createExitDialog() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mSerialNo = 1;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 161u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->mMode = 1;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 162u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 163u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpGUISystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 164u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(2, -1);
            mpGUISystemMsg->setCancelChoicePos(2, -1);
            mpGUISystemMsg->mPointerPosPrio = 8;
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mSerialNo = 1;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 161u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->mMode = 1;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 162u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 163u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpGUISystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 164u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(2, -1);
            mpGUISystemMsg->setCancelChoicePos(2, -1);
            mpGUISystemMsg->mPointerPosPrio = 8;
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
        }
    }
}

__attribute__((weak)) void uGUIOption::scrollPageNull() {
    DDON_STUB("uGUIOption::scrollPageNull")
    /* stub */
}

bool uGUIOption::execDialog() {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->mResult == RESULT_EXIT) {
            if (mpGUISystemMsg->getSerialNo() == 1) {
                if (mpGUISystemMsg->getChoicePos(-1) != 0) {
                    if (mpGUISystemMsg->getChoicePos(-1) == 1) {
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateExit);
                    }
                } else {
                    saveOptionData();
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateSaveData);
                }
            } else {
                if (mpGUISystemMsg->getSerialNo() == 0) {
                    if (mpGUISystemMsg->getChoicePos(-1) == 0) {
                        updatePage(true, false);
                        updateDisp();
                    }
                }
            }
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->mEndType = 0;
                mpGUISystemMsg->end();
            }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        }
        return true;
    } else {
        return false;
    }
}

u32 uGUIOption::getDataType(u32 uCtgr, u32 uTab, u32 uCaption, u32 uData) {
    unsigned int v6_0;
    if ((uCtgr | uTab) == 0) {
        if (uCaption == 216) {
            if (uData == 208) {
                v6_0 = 1;
                return v6_0;
            }
        }
    }
    if (((uCtgr == 30) && (uTab == 27)) && (uCaption == 61)) {
        if (uData == 182) {
            v6_0 = 2;
            return v6_0;
        }
    }
    if ((((uCtgr == 30) && (uTab == 27)) && (uCaption == 61)) && (uData == 183)) {
        v6_0 = 3;
        return v6_0;
    } else {
        if (((uCtgr == 30) && (uTab == 62)) && (uCaption == 62)) {
            if (uData == 184) {
                v6_0 = 4;
                return v6_0;
            }
        }
    }
    if ((((uCtgr == 30) && (uTab == 62)) && (uCaption == 62)) && (uData == 185)) {
        v6_0 = 5;
        return v6_0;
    } else {
        if (((uCtgr == 27) && (uTab == 32)) && (uCaption == 50)) {
            if (uData == 84) {
                v6_0 = 6;
                return v6_0;
            }
        }
    }
    if ((((uCtgr == 27) && (uTab == 32)) && (uCaption == 50)) && (uData == 186)) {
        v6_0 = 7;
        return v6_0;
    } else {
        if (uCtgr == 27) {
            if (uTab == 27) {
                if (uCaption == 41) {
                    if (uData == 67) {
                        v6_0 = 8;
                        return v6_0;
                    }
                }
            }
        }
    }
    if (((uCtgr == 206) && (uTab == 206)) && (uCaption == 201)) {
        if (uData == 201) {
            v6_0 = 9;
            return v6_0;
        }
    }
    if ((((uCtgr == 206) && (uTab == 206)) && (uCaption == 201)) && (uData == 77)) {
        v6_0 = 10;
    } else {
        if (!(((uCtgr == 206) && (uTab == 206)) && (uCaption == 210))) {
            v6_0 = 0;
        } else {
            if ((uData - 339u) > 5u) {
                v6_0 = 0;
            } else {
                v6_0 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 11; case 1u: return 0; case 2u: return 0; case 3u: return 12; case 4u: return 0; case 5u: return 13; default: return 11; } }(uData - 339u);
            }
        }
    }
    return v6_0;
}

__attribute__((weak)) void uGUIOption::updateReflectionData(const cStorageData::stOptionDataSystem* pOptionSys, const cCharacterData::stOptionData* pOptionChr) {
    if (sRender::getInstance() == nullptr) {
        return;
    }
    if ((sSound::mpInstance) == nullptr) {
        return;
    }
    if ((sSavedata::mpInstance) == nullptr) {
        return;
    }
    if ((sPad::mpInstance) == nullptr) {
        return;
    }
    if (!mIsEndLoadResource) {
        return;
    }
    if (mOptionType != 0) {
        if (mOptionType == 1) {
            if (pOptionSys != nullptr) {
                sRender::getInstance()->mDACGamma = 1.0f + ((0.4f * static_cast<float>(pOptionSys->mGamma - 50)) / 100.0f);
                sRender::getInstance()->mUpdateGamma = true;
                static_cast<sSoundExt*>(sSound::mpInstance)->setOptVolume(0u, 0u, static_cast<float>(pOptionSys->mVolChatRcv) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(0u, 2u, static_cast<float>(pOptionSys->mVolSysSE) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 0u, static_cast<float>(pOptionSys->mVolVoiceNpc) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 1u, static_cast<float>(pOptionSys->mVolVoicePawn) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 2u, static_cast<float>(pOptionSys->mVolVoicePl) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 3u, static_cast<float>(pOptionSys->mVolVoicePt) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 4u, static_cast<float>(pOptionSys->mVolVoiceEm) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 5u, static_cast<float>(pOptionSys->mVolVoiceSCC) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(2u, 0u, static_cast<float>(pOptionSys->mVolBGMBattle) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(2u, 1u, static_cast<float>(pOptionSys->mVolBGMOther) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 0u, static_cast<float>(pOptionSys->mVolSEEnv) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 1u, static_cast<float>(pOptionSys->mVolSEEm) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 2u, static_cast<float>(pOptionSys->mVolSEPl) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 3u, static_cast<float>(pOptionSys->mVolSEPt) / 100.0f);
                static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 4u, static_cast<float>(pOptionSys->mVolSEOther) / 100.0f);
                if (sPad::getInstance() != nullptr) {
                    static_cast<sPadExt*>(sPad::getInstance())->setVibrationEnable(pOptionSys->mPadVibration);
                }
            }
        }
    } else {
        if (pOptionSys != nullptr) {
            sRender::getInstance()->mDACGamma = 1.0f + ((0.4f * static_cast<float>(pOptionSys->mGamma - 50)) / 100.0f);
            sRender::getInstance()->mUpdateGamma = true;
            static_cast<sSoundExt*>(sSound::mpInstance)->setOptVolume(0u, 0u, static_cast<float>(pOptionSys->mVolChatRcv) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(0u, 2u, static_cast<float>(pOptionSys->mVolSysSE) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 0u, static_cast<float>(pOptionSys->mVolVoiceNpc) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 1u, static_cast<float>(pOptionSys->mVolVoicePawn) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 2u, static_cast<float>(pOptionSys->mVolVoicePl) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 3u, static_cast<float>(pOptionSys->mVolVoicePt) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 4u, static_cast<float>(pOptionSys->mVolVoiceEm) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(1u, 5u, static_cast<float>(pOptionSys->mVolVoiceSCC) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(2u, 0u, static_cast<float>(pOptionSys->mVolBGMBattle) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(2u, 1u, static_cast<float>(pOptionSys->mVolBGMOther) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 0u, static_cast<float>(pOptionSys->mVolSEEnv) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 1u, static_cast<float>(pOptionSys->mVolSEEm) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 2u, static_cast<float>(pOptionSys->mVolSEPl) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 3u, static_cast<float>(pOptionSys->mVolSEPt) / 100.0f);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolume(3u, 4u, static_cast<float>(pOptionSys->mVolSEOther) / 100.0f);
            if (sPad::getInstance() != nullptr) {
                static_cast<sPadExt*>(sPad::getInstance())->setVibrationEnable(pOptionSys->mPadVibration);
            }
        }
    }
}

__attribute__((weak)) void uGUIOption::execChangeInputMode() {
    DDON_STUB("uGUIOption::execChangeInputMode")
    /* stub */
}

__attribute__((weak)) void uGUIOption::updateDisp() {
    DDON_STUB("uGUIOption::updateDisp")
    /* stub */
}

inline uGUIOption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIOption::MyDTI uGUIOption::DTI("uGUIOption", &::uGUIBase::DTI, 44256ul, 0u, 0u);

alignas(4) unsigned char uGUIOption_onlineStatusTblId_bytes[16] __asm__("_ZN10uGUIOption17onlineStatusTblIdE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIOption_shareRangeTblId_bytes[20] __asm__("_ZN10uGUIOption15shareRangeTblIdE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIOption_lightHardwareModeTbl_bytes[8] __asm__("_ZN10uGUIOption20lightHardwareModeTblE") = {0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIOption_othersEfcTypeTbl_bytes[16] __asm__("_ZN10uGUIOption16othersEfcTypeTblE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00};

MtObject* uGUIOption::MyDTI::newInstance() const {
    return new (16u) uGUIOption;
}

