// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICharacterSelect.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/GP.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cEditParam.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uEditSaveLoadFlow.h"
#include "uGUIAnnounce.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICharacterSelect::getDTI() const {
    return uGUICharacterSelect::DTI;
}

void* uGUICharacterSelect::operator new(size_t sz, u32 align) {
    return uGUICharacterSelect::getAllocator()->memAlloc(sz, align, uGUICharacterSelect::DTI.getID());
}

uGUICharacterSelect::uGUICharacterSelect() : uGUIsMenuBase(0u, false) {
    mpGmdDialog = nullptr;
    mpGUIRes = nullptr;
    memset(&mData, 0, sizeof(mData));
    orBaseF(BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICharacterSelect"), 0u, false);
    mProc = PR_SLEEP;
    mEndMode = END_MODE_NONE;
    mErrMode = END_MODE_NONE;
    mGUINameListArray.setAutoDelete(true);
    mGUIGPListArray.setAutoDelete(true);
    mTimer = 0.0f;
    mpSubVCtrl = nullptr;
    mpVCtrls.fill(nullptr);
    mpHCtrl = nullptr;
    mOldPos = -1;
    mpCharacterDataNum = nullptr;
    mppCharacterData = nullptr;
    mpGUISystemMsg = nullptr;
    mpAnnounce = nullptr;
    mSelectCharaIndex = 0;
    mIsLoading = false;
    mIsWakeup = false;
    mUpdateCourceFlag.onoff(UPDATE_COURCE_DRAW_FIRST_ON_FLAG, true);
    mUpdateCourceFlag.onoff(UPDATE_COURCE_MSG_ON_FLAG, true);
    mChangeMenuFlag.onoff(CHANGE_MENU_DEL_SEL_TO_CHAR, false);
    mChangeMenuFlag.onoff(CHANGE_MENU_CHAR_SEL_TO_DELETE, false);
    mHorizonInfos.setAutoDelete(true);
    mSwitch = 0u;
    mVAR_sw = 4u;
    mVAR_change_flow = 3u;
    mGUIUnderHelpMsgArray.setAutoDelete(true);
    mRefChargesInfo.setAutoDelete(true);
    mSelectBonusPage = 0u;
    mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_INIT;
    mClanMenuRno = CLAN_MENU_ROUTINE_INIT;
    mpSaveLoadFlow = nullptr;
    mVarGap = 0;
    mVarMargin = 0;
    mpPageCtrl = nullptr;
}

uGUICharacterSelect::~uGUICharacterSelect() {
    if (mpAnnounce != nullptr) {
        mpAnnounce->kill();
        mpAnnounce = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpSaveLoadFlow != nullptr) {
        mpSaveLoadFlow->kill();
        mpSaveLoadFlow = nullptr;
    }
    if (mpGmdDialog != nullptr) {
        mpGmdDialog->release();
        mpGmdDialog = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUICharacterSelect::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CHARACTER_SELECT_GUI"), 129u, 1466067039l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTERSELECT_RES_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_POP_PROFILE_RES_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTERSELECT_RES_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_POP_PROFILE_RES_GMD", 1u);
        }
    }
    return false;
}

__attribute__((weak)) void uGUICharacterSelect::setup() {
    DDON_STUB("uGUICharacterSelect::setup")
    /* stub */
}

