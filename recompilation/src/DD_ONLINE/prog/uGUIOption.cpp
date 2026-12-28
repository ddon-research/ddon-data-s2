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

inline uGUIOption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIOption::MyDTI uGUIOption::DTI("uGUIOption", &::uGUIBase::DTI, 44256ul, 0u, 0u);

alignas(4) unsigned char uGUIOption_onlineStatusTblId_bytes[16] __asm__("_ZN10uGUIOption17onlineStatusTblIdE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIOption_shareRangeTblId_bytes[20] __asm__("_ZN10uGUIOption15shareRangeTblIdE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIOption_lightHardwareModeTbl_bytes[8] __asm__("_ZN10uGUIOption20lightHardwareModeTblE") = {0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIOption_othersEfcTypeTbl_bytes[16] __asm__("_ZN10uGUIOption16othersEfcTypeTblE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00};

MtObject* uGUIOption::MyDTI::newInstance() const {
    return new (16u) uGUIOption;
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

nCharacter::E_ONLINE_STATUS uGUIOption::getOnlineStatus(u32 uIdx) {
    if (uIdx <= 3u) {
        return uGUIOption::onlineStatusTblId[uIdx];
    } else {
        return nCharacter::ONLINE_STATUS_ONLINE;
    }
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

u32 uGUIOption::evCtrlDataDecide(cControl::Message* msg) {
    if (msg == nullptr || mpTblMORes == nullptr || mpVLCtgr == nullptr || mpHLTab == nullptr || mpVLData == nullptr) {
        return 0;
    }
    if (msg->pSender == mpHLAOI) {
        mpVLData->setCurrentPos(mpVLData->getItemNum() - 1, false);
    }
    if ((mpVLData != nullptr ? mpVLData->getCurrentPos() : 0) == (mpVLData != nullptr ? mpVLData->getItemNum() : 0) - 1) {
        setInputEvent(74);
        return 0;
    }
    s32 sPosCtgr = mpVLCtgr->getCurrentPos();
    if (static_cast<u32>(sPosCtgr) >= mpTblMORes->mCtgr.length()) {
        return 0;
    }
    u32 uTabNum = mpTblMORes->mCtgr[sPosCtgr]->mTab.length();
    if (uTabNum > 4) {
        return 0;
    }
    s32 sPosTab = mpHLTab->getCurrentPos();
    if (static_cast<u32>(sPosTab) >= uTabNum) {
        return 0;
    }
    u32 uCaptionNum = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption.length();
    if (uCaptionNum > 15) {
        return 0;
    }
    if (isDecideCalibration(sPosCtgr, sPosTab, uCaptionNum) && !sInputManager::getInstance()->isConnectPad()) {
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->exitGUI();
        }
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        const MT_CTSTR dialog_msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x135);
        mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, dialog_msg, 0, nullptr, nullptr, nullptr, nullptr, static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->setSerialNo(2);
            mpGUISystemMsg->setPointerPosPrio(8);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x135), 1, nullptr, nullptr, 0, 0, true);
        msg->changeSE = 0;
        updateDisp();
    } else {
        setInputEvent(72);
    }
    return 0;
}

u32 uGUIOption::evCtrlAOIMove(cControl::Message* msg) {
    setInputEvent(73u);
    return 0;
}

u32 uGUIOption::evCtrlApplyApply(cControl::Message* msg) {
    setInputEvent(75u);
    return 0;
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

void uGUIOption::updateDisp() {
    if (mpTblMORes == nullptr) {
        return;
    }
    if (mpVLCtgr == nullptr) {
        return;
    }
    if (mpHLTab == nullptr) {
        return;
    }
    
    u32 uCtgrNum = mpTblMORes->mCtgr.length();
    if (uCtgrNum > CTGR_MAX) {
        return;
    }
    
    s32 sPosCtgr = mpVLCtgr->getCurrentPos();
    s32 sPosLCtgr = mpVLCtgr->getLocate();
    s32 sPosVTCtgr = mpVLCtgr->getVisibleTopPos();
    if (static_cast<u32>(sPosCtgr) >= uCtgrNum) {
        return;
    }
    
    u32 uTabNum = mpTblMORes->mCtgr[sPosCtgr]->mTab.length();
    if (uTabNum > TAB_MAX) {
        return;
    }
    
    s32 sPosTab = mpHLTab->getCurrentPos();
    if (static_cast<u32>(sPosTab) >= uTabNum) {
        return;
    }
    
    u32 uCaptionNum = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption.length();
    if (uCaptionNum > CAPTION_MAX) {
        return;
    }
    
    if (sPosLCtgr >= 0 && sPosLCtgr < static_cast<s32>(uCtgrNum) &&
        !cmpCurrentFunc(&uGUIOption::updateWaitData) &&
        !cmpCurrentFunc(&uGUIOption::updateWaitDataPulldown) &&
        !cmpCurrentFunc(&uGUIOption::updateWaitCalibration) &&
        !cmpCurrentFunc(&uGUIOption::updateWaitKeyConfig) &&
        !cmpCurrentFunc(&uGUIOption::updateWaitKeyJobLink)) {
        mCsrCtgr.setVisible(true);
        mCsrCtgr.setCtrlPos(sPosLCtgr, false);
    } else {
        mCsrCtgr.setVisible(false);
    }
    
    for (u32 i = 0; i < CTGR_MAX; i++) {
        if (mpInstListCtgr[i] == nullptr) {
            continue;
        }
        mpInstListCtgr[i]->setVisible(false);
        mpInstListCtgr[i]->setExecuteTree(false);
    
        if (i < uCtgrNum) {
            u32 uSeqId = 1;
            if (static_cast<s32>(i) == sPosLCtgr) {
                uSeqId = 4;
                if (cmpCurrentFunc(&uGUIOption::updateWaitData) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitDataPulldown) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitCalibration) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyConfig) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyJobLink)) {
                    uSeqId = 5;
                }
            }
            setSequenceId(mpInstListCtgr[i], uSeqId, false);
    
            u32 uIdx = sPosVTCtgr + i;
            if (uIdx >= static_cast<u32>(mpVLCtgr->getItemNum())) {
                setObjectMessage(mpObjMsgListCtgr[i], "", 0, false);
            } else {
                setObjectMessage(mpObjMsgListCtgr[i],
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, mpTblMORes->mCtgr[i]->mCtgrId),
                    0, false);
                mpInstListCtgr[i]->setVisible(true);
                mpInstListCtgr[i]->setExecuteTree(true);
            }
        }
    }
    
    mScrbarCtgr.setVisible(false);
    if (static_cast<u32>(mpVLCtgr->getItemNum()) > CTGR_MAX) {
        f32 fDispCursorH = mCsrCtgr.getDistY() + (-4.0f);
        f32 fDispSizeH = fDispCursorH * static_cast<f32>(mpVLCtgr->getVisibleSize());
        mScrbarCtgr.setSliderPos(fDispCursorH * static_cast<f32>(sPosVTCtgr));
        mScrbarCtgr.setSize(fDispSizeH, fDispCursorH * static_cast<f32>(mpVLCtgr->getItemNum()), fDispSizeH, false);
        mScrbarCtgr.setVisible(true);
    }
    
    mTab.setFocus(mpHLTab->getCurrentPos(), true, true);
    
    for (u32 i = 0; i < CHECKBOX_MAX; i++) {
        if (mCheckBox[i].mpInstNull == nullptr) {
            continue;
        }
        mCheckBox[i].mpInstNull->setVisible(false);
        mCheckBox[i].mpInstNull->setExecuteTree(false);
        setObjectMessage(mCheckBox[i].mpObjMsg, "", 0, false);
    }
    for (u32 i = 0; i < SLIDER_MAX; i++) {
        if (mSlider[i].mpInstNull == nullptr) {
            continue;
        }
        mSlider[i].mpInstNull->setVisible(false);
        mSlider[i].mpInstNull->setExecuteTree(false);
        setObjectMessage(mSlider[i].mpObjMsg, "", 0, false);
    }
    for (u32 i = 0; i < PULLDOWN_MAX; i++) {
        if (mPulldown[i].mpInstNull == nullptr) {
            continue;
        }
        mPulldown[i].mpInstNull->setVisible(false);
        mPulldown[i].mpInstNull->setExecuteTree(false);
        setObjectMessage(mPulldown[i].mpObjMsg, "", 0, false);
    }
    for (u32 i = 0; i < BUTTON_MAX; i++) {
        if (mButton[i].mpInstNull == nullptr) {
            continue;
        }
        mButton[i].mpInstNull->setVisible(false);
        mButton[i].mpInstNull->setExecuteTree(false);
        setObjectMessage(mButton[i].mpObjMsg, "", 0, false);
    }
    
    f32 fPosY = 0.0f;
    u32 uCheckBoxNum = 0;
    u32 uSliderNum = 0;
    u32 uPulldownNum = 0;
    u32 uButtonNum = 0;
    u32 uPageIdxNum = 0;
    
    for (u32 i = 0; i < CAPTION_MAX; i++) {
        if (mpInstListCaption[i] == nullptr) {
            continue;
        }
        mpInstListCaption[i]->setVisible(false);
        mpInstListCaption[i]->setExecute(false);
        if (i >= uCaptionNum) {
            continue;
        }
    
        mpInstListCaption[i]->setPositionY(fPosY);
        setObjectMessage(mpObjMsgListCaption[i],
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                mpGUIMsg, mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mCaptionId),
            0, false);
        mpInstListCaption[i]->setVisible(true);
        mpInstListCaption[i]->setExecute(true);
    
        u32 uDataNum = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData.length();
        for (u32 j = 0; j < uDataNum; j++) {
            switch (mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mCtrlType) {
            case rTblMenuOption::CTRLTYPE_CHECKBOX:
                if (uCheckBoxNum >= CHECKBOX_MAX) {
                    break;
                }
                if (mCheckBox[uCheckBoxNum].mpInstNull == nullptr) {
                    break;
                }
                fPosY += mDistYData;
                mCheckBox[uCheckBoxNum].mpInstNull->setPositionY(fPosY);
                mCheckBox[uCheckBoxNum].mpInstNull->setVisible(true);
                mCheckBox[uCheckBoxNum].mpInstNull->setExecuteTree(true);
                setObjectMessage(mCheckBox[uCheckBoxNum].mpObjMsg,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                        mpGUIMsg, mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mDataId),
                    0, false);
                if (mCheckBox[uCheckBoxNum].mpBool != nullptr) {
                    mCheckBox[uCheckBoxNum].mChkBox.setCheck(*mCheckBox[uCheckBoxNum].mpBool);
                }
                mCheckBox[uCheckBoxNum].mChkBox.setFocus(false);
                if (cmpCurrentFunc(&uGUIOption::updateWaitData) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitDataPulldown) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitCalibration) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyConfig) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyJobLink)) {
                    if (mpVLData != nullptr && mpVLData->getCurrentPos() == static_cast<s32>(uPageIdxNum)) {
                        mCheckBox[uCheckBoxNum].mChkBox.setFocus(true);
                        if (mCheckBox[uCheckBoxNum].mpInstNull != nullptr) {
                            mPosFocusInPage = mCheckBox[uCheckBoxNum].mpInstNull->getPosition();
                        }
                    }
                } else if (uPageIdxNum == 0) {
                    if (mCheckBox[uCheckBoxNum].mpInstNull != nullptr) {
                        mPosFocusInPage = mCheckBox[uCheckBoxNum].mpInstNull->getPosition();
                    }
                }
                uCheckBoxNum++;
                uPageIdxNum++;
                break;
    
            case rTblMenuOption::CTRLTYPE_SLIDER:
            case rTblMenuOption::CTRLTYPE_GAMMA:
                if (uSliderNum >= SLIDER_MAX) {
                    break;
                }
                if (mSlider[uSliderNum].mpInstNull == nullptr) {
                    break;
                }
                fPosY += mDistYData;
                mSlider[uSliderNum].mpInstNull->setPositionY(fPosY);
                mSlider[uSliderNum].mpInstNull->setVisible(true);
                mSlider[uSliderNum].mpInstNull->setExecuteTree(true);
                setObjectMessage(mSlider[uSliderNum].mpObjMsg,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                        mpGUIMsg, mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mDataId),
                    0, false);
                if (mSlider[uSliderNum].mpU8 != nullptr) {
                    mSlider[uSliderNum].mSlider.setSliderPos(*mSlider[uSliderNum].mpU8, false);
                }
                mSlider[uSliderNum].mSlider.setFocus(false);
                if (cmpCurrentFunc(&uGUIOption::updateWaitData) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitDataPulldown) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitCalibration) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyConfig) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyJobLink)) {
                    if (mpVLData != nullptr && mpVLData->getCurrentPos() == static_cast<s32>(uPageIdxNum)) {
                        mSlider[uSliderNum].mSlider.setFocus(true);
                        if (mSlider[uSliderNum].mpInstNull != nullptr) {
                            mPosFocusInPage = mSlider[uSliderNum].mpInstNull->getPosition();
                        }
                    }
                } else if (uPageIdxNum == 0) {
                    if (mSlider[uSliderNum].mpInstNull != nullptr) {
                        mPosFocusInPage = mSlider[uSliderNum].mpInstNull->getPosition();
                    }
                }
                uSliderNum++;
                uPageIdxNum++;
                break;
    
            case rTblMenuOption::CTRLTYPE_PULLDOWN:
                if (uPulldownNum >= PULLDOWN_MAX) {
                    break;
                }
                if (mPulldown[uPulldownNum].mpInstNull == nullptr) {
                    break;
                }
                fPosY += mDistYData;
                mPulldown[uPulldownNum].mpInstNull->setPositionY(fPosY);
                mPulldown[uPulldownNum].mpInstNull->setVisible(true);
                mPulldown[uPulldownNum].mpInstNull->setExecuteTree(true);
                setObjectMessage(mPulldown[uPulldownNum].mpObjMsg,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                        mpGUIMsg, mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mDataId),
                    0, false);
                if (mPulldown[uPulldownNum].mpU8 != nullptr) {
                    mPulldown[uPulldownNum].mPulldown.setIdx(*mPulldown[uPulldownNum].mpU8);
                }
                mPulldown[uPulldownNum].mPulldown.setFocus(false);
                if (cmpCurrentFunc(&uGUIOption::updateWaitData) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitDataPulldown) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitCalibration) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyConfig) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyJobLink)) {
                    if (mpVLData != nullptr && mpVLData->getCurrentPos() == static_cast<s32>(uPageIdxNum)) {
                        mPulldown[uPulldownNum].mPulldown.setFocus(true);
                        if (mPulldown[uPulldownNum].mpInstNull != nullptr) {
                            mPosFocusInPage = mPulldown[uPulldownNum].mpInstNull->getPosition();
                        }
                    }
                } else if (uPageIdxNum == 0) {
                    if (mPulldown[uPulldownNum].mpInstNull != nullptr) {
                        mPosFocusInPage = mPulldown[uPulldownNum].mpInstNull->getPosition();
                    }
                }
                uPulldownNum++;
                uPageIdxNum++;
                break;
    
            case rTblMenuOption::CTRLTYPE_BUTTON:
                if (uButtonNum >= BUTTON_MAX) {
                    break;
                }
                if (mButton[uButtonNum].mpInstNull == nullptr) {
                    break;
                }
                fPosY += mDistYData;
                mButton[uButtonNum].mpInstNull->setPositionY(fPosY);
                mButton[uButtonNum].mpInstNull->setVisible(true);
                mButton[uButtonNum].mpInstNull->setExecuteTree(true);
                setObjectMessage(mButton[uButtonNum].mpObjMsg,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                        mpGUIMsg, mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mDataId),
                    0, false);
                mButton[uButtonNum].mButton.setFocus(false);
                if (cmpCurrentFunc(&uGUIOption::updateWaitData) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitDataPulldown) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitCalibration) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyConfig) ||
                    cmpCurrentFunc(&uGUIOption::updateWaitKeyJobLink)) {
                    if (mpVLData != nullptr && mpVLData->getCurrentPos() == static_cast<s32>(uPageIdxNum)) {
                        mButton[uButtonNum].mButton.setFocus(true);
                        if (mButton[uButtonNum].mpInstNull != nullptr) {
                            mPosFocusInPage = mButton[uButtonNum].mpInstNull->getPosition();
                        }
                    }
                } else if (uPageIdxNum == 0) {
                    if (mButton[uButtonNum].mpInstNull != nullptr) {
                        mPosFocusInPage = mButton[uButtonNum].mpInstNull->getPosition();
                    }
                }
                uButtonNum++;
                uPageIdxNum++;
                break;
    
            default:
                break;
            }
        }
        fPosY += mDistYCaption;
    }
    
    fPosY -= mDistYCaption;
    f32 fPageH = fPosY + 22.0f;
    mScrbarPage.setVisible(false);
    if (fPageH > mSizeHMask) {
        mScrbarPage.setVisible(true);
        mScrbarPage.setSize(mSizeHMask, fPageH, mSizeHMask, false);
        mPosYScrBarStart = fPageH;
    } else {
        mPosYScrBarStart = mSizeHMask;
    }
    
    if (cmpCurrentFunc(&uGUIOption::updateWaitData) &&
        mpVLData != nullptr &&
        mpVLData->getCurrentPos() == (mpVLData->getItemNum() - 1) &&
        mpHLAOI != nullptr) {
        mBtnApply.setFocus(mpHLAOI->getCurrentPos() == AOI_APPLY);
        mBtnInitialize.setFocus(mpHLAOI->getCurrentPos() != AOI_APPLY);
    } else {
        mBtnApply.setFocus(false);
        mBtnInitialize.setFocus(false);
    }
    
    mTab.updateButtonGuide();
}

void uGUIOption::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIOption::updateWait);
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

void uGUIOption::move() {
    mSizeHPulldownList = 0.0f;
    uGUIBase::move();
    if (mReqOnlineStatusSend) {
        mWaitOnlineStatusSend -= sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
        if (mWaitOnlineStatusSend <= 0.0f) {
            mReqOnlineStatusSend = false;
            mWaitOnlineStatusSend = 10.0f;
            if (mReqOnlineStatusOld != sGame::getInstance()->mCharData.mCharData.mOption.mOnlineStatus) {
                mReqOnlineStatusOld = sGame::getInstance()->mCharData.mCharData.mOption.mOnlineStatus;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOnlineStatus(getOnlineStatus(mReqOnlineStatusOld), true);
            }
        }
    }
    if (checkInputMode() && mIsEndLoadResource) {
        execChangeInputMode();
    }
    updateCurrentInputMode();
}

void uGUIOption::execChangeInputMode() {
    if (mpTblMORes == nullptr) {
        return;
    }
    if (mpVLCtgr == nullptr) {
        return;
    }
    if (mpHLTab == nullptr) {
        return;
    }
    if (mpVLData == nullptr) {
        return;
    }
    s32 sPosCtgr = mpVLCtgr->getCurrentPos();
    s32 sPosTab = mpHLTab->getCurrentPos();
    s32 sPosData = mpVLData->getCurrentPos();
    if (sPosCtgr >= mpTblMORes->mCtgr.length()) {
        return;
    }
    if (sPosTab >= mpTblMORes->mCtgr[sPosCtgr]->mTab.length()) {
        return;
    }
    u32 uCheckBoxNum = 0;
    for (u32 i = 0; i < mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption.length(); i++) {
        u32 uDataNum = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData.length();
        for (u32 j = 0; j < uDataNum; j++) {
            u32 uDataType = getDataType(mpTblMORes->mCtgr[sPosCtgr]->mCtgrId,
                                        mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mTabId,
                                        mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mCaptionId,
                                        mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mDataId);
            u32 uCtrlType = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mCtrlType;
            if (uCtrlType == 0 && uCheckBoxNum < 16) {
                if (uDataType == DATATYPE_DIRECTCHAT) {
                    if (mOptionSysTmp.mActPltType == 1) {
                        if (mCheckBox[uCheckBoxNum].mpBool != nullptr) {
                            mCheckBox[uCheckBoxNum].mChkBox.setForbid(true, *mCheckBox[uCheckBoxNum].mpBool);
                        }
                    } else {
                        mCheckBox[uCheckBoxNum].mChkBox.setForbid(false, mCheckBox[uCheckBoxNum].mChkBox.isCheck());
                    }
                } else {
                    mCheckBox[uCheckBoxNum].mChkBox.setForbid(false, mCheckBox[uCheckBoxNum].mChkBox.isCheck());
                }
                uCheckBoxNum++;
            }
        }
    }
    updateDisp();
}