void uGUICharacterSelect::kill() {
    this->uGUIBase::kill();
    if (mpAnnounce != nullptr) {
        mpAnnounce->kill();
        mpAnnounce = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICharacterSelect::move() {
    if (mData.mpINST_msg_loadicon00 != nullptr) {
        mData.mpINST_msg_loadicon00->setVisible(false);
    }
    mRefCursor.uGUIBase::cReferenceUIVlCursor::update();
    mRefNumPager.uGUIBase::cReferenceUINumPager::update();
    this->uGUIsMenuBase::move();
}

void uGUICharacterSelect::updatePtr() {
    if (mpAnnounce != nullptr) {
        if (!mpAnnounce->isEnable()) {
            mpAnnounce = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpSaveLoadFlow == nullptr) {
        return;
    }
    if (mpSaveLoadFlow->isEnable()) {
        return;
    }
    mpSaveLoadFlow = nullptr;
}

void uGUICharacterSelect::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    cGUIInstNull* t0 = mpInstNullBase;
    if (t0 == nullptr) {
        return;
    }
    t0->setScaleX(fScaleRate);
    t0->setScaleY(fScaleRate);
    t0->setScaleZ(fScaleRate);
}

__attribute__((weak)) void uGUICharacterSelect::updateListDraw() {
    DDON_STUB("uGUICharacterSelect::updateListDraw")
    /* stub */
}

bool uGUICharacterSelect::isSafeCharacterData() {
    if (mppCharacterData != nullptr) {
        if ((*mppCharacterData) != nullptr) {
            if (mpCharacterDataNum != nullptr) {
                return mIsWakeup;
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUICharacterSelect::wakeup() {
    DDON_STUB("uGUICharacterSelect::wakeup")
    /* stub */
}

void uGUICharacterSelect::moveInput() {
    if (!isDraw()) {
        return;
    }
    if (mRefTextBox.isWakeupKeyboard()) {
        mRefTextBox.execute();
        return;
    }
    if (mEndMode == END_MODE_NONE) {
        uGUIBase::cVerticalList* pCtrl = static_cast<uGUIBase::cVerticalList*>(getCurrentVControl(mProc, false));
        uGUIBase::cVerticalList* pPastCtrl = static_cast<uGUIBase::cVerticalList*>(getPastVControl(mProc, false));
        if (pCtrl != nullptr && !sGame::getInstance()->isFadeIn() && !sGame::getInstance()->isFadeOutBusy()) {
            pCtrl->execute();
        }
        if (pPastCtrl != nullptr && !sGame::getInstance()->isFadeIn() && !sGame::getInstance()->isFadeOutBusy()) {
            pPastCtrl->execute();
        }
    }
    if (mProc != PR_DELETE_INPUT_CODE) {
        if (mpHCtrl != nullptr) {
            mpHCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            mpPageCtrl->execute();
        }
        mRefNumPager.execute();
    } else {
        if (mpHCtrl != nullptr) {
            mpHCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpHCtrl != nullptr) {
            mpHCtrl->execute();
        }
    }
}

__attribute__((weak)) void uGUICharacterSelect::moveEvent() {
    DDON_STUB("uGUICharacterSelect::moveEvent")
    /* stub */
}

void uGUICharacterSelect::updateRight(s32 idx) {
    if (!isSafeCharacterData()) {
        return;
    }
    if (idx >= static_cast<s32>(mGUINameListArray.size()) - 1) {
        return;
    }
    if (idx >= *mpCharacterDataNum) {
        return;
    }
    MtStringEx<128> tmpStr;
    cCharacterData& data = (*mppCharacterData)[idx];
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_job, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(data.getCurrentJob()), 0, false);
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_lv, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), 0, false);
    tmpStr.format("%d", data.getCurrentJobLv());
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_num, tmpStr, 0, false);
    if (mData.mpINST_msg_fix_status != nullptr) {
        mData.mpINST_msg_fix_status->setCurrentFrame(data.mCharData.mCharacterEdit.mSex, true);
    }
    if (mData.mpINST_fix_job_st != nullptr) {
        mData.mpINST_fix_job_st->setCurrentFrame(convertJobID2ResJobFrame(static_cast<nHuman::JOB_ENUM>(data.mCharData.mCurrentJob)), true);
    }
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_ptxt00, cGUIUtility::getPlayPurposeMainStr(this, data.mCharData.mMatchProfile.mPlayPurposeMain), 0, false);
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_ptxt01, cGUIUtility::getPlayPurposeSubStr(this, data.mCharData.mMatchProfile.mPlayPurposeSub), 0, false);
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_ptxt02, cGUIUtility::getPlayStyleStr(this, data.mCharData.mMatchProfile.mPlayStyle), 0, false);
    MtString ngStr;
    cGUIUtility::replaceNGWord(ngStr, data.mCharData.mMatchProfile.mComment, 0);
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_txt07, ngStr, 0, false);
    setObjectMessage(mData.mpOBJ_msg_fix_status_m_party03, data.mCharData.mMatchProfile.mInviteWait ? getGMDMsg(9, 1) : getGMDMsg(10, 1), 0, false);
    if (data.mCharData.mCardClan.mIsJoin) {
        setObjectMessage(mData.mpOBJ_msg_fix_status_m_txt00, data.mCharData.mCardClan.mName, 0, false);
    } else {
        setObjectMessage(mData.mpOBJ_msg_fix_status_m_txt00, "", 0, false);
    }
    if (data.mCharData.mOption.mIsClanNtc) {
        setObjectMessage(mData.mpOBJ_msg_fix_status_m_txt01, getGMDMsg(26, 0), 0, false);
    } else {
        setObjectMessage(mData.mpOBJ_msg_fix_status_m_txt01, getGMDMsg(27, 0), 0, false);
    }
    updateBonusCource();
    updateBonusData();
}