void uGUIOption::moveInput() {
    if (checkInputMode()) {
        return;
    }
    if (execDialog()) {
        return;
    }
    if (execSubWindow()) {
        return;
    }
    if (cmpCurrentFunc(&uGUIOption::updateWaitCalibration) ||
        cmpCurrentFunc(&uGUIOption::updateWaitKeyConfig) ||
        cmpCurrentFunc(&uGUIOption::updateWaitKeyJobLink) ||
        cmpCurrentFunc(&uGUIOption::updateSaveData)) {
        return;
    }
    if (!isWindowActive()) {
        return;
    }
    for (u32 i = 0; i < 16; i++) {
        if (!mPulldown[i].mpInstNull || mPulldown[i].mpInstNull->isVisible()) {
            mPulldown[i].mPulldown.execute();
        }
    }
    if (cmpCurrentFunc(&uGUIOption::updateWaitDataPulldown)) {
        return;
    }
    mCloseBtn.execute();
    mScrbarPage.execute(true);
    for (u32 i = 0; i < 16; i++) {
        if (!mSlider[i].mpInstNull || mSlider[i].mpInstNull->isVisible()) {
            if (mSlider[i].mSlider.execute(false)) {
                if (mpVLData) {
                    mpVLData->setCurrentPos(mSlider[i].mPageIndex, false);
                }
                setInputEvent(72);
            }
            if (mSlider[i].mpU8) {
                *mSlider[i].mpU8 = mSlider[i].mSlider.getSliderPos();
            }
        }
    }
    if (mpVLCtgr) { mpVLCtgr->execute(); }
    if (mpHLTab) { mpHLTab->execute(); }
    if (mpHLAOI) { mpHLAOI->execute(); }
    if (mpVLData) { mpVLData->execute(); }
    if (mpCtrlApply) { mpCtrlApply->execute(); }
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

void uGUIOption::updateWaitDataPulldown() {
    mCsrCtgr.update();
    mCloseBtn.update();
    mBtnGuide.update();
    if (mpVLCtgr != nullptr) {
        mpVLCtgr->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpHLTab != nullptr) {
        mpHLTab->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpHLAOI != nullptr) {
        mpHLAOI->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpVLData != nullptr) {
        mpVLData->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCtrlApply != nullptr) {
        mpCtrlApply->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    for (u32 i = 0; i < PULLDOWN_MAX; i++) {
        if (mPulldown[i].mpInstNull == nullptr || mPulldown[i].mpInstNull->isVisible()) {
            mPulldown[i].mPulldown.update();
        }
    }
    mSizeHPulldownList = mPulldown[mWakeupPulldown].mPulldown.getListSizeH();
    if (mPulldown[mWakeupPulldown].mPulldown.getState() == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
        setIdxPulldown(mWakeupPulldown);
        setNextFunc(&uGUIOption::updateWaitData);
        updateDisp();
    }
    scrollPageNull();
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

void uGUIOption::evDataDecide() {
    s32 sPosCtgr = mpVLCtgr->getCurrentPos();
    u32 uTabNum = mpTblMORes->mCtgr[sPosCtgr]->mTab.length();
    s32 sPosTab = mpHLTab->getCurrentPos();
    u32 uCaptionNum = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption.length();
    u32 uRefCnt = 0;
    u32 uCheckBoxNum = 0;
    u32 uSliderNum = 0;
    u32 uPulldownNum = 0;
    u32 uButtonNum = 0;
    for (u32 i = 0; i < uCaptionNum; i++) {
        u32 uDataNum = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData.length();
        if (uDataNum == 0) {
            continue;
        }
        for (u32 j = 0; j < uDataNum; j++, uRefCnt++) {
            u32 uDataId = uRefCnt;
            u32 uCtrlType = mpTblMORes->mCtgr[sPosCtgr]->mTab[sPosTab]->mCaption[i]->mData[j]->mCtrlType;
            switch (uCtrlType) {
            case rTblMenuOption::CTRLTYPE_CHECKBOX:
                if (uCheckBoxNum < 16) {
                    if (uDataId == (mpVLData ? mpVLData->getCurrentPos() : 0)) {
                        if (!mCheckBox[uCheckBoxNum].mChkBox.isForbid() && mCheckBox[uCheckBoxNum].mpBool) {
                            *mCheckBox[uCheckBoxNum].mpBool = !*mCheckBox[uCheckBoxNum].mpBool;
                        }
                        if (!cmpCurrentFunc(&uGUIOption::updateWaitData)) {
                            setNextFunc(&uGUIOption::updateWaitData);
                        }
                    }
                    uCheckBoxNum++;
                }
                break;
            case rTblMenuOption::CTRLTYPE_SLIDER:
            case rTblMenuOption::CTRLTYPE_GAMMA:
                if (uSliderNum < 16) {
                    if (uDataId == (mpVLData ? mpVLData->getCurrentPos() : 0)) {
                        if (!cmpCurrentFunc(&uGUIOption::updateWaitData)) {
                            setNextFunc(&uGUIOption::updateWaitData);
                        }
                    }
                    uSliderNum++;
                }
                break;
            case rTblMenuOption::CTRLTYPE_PULLDOWN:
                if (uPulldownNum < 16) {
                    if (uDataId == (mpVLData ? mpVLData->getCurrentPos() : 0)) {
                        if (!mPulldown[uPulldownNum].mPulldown.isWakeup()) {
                            if (mPulldown[uPulldownNum].mPulldown.wakeup()) {
                                mWakeupPulldown = uPulldownNum;
                                setNextFunc(&uGUIOption::updateWaitDataPulldown);
                            }
                        }
                    }
                    uPulldownNum++;
                }
                break;
            case rTblMenuOption::CTRLTYPE_BUTTON:
                if (uButtonNum < 16) {
                    if (uDataId == (mpVLData ? mpVLData->getCurrentPos() : 0)) {
                        u32 uDataId = mButton[uButtonNum].mDataId;
                        if (uDataId == 214) {
                            setNextFunc(&uGUIOption::updateWaitCalibration);
                        } else if (uDataId == 342) {
                            sMenu::getInstance()->getMenuKeyConfig()->init(&mKeyCustomManagers);
                            setNextFunc(&uGUIOption::updateWaitKeyConfig);
                        } else if (uDataId == 344) {
                            sMenu::getInstance()->getMenuKeyJobLink()->init(
                                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 346),
                                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 362),
                                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 361),
                                &mOptionSysTmp.mKeyJobLinks, &mKeyCustomManagers);
                            setNextFunc(&uGUIOption::updateWaitKeyJobLink);
                        }
                    }
                    uButtonNum++;
                }
                break;
            }
        }
    }
    updateDisp();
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

void uGUIOption::scrollPageNull() {
    if (mpInstNullPage == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse()) {
        mpInstNullPage->setPositionY(-mScrbarPage.getSliderPos());
    }
    f32 fPosYPageNull = mpInstNullPage->getPositionY();
    f32 fDistYOver = fPosYPageNull + mPosFocusInPage.y;
    if (fDistYOver - mDistYData < 0.0f && !static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse()) {
        fPosYPageNull += (fDistYOver - mDistYData) * -0.75f;
    } else if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse() || mSizeHPulldownList > 0.0f) {
        fDistYOver -= mSizeHMask - mSizeHPulldownList - 22.0f;
        if (fDistYOver > 0.0f) {
            fPosYPageNull += fDistYOver * -0.75f;
        }
    }
    if (fabs(fPosYPageNull) < 1.0f) {
        fPosYPageNull = 0.0f;
    }
    mpInstNullPage->setPositionY(fPosYPageNull);
    mScrbarPage.setSliderPos(-fPosYPageNull);
    const f32 fPosYScrBar = mSizeHMask - fPosYPageNull;
    if (fPosYScrBar > mPosYScrBarStart && fPosYScrBar > mSizeHMask) {
        mScrbarPage.setVisible(true);
        mScrbarPage.setSize(mSizeHMask, fPosYScrBar, mSizeHMask, false);
    } else if (mPosYScrBarStart == mSizeHMask && fPosYPageNull == 0.0f) {
        mScrbarPage.setVisible(false);
    }
}

void uGUIOption::updateWaitData() {
    mCsrCtgr.update();
    mCloseBtn.update();
    mBtnApply.update();
    mBtnInitialize.update();
    mBtnGuide.update();
    if (mpVLCtgr != nullptr) {
        mpVLCtgr->orCtrlF(8);
    }
    if (mpHLTab != nullptr) {
        mpHLTab->clrCtrlF(8);
    }
    if (mpVLData != nullptr) {
        mpVLData->clrCtrlF(8);
    }
    if (mpVLData != nullptr && mpVLData->getCurrentPos() == mpVLData->getItemNum() - 1) {
        if (mpHLAOI != nullptr) {
            mpHLAOI->clrCtrlF(8);
        }
    } else {
        if (mpHLAOI != nullptr) {
            mpHLAOI->orCtrlF(8);
        }
    }
    if (mpCtrlApply != nullptr) {
        mpCtrlApply->clrCtrlF(8);
    }
    for (u32 i = 0; i < 16; ++i) {
        if (mCheckBox[i].mpInstNull == nullptr || mCheckBox[i].mpInstNull->isVisible()) {
            mCheckBox[i].mChkBox.update();
        }
    }
    for (u32 i = 0; i < 16; ++i) {
        if (mSlider[i].mpInstNull == nullptr || mSlider[i].mpInstNull->isVisible()) {
            mSlider[i].mSlider.update();
            if (mSlider[i].mSlider.isFocus()) {
                mSlider[i].mSlider.execute(false);
                if (mSlider[i].mpU8 != nullptr) {
                    *mSlider[i].mpU8 = mSlider[i].mSlider.getSliderPos();
                }
            }
        }
    }
    for (u32 i = 0; i < 16; ++i) {
        if (mPulldown[i].mpInstNull == nullptr || mPulldown[i].mpInstNull->isVisible()) {
            mPulldown[i].mPulldown.update();
        }
    }
    for (u32 i = 0; i < 16; ++i) {
        if (mButton[i].mpInstNull == nullptr || mButton[i].mpInstNull->isVisible()) {
            mButton[i].mButton.update();
        }
    }
    updateReflectionData(&mOptionSysTmp, &mOptionChrTmp);
    scrollPageNull();
}