__attribute__((weak)) void uGUICharacterSelect::updateBonusCource() {
    DDON_STUB("uGUICharacterSelect::updateBonusCource")
    /* stub */
}

void uGUICharacterSelect::updateSave() {
    if (mSaveLoadRno != EDIT_SAVE_LOAD_ROUTINE_END) {
        if (mSaveLoadRno == EDIT_SAVE_LOAD_ROUTINE_WAIT) {
            if (mpSaveLoadFlow != nullptr) {
                if (!mpSaveLoadFlow->isBusy()) {
                    mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_END;
                }
            } else {
                mProc = PR_CHARACTER_SELECT;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterSelect::updateInit);
                reserveFlow(0u, false);
            }
        } else {
            if (mSaveLoadRno == EDIT_SAVE_LOAD_ROUTINE_INIT) {
                cVerticalList* t0 = mpVCtrls.elems[1];
                if (t0 != nullptr) {
                    if (mpSaveLoadFlow != nullptr) {
                        mpSaveLoadFlow->kill();
                        mpSaveLoadFlow = nullptr;
                    }
                    if ((mpSaveLoadFlow = new (16u) uEditSaveLoadFlow) != nullptr) {
                        cCharacterData::stCharacterEdit edit;
                        memcpy(static_cast<void*>(&edit), static_cast<const void*>(&(*mppCharacterData)[t0->mCurrentPos].mCharData.mCharacterEdit), 312ul);
                        cEditParam param;
                        param.copyFromCharacterData(&edit);
                        mpSaveLoadFlow->setEditParam(param);
                        mpSaveLoadFlow->setGmdDialog(mpGmdDialog);
                        mpSaveLoadFlow->startSaveLoad(nEditSaveLoadFlow::MODE_SAVE);
                        mpSaveLoadFlow->setCharaInfo(param.mBodyType, &(*mppCharacterData)[t0->mCurrentPos].mCharData.mCharacterEdit.mName.mFirstName[0], &(*mppCharacterData)[t0->mCurrentPos].mCharData.mCharacterEdit.mName.mLastName[0]);
                        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(mpSaveLoadFlow), sUnitExt::GPT_UI_SUB);
                        mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_WAIT;
                    } else {
                        mProc = PR_CHARACTER_SELECT;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterSelect::updateInit);
                        reserveFlow(0u, false);
                    }
                } else {
                    mProc = PR_CHARACTER_SELECT;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterSelect::updateInit);
                    reserveFlow(0u, false);
                }
            }
        }
    } else {
        mProc = PR_CHARACTER_SELECT;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterSelect::updateInit);
        reserveFlow(1u, false);
    }
}

__attribute__((weak)) void uGUICharacterSelect::updateClanMenu() {
    DDON_STUB("uGUICharacterSelect::updateClanMenu")
    /* stub */
}

__attribute__((weak)) void uGUICharacterSelect::createNameList(u32 num) {
    DDON_STUB("uGUICharacterSelect::createNameList")
    /* stub */
}

void uGUICharacterSelect::createHorizonInfo(u32 num) {
    if (num < 2) {
        num = 2;
    }
    mHorizonInfos.deleteAll(true);
    for (u32 i = 0; i < num; i++) {
        mHorizonInfos.add(new (16) cHorizonInfo);
    }
}