void uGUIOption::setIdxPulldown(u32 pulldownId) {
    extern const u8 ChatFilterParams[24] __asm__("_ZL16ChatFilterParams");
    if (mPulldown[pulldownId].mpU8 != nullptr) {
        *mPulldown[pulldownId].mpU8 = mPulldown[pulldownId].mPulldown.getIdx();
        if (mPulldown[pulldownId].mpU8 == &mSDTWork.mIdleEmotCtgr) {
            mSDTWork.mIdleEmot = 0;
            mOptionChrTmp.mPlayerIdlingEmotion = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionIdx(*mPulldown[pulldownId].mpU8, 0);
            mPulldown[pulldownId + 1].mPulldown.deleteMsgList();
            for (u32 uCnt = 0; uCnt < static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(mPulldown[pulldownId].mPulldown.getIdx()); uCnt++) {
                mPulldown[pulldownId + 1].mPulldown.addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEmotionMessageFromIndex(mPulldown[pulldownId].mPulldown.getIdx(), uCnt), true);
            }
            mPulldown[pulldownId + 1].mPulldown.setVisibleSize(mPulldown[pulldownId + 1].mPulldown.getMessageNum() <= 8 ? mPulldown[pulldownId + 1].mPulldown.getMessageNum() : 8);
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mIdleEmot) {
            mOptionChrTmp.mPlayerIdlingEmotion = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionIdx(mSDTWork.mIdleEmotCtgr, *mPulldown[pulldownId].mpU8);
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mChatFilter00) {
            selectChatFilterColor(mSDTWork, mOptionChrTmp);
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mChatFilterColor) {
            if (mSDTWork.mChatFilter00 < 12) {
                const u8 chat_filter = ChatFilterParams[mSDTWork.mChatFilter00 * 2];
                mOptionChrTmp.mChatChFilterColor[chat_filter] = *mPulldown[pulldownId].mpU8;
            }
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mChatFilter01) {
            selectChatFilterSE(mSDTWork, mOptionChrTmp);
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mChatFilterSE) {
            if (mSDTWork.mChatFilter01 < 12) {
                const u8 chat_filter = ChatFilterParams[mSDTWork.mChatFilter01 * 2];
                mOptionChrTmp.mChatChFilterSE[chat_filter] = *mPulldown[pulldownId].mpU8;
                u32 uSEId = static_cast<sGUIExt*>(sGUI::getInstance())->getChatChFilterSEId(mSDTWork.mChatFilterSE);
                if (uSEId != 0) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, uSEId);
                }
            }
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mPlCardOnView) {
            mOptionChrTmp.mPlCardOnView = getShareRangeFromIndex(*mPulldown[pulldownId].mpU8);
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mLightHardwareMode) {
            mOptionSysTmp.mLightHardwareMode = getLightHardWareModeFromIndex(*mPulldown[pulldownId].mpU8);
        } else if (mPulldown[pulldownId].mpU8 == &mSDTWork.mOthersEffTrans) {
            mOptionSysTmp.mOthersEffTrans = getOthersEfcTypeFromIndex(*mPulldown[pulldownId].mpU8);
        }
    }
}

void uGUIOption::updateExit() {
    end();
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

__attribute__((weak)) void uGUIOption::updatePage(bool bInit, bool bResetCtrl) {
    DDON_STUB("uGUIOption::updatePage")
    /* stub */
}

void uGUIOption::saveOptionData() {
    bool sendCardView = true;
    if (mOptionType <= 1) {
        static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys = mOptionSysTmp;
    } else {
        sendCardView = sGame::getInstance()->getCharData()->getOptionData().mPlCardOnView == mOptionChrTmp.mPlCardOnView;
        sGame::getInstance()->getCharData()->getOptionData() = mOptionChrTmp;
    }
    updatePage(false, false);
    updateDisp();
    static_cast<sEffectExt*>(sEffect::getInstance())->setOthersTransparencyPercentage(static_cast<sEffectExt::OPTION_OTHERS_EFC_TYPE>(static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mOthersEffTrans));
    sInputManager::getInstance()->setInputMode(static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType);
    mReqOnlineStatusSend = true;
    static_cast<sGUIExt*>(sGUI::getInstance())->noticeChatLogReset();
    static_cast<sGUIExt*>(sGUI::getInstance())->updateChatForm();
    static_cast<sGUIExt*>(sGUI::getInstance())->mServerOption.mIsStart = true;
    if (!sendCardView) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateArisenProfileShareRange(sGame::getInstance()->getCharData()->getOptionData().mPlCardOnView, 0);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 175), 0, nullptr, nullptr, 0, 0, true);
    for (u32 category_no = 0; category_no < 3; ++category_no) {
        cKeyCustomManager* const key_custom_manager = mKeyCustomManagers.getManager(category_no);
        if (key_custom_manager) {
            sInputManager::getInstance()->editApply(*key_custom_manager, category_no);
        }
    }
    cContextInstHm* const context_my_player = sContextManager::getInstance()->getContextMyPlayer();
    if (context_my_player && context_my_player->isValid()) {
        const u8 job_id = cContextInterface::getJob(context_my_player);
        sInputManager::getInstance()->setJobId(static_cast<nHuman::JOB_ENUM>(job_id));
    }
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

u8 uGUIOption::getOnlineStatusIndex(nCharacter::E_ONLINE_STATUS status) {
    for (u32 i = 0; i < 4; i++) {
        if (onlineStatusTblId[i] == status) {
            return i;
        }
    }
    return 0;
}

const MtDTI& uGUIOption::getDTI() const {
    return uGUIOption::DTI;
}