void uGUICharacterSelect::adjustControl() {
    PR v0_0 = mProc;
    if (v0_0 == PR_CHARACTER_SELECT) {
        return;
    } else {
        cHorizontalList* v1_1 = mpHCtrl;
        if (v1_1 == nullptr) {
            return;
        } else {
            cVerticalList* v3_0;
            if (v0_0 != PR_DELETE_COMPLETE) {
                if (v0_0 == PR_DELETE_INPUT_CODE) {
                    v3_0 = mpVCtrls.elems[3];
                } else {
                    if (v0_0 != PR_DELETE_SELECT_CHARACTER) {
                        v1_1->resetItemNum(0, static_cast<const u32*>(nullptr), 0);
                        mpHCtrl->clearMouseTouchList();
                        return;
                    } else {
                        if (mpSubVCtrl->mCurrentPos != 0) {
                            v3_0 = mpSubVCtrl;
                        } else {
                            v3_0 = mpVCtrls.elems[2];
                        }
                    }
                }
            } else {
                v3_0 = mpVCtrls.elems[6];
            }
            if (v3_0 == nullptr) {
                v1_1->resetItemNum(0, static_cast<const u32*>(nullptr), 0);
                mpHCtrl->clearMouseTouchList();
                return;
            } else {
                s32 t0 = v3_0->mCurrentPos;
                if (t0 == 0) {
                    v1_1->resetItemNum(0, static_cast<const u32*>(nullptr), 0);
                    mpHCtrl->clearMouseTouchList();
                    return;
                } else {
                    v1_1->resetItemNum(static_cast<cHorizonInfo*>(mHorizonInfos.getBuffer()[t0])->mMax, static_cast<const u32*>(nullptr), static_cast<cHorizonInfo*>(mHorizonInfos.getBuffer()[t0])->mNow);
                    mpHCtrl->clearMouseTouchList();
                    if (static_cast<cHorizonInfo*>(mHorizonInfos.getBuffer()[t0])->mMax <= 0) {
                        return;
                    } else {
                        s32 i = 0;
                        for (s32 v4_11 = t0;;) {
                            cHorizontalList* t1 = mpHCtrl;
                            cGUIInstAnimation* t2 = mRefButtons.elems[(static_cast<unsigned int>(i) <= 2) ? i : 0].getInstance();
                            t1->addMouseTouchList(static_cast<cGUIInstance*>(t2), static_cast<cGUIObject*>(mRefButtons.elems[(static_cast<unsigned int>(i) <= 2) ? i : 0].getMouseOverObject()), i, static_cast<cGUIObject*>(nullptr), 1u, 1u, i);
                            if ((i + 1) < static_cast<cHorizonInfo*>(mHorizonInfos.getBuffer()[v4_11])->mMax) {
                                i = i + 1;
                            } else {
                                break;
                            }
                        }
                        return;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUICharacterSelect::updateInit() {
    DDON_STUB("uGUICharacterSelect::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUICharacterSelect::updateWait() {
    DDON_STUB("uGUICharacterSelect::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUICharacterSelect::updateError() {
    DDON_STUB("uGUICharacterSelect::updateError")
    /* stub */
}

__attribute__((weak)) void uGUICharacterSelect::updateExit() {
    DDON_STUB("uGUICharacterSelect::updateExit")
    /* stub */
}

u32 uGUICharacterSelect::evCtrlVMove(cControl::Message* msg) {
    adjustControl();
    setInputEvent(74u);
    return 0;
}

__attribute__((weak)) u32 uGUICharacterSelect::evCtrlVMoveEx(cControl::Message* msg) {
    DDON_STUB("uGUICharacterSelect::evCtrlVMoveEx")
    return {};
}

__attribute__((weak)) u32 uGUICharacterSelect::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUICharacterSelect::evCtrlDecide")
    return {};
}

u32 uGUICharacterSelect::evCtrlDecideDeleteButton(cControl::Message* msg) {
    setInputEvent(76u);
    return 0;
}

u32 uGUICharacterSelect::evCtrlCancel(cControl::Message* msg) {
    if (mProc == PR_DELETE_COMPLETE) {
        setInputEvent(73u);
    } else {
        setInputEvent(67u);
    }
    return 0;
}

__attribute__((weak)) u32 uGUICharacterSelect::evCtrlStart(cControl::Message* msg) {
    DDON_STUB("uGUICharacterSelect::evCtrlStart")
    return {};
}

__attribute__((weak)) u32 uGUICharacterSelect::evCtrlTopButton(cControl::Message* msg) {
    DDON_STUB("uGUICharacterSelect::evCtrlTopButton")
    return {};
}

u32 uGUICharacterSelect::evCtrlPageMove(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    cCharacterData* * v1_0 = mppCharacterData;
    if (v1_0 == nullptr) {
        return 0;
    }
    if ((*v1_0) == nullptr) {
        return 0;
    }
    s32* v3_1 = mpCharacterDataNum;
    if (v3_1 == nullptr) {
        return 0;
    }
    if (!mIsWakeup) {
        return 0;
    }
    s32 v5_2 = mSelectCharaIndex;
    u32 v5_0 = mGUINameListArray.size();
    if (v5_2 >= static_cast<int>(v5_0 - 1u)) {
        return 0;
    }
    if (v5_2 >= (*v3_1)) {
        return 0;
    }
    cVerticalList* v7_1;
    s32 row;
    switch (static_cast<unsigned int>(mProc - 1)) {
        case 0:
        {
            v7_1 = mpVCtrls.elems[1];
            break;
        }
        case 1:
        {
            v7_1 = mpVCtrls.elems[2];
            break;
        }
        case 2:
        {
            return 0;
        }
        case 5:
        {
            v7_1 = mpVCtrls.elems[6];
            break;
        }
        default:
        {
            row = 0;
            goto region_a11eea;
        }
    }
    if (v7_1 == nullptr) {
        row = 0;
    } else {
        row = v7_1->getCurrentPos();
    }
    region_a11eea:;
    if (row < static_cast<int>(v5_0)) {
        if (static_cast<cGUINameList*>(mGUINameListArray.getBuffer()[row])->mIsNew) {
            return 0;
        }
    }
    setInputEvent(79u);
    return 0;
}

__attribute__((weak)) void uGUICharacterSelect::addUnderHelp(nKeyCustom::KB_CUSTOM type, MT_CTSTR msg) {
    DDON_STUB("uGUICharacterSelect::addUnderHelp")
    /* stub */
}

__attribute__((weak)) void uGUICharacterSelect::updateUnderHelp() {
    DDON_STUB("uGUICharacterSelect::updateUnderHelp")
    /* stub */
}

MtObject* uGUICharacterSelect::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect;
}

const MtDTI& uGUICharacterSelect::cGUINameList::getDTI() const {
    return uGUICharacterSelect::cGUINameList::DTI;
}

MtObject* uGUICharacterSelect::cGUINameList::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cGUINameList;
}

const MtDTI& uGUICharacterSelect::cHorizonInfo::getDTI() const {
    return uGUICharacterSelect::cHorizonInfo::DTI;
}

MtObject* uGUICharacterSelect::cHorizonInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cHorizonInfo;
}

const MtDTI& uGUICharacterSelect::cGUIGPList::getDTI() const {
    return uGUICharacterSelect::cGUIGPList::DTI;
}

MtObject* uGUICharacterSelect::cGUIGPList::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cGUIGPList;
}

const MtDTI& uGUICharacterSelect::cGUIUnderHelpMsg::getDTI() const {
    return uGUICharacterSelect::cGUIUnderHelpMsg::DTI;
}

MtObject* uGUICharacterSelect::cGUIUnderHelpMsg::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cGUIUnderHelpMsg;
}

inline uGUICharacterSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterSelect::MyDTI uGUICharacterSelect::DTI("uGUICharacterSelect", &::uGUIsMenuBase::DTI, 5408ul, 0u, 0u);

inline uGUICharacterSelect::cHorizonInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterSelect::cHorizonInfo::MyDTI uGUICharacterSelect::cHorizonInfo::DTI("uGUICharacterSelect::cHorizonInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUICharacterSelect::cGUINameList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterSelect::cGUINameList::MyDTI uGUICharacterSelect::cGUINameList::DTI("uGUICharacterSelect::cGUINameList", &::MtObject::DTI, 192ul, 0u, 0u);

inline uGUICharacterSelect::cGUIGPList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterSelect::cGUIGPList::MyDTI uGUICharacterSelect::cGUIGPList::DTI("uGUICharacterSelect::cGUIGPList", &::MtObject::DTI, 80ul, 0u, 0u);

inline uGUICharacterSelect::cGUIUnderHelpMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterSelect::cGUIUnderHelpMsg::MyDTI uGUICharacterSelect::cGUIUnderHelpMsg::DTI("uGUICharacterSelect::cGUIUnderHelpMsg", &::MtObject::DTI, 64ul, 0u, 0u);

template MtTypedArray<uGUIBase::cReferenceUIChargesInfo>::~MtTypedArray();

template MtTypedArray<uGUICharacterSelect::cGUIGPList>::~MtTypedArray();

template MtTypedArray<uGUICharacterSelect::cGUINameList>::~MtTypedArray();

template MtTypedArray<uGUICharacterSelect::cGUIUnderHelpMsg>::~MtTypedArray();

template MtTypedArray<uGUICharacterSelect::cHorizonInfo>::~MtTypedArray();

