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

namespace nGUIExt { using StringKeyCustomIconTag = MtStringEx<128>; }
namespace nCharacterEdit { using GuideIconTag = nGUIExt::StringKeyCustomIconTag; }
namespace nCharacterEdit { void getGuideIconTag(nCharacterEdit::GuideIconTag& guideIconTag, nKeyCustom::KB_CUSTOM keyCustom); }

MtObject* uGUICharacterSelect::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect;
}

void* uGUICharacterSelect::operator new(size_t sz, u32 align) {
    return uGUICharacterSelect::getAllocator()->memAlloc(sz, align, uGUICharacterSelect::DTI.getID());
}

MtObject* uGUICharacterSelect::cHorizonInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cHorizonInfo;
}

MtObject* uGUICharacterSelect::cGUINameList::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cGUINameList;
}

MtObject* uGUICharacterSelect::cGUIGPList::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cGUIGPList;
}

MtObject* uGUICharacterSelect::cGUIUnderHelpMsg::MyDTI::newInstance() const {
    return new (16u) uGUICharacterSelect::cGUIUnderHelpMsg;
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

void uGUICharacterSelect::createHorizonInfo(u32 num) {
    if (num < 2) {
        num = 2;
    }
    mHorizonInfos.deleteAll(true);
    for (u32 i = 0; i < num; i++) {
        mHorizonInfos.add(new (16) cHorizonInfo);
    }
}

__attribute__((weak)) u32 uGUICharacterSelect::evCtrlVMoveEx(cControl::Message* msg) {
    DDON_STUB("uGUICharacterSelect::evCtrlVMoveEx")
    return {};
}

u32 uGUICharacterSelect::evCtrlDecide(cControl::Message* msg) {
    switch (mProc) {
    case PR_CHARACTER_SELECT: {
        s32 row = getCurrentVPos(false);
        if (row < static_cast<s32>(mGUINameListArray.length()) && mGUINameListArray[row]->mIsNew) {
            setInputEvent(INPUT_EVENT_NEW_CREATE);
        } else {
            setInputEvent(INPUT_EVENT_CHARACTER_SEL_DEC);
        }
        break;
    }
    case PR_DELETE_SELECT_CHARACTER:
        setInputEvent(INPUT_EVENT_DEL_CHARACTER_SEL_DEC);
        break;
    case PR_DELETE_INPUT_CODE: {
        setInputEvent(INPUT_EVENT_DELETE_INPUT_CODE_DEC);
        const s32 row = getCurrentVPos(false);
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            mHorizonInfos[row]->mNow = msg->click_vol;
        } else {
            mHorizonInfos[row]->mNow = mpHCtrl->getCurrentPos();
        }
        if (row == 1) {
            if (mHorizonInfos[1]->mNow == 0) {
                if (strcmp(mRefTextBox.getMessage(), mNeedDelCode) != 0 && msg != nullptr) {
                    msg->changeSE = 20;
                }
            }
        }
        break;
    }
    case PR_DELETE_COMPLETE:
        setInputEvent(INPUT_EVENT_DELETE_COMPLETE);
        break;
    default:
        break;
    }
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

u32 uGUICharacterSelect::evCtrlStart(cControl::Message* msg) {
    if (mProc == PR_CHARACTER_SELECT) {
        const s32 posNow = getCurrentVPos(false);
        if (posNow < static_cast<s32>(mGUINameListArray.length()) && !mGUINameListArray[posNow]->mIsNew) {
            setInputEvent(INPUT_EVENT_SAVE);
            return 0;
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    return 0;
}

__attribute__((weak)) u32 uGUICharacterSelect::evCtrlTopButton(cControl::Message* msg) {
    DDON_STUB("uGUICharacterSelect::evCtrlTopButton")
    return {};
}

u32 uGUICharacterSelect::evCtrlVMove(cControl::Message* msg) {
    adjustControl();
    setInputEvent(74u);
    return 0;
}

u32 uGUICharacterSelect::evCtrlDecideDeleteButton(cControl::Message* msg) {
    setInputEvent(76u);
    return 0;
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

__attribute__((weak)) void uGUICharacterSelect::createNameList(u32 num) {
    DDON_STUB("uGUICharacterSelect::createNameList")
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

void uGUICharacterSelect::updateListDraw() {
    uGUIBase::cVerticalList* pMainCtrl = static_cast<uGUIBase::cVerticalList*>(getCurrentVControl(mProc, true));
    if (pMainCtrl != nullptr) {
        const s32 VAR_Y = getVariableInitParamS32FromId(1);
        for (s32 i = 0; i < static_cast<s32>(mGUINameListArray.length()); i++) {
            if (i > *mpCharacterDataNum) {
                mGUINameListArray[i]->mInst.setVisible(false);
                continue;
            }
            if (!pMainCtrl->isVisibleIndex(i)) {
                mGUINameListArray[i]->mInst.setVisible(false);
                continue;
            }
            if (mProc == PR_DELETE_SELECT_CHARACTER && mGUINameListArray[i]->mIsNew) {
                mGUINameListArray[i]->mInst.setVisible(false);
                continue;
            }
            mGUINameListArray[i]->mInst.setVisible(true);
            s32 idx = i - pMainCtrl->getVisibleTopPos();
            mGUINameListArray[i]->mInst.setRefPositionY(static_cast<f32>(idx * VAR_Y));
        }
    }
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

void uGUICharacterSelect::wakeup() {
    setDraw(true);
    setMove(true);
    if (mProc == PR_SLEEP) {
        setProc(PR_CHARACTER_SELECT, SW_NONE);
    } else {
        setProc(PR_CHARACTER_SELECT, SW_status);
    }
    createNameList(mpCharacterDataNum != nullptr ? *mpCharacterDataNum : 0);
    mEndMode = END_MODE_NONE;
    mResult = RESULT_NONE;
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

void uGUICharacterSelect::updateBonusCource() {
    if (mUpdateCourceFlag.check(UPDATE_COURCE_DRAW_FIRST_ON_FLAG) || mUpdateCourceFlag.check(UPDATE_COURCE_DRAW_ON_FLAG)) {
        mUpdateCourceFlag.onoff(UPDATE_COURCE_DRAW_FIRST_ON_FLAG, false);
        for (u32 i = 0; i < sGame::getInstance()->mChargeCourseParam.length(); i++) {
            cGUIGPList* p = mGUIGPListArray[i];
            if (p != nullptr) {
                p->mInst.setVisible(false);
            }
            if (mRefChargesInfo[i] != nullptr) {
                mRefChargesInfo[i]->setVisible(false);
                mRefChargesInfo[i]->deleteData();
            }
        }
        u32 count = 0;
        u32 num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mCharacters[mSelectCharaIndex]->m_GpCourseValidList.length();
        if (num == 0) {
            mRefNumPager.setVisible(false);
        } else {
            mRefNumPager.setVisible(true);
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->resetItemNum(num / (BONUS_IDX_MAX + 1) + 1, nullptr, mSelectBonusPage == static_cast<u32>(-1) ? mpPageCtrl->getCurrentPos() : mSelectBonusPage);
            }
        }
        u32 idx = mSelectBonusPage * BONUS_IDX_MAX;
        for (u32 i = idx; i < (num <= idx + BONUS_IDX_MAX ? num : idx + BONUS_IDX_MAX); i++) {
            CDataGPCourseValid* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mCharacters[mSelectCharaIndex]->m_GpCourseValidList.at(i);
            if (pData != nullptr) {
                sGame::chargeCourseParam* pParam = sGame::getInstance()->getChargeCourse(pData->m_unCourseID);
                if (pParam != nullptr) {
                    cGUIGPList* p = mGUIGPListArray[count];
                    if (p != nullptr) {
                        p->mInst.setVisible(true);
                    }
                    if (mRefChargesInfo[count] != nullptr) {
                        mRefChargesInfo[count]->setVisible(true);
                        mRefChargesInfo[count]->addDataToCharaSel(pParam->mCourseId, pData->m_ullEndTime, 0x46, nullptr);
                    }
                    count++;
                }
            }
        }
        if (count != 0) {
            mUpdateCourceFlag.onoff(UPDATE_COURCE_MSG_ON_FLAG, false);
        } else {
            mUpdateCourceFlag.onoff(UPDATE_COURCE_MSG_ON_FLAG, true);
        }
    }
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

void uGUICharacterSelect::updateClanMenu() {
    switch (mClanMenuRno) {
    case CLAN_MENU_ROUTINE_INIT: {
        mClanMenuRno = CLAN_MENU_ROUTINE_END;
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->kill();
            mpGUISystemMsg = nullptr;
        }
        s32 ini = 0;
        uGUIBase::cVerticalList* pCtrl = static_cast<uGUIBase::cVerticalList*>(getCurrentVControl(PR_CHARACTER_SELECT, false));
        if (pCtrl != nullptr) {
            cCharacterData& data = (*mppCharacterData)[pCtrl->mCurrentPos];
            ini = data.mCharData.mOption.mIsClanNtc ? 0 : 1;
            mpGUISystemMsg = cGUIUtility::reqDialog(
                nGUIExt::DIALOG_TYPE_ROW_BUTTON,
                getGMDMsg(28, 0),
                ini,
                getGMDMsg(29, 0),
                getGMDMsg(30, 0),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4),
                nullptr,
                false);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
                mClanMenuRno = CLAN_MENU_ROUTINE_WAIT;
            } else {
                mClanMenuRno = CLAN_MENU_ROUTINE_END;
            }
        }
        break;
    }
    case CLAN_MENU_ROUTINE_WAIT: {
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                s32 choice = mpGUISystemMsg->getChoicePos(-1);
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                }
                switch (choice) {
                case 0: {
                    uGUIBase::cVerticalList* pCtrl = static_cast<uGUIBase::cVerticalList*>(getCurrentVControl(PR_CHARACTER_SELECT, false));
                    if (pCtrl != nullptr) {
                        cCharacterData& data = (*mppCharacterData)[pCtrl->mCurrentPos];
                        data.mCharData.mOption.mIsClanNtc = true;
                    }
                    break;
                }
                case 1: {
                    uGUIBase::cVerticalList* pCtrl = static_cast<uGUIBase::cVerticalList*>(getCurrentVControl(PR_CHARACTER_SELECT, false));
                    if (pCtrl != nullptr) {
                        cCharacterData& data = (*mppCharacterData)[pCtrl->mCurrentPos];
                        data.mCharData.mOption.mIsClanNtc = false;
                    }
                    break;
                }
                default:
                    break;
                }
                mClanMenuRno = CLAN_MENU_ROUTINE_END;
            }
        } else {
            mClanMenuRno = CLAN_MENU_ROUTINE_END;
        }
        break;
    }
    case CLAN_MENU_ROUTINE_END: {
        mClanMenuRno = CLAN_MENU_ROUTINE_INIT;
        setProc(PR_CHARACTER_SELECT, SW_status);
        break;
    }
    default:
        break;
    }
}

void uGUICharacterSelect::updateError() {
    if (mpAnnounce == nullptr) {
        mProc = PR_CHARACTER_SELECT;
        setNextFunc(&uGUICharacterSelect::updateWait);
    }
    for (s32 i = 0; i < static_cast<s32>(mRefrenceUIArray.length()); i++) {
        mRefrenceUIArray[i]->update();
    }
    updateCameraForbit(true);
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

void uGUICharacterSelect::updateExit() {
    updateCameraForbit(true);
    end();
}

void uGUICharacterSelect::updateInit() {
    for (u32 i = 0; i < mHorizonInfos.size(); i++) {
        mHorizonInfos[i]->mMax = 1;
    }
    
    initUnderHelp();
    
    addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_DECIDE, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage()->getMessage(3));
    addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_CANCEL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage()->getMessage(4));
    addUnderHelp(nKeyCustom::KEY_CUSTOM_LSTICK_UP, getGMDMsg(21, 0));
    addUnderHelp(nKeyCustom::KEY_CUSTOM_RSTICK_UP, getGMDMsg(22, 0));
    addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_START, mpGmdDialog != nullptr ? mpGmdDialog->getMessage(9) : "");
    addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDMsg(23, 0));
    
    for (s32 i = 0; i < static_cast<s32>(mRefrenceUIArray.length()); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    
    switch (mProc) {
    case PR_SLEEP:
        setDraw(false);
        setMove(false);
        break;
    case PR_CHARACTER_SELECT:
        mDelBtnName = getGMDMsg(4, 0);
        cGUIUtility::setCurrentFrame(mData.mpINST_msg_delbtn, 0.0f, true);
        setCurrentVPos(1, PR_DELETE_SELECT_CHARACTER);
        break;
    case PR_DELETE_SELECT_CHARACTER:
        mDelBtnName = getGMDMsg(10, 0);
        cGUIUtility::setCurrentFrame(mData.mpINST_msg_delbtn, 1.0f, true);
        break;
    case PR_DELETE_INPUT_CODE:
        mHorizonInfos[1]->mMax = 2;
        for (u32 i = 0; i < mHorizonInfos.size(); i++) {
            mHorizonInfos[i]->mNow = 0;
        }
        setCurrentVPos(0, PR_MAX);
        if (isSafeCharacterData()) {
            MtStringEx<128> str;
            str.format("%s %s", (*mppCharacterData)[mSelectCharaIndex].getFirstName(), (*mppCharacterData)[mSelectCharaIndex].getLastName());
            setObjectMessage(mData.mpOBJ_msg_pop03_m_name, str, 0, false);
        }
        break;
    case PR_DELETE_WAIT:
        mTimer = 0.0f;
        break;
    case PR_SAVE:
        mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_INIT;
        break;
    case PR_CLAN_MENU:
        mClanMenuRno = CLAN_MENU_ROUTINE_INIT;
        break;
    default:
        break;
    }
    
    adjustControl();
    updateWait();
    setNextFunc(&uGUICharacterSelect::updateWait);
}

void uGUICharacterSelect::addUnderHelp(nKeyCustom::KB_CUSTOM type, MT_CTSTR msg) {
    u32 length = mGUIUnderHelpMsgArray.length();
    for (u32 i = 0; i < length; i++) {
        cGUIUnderHelpMsg* pMsg = mGUIUnderHelpMsgArray[i];
        if (pMsg->mInst.isVisible()) {
            continue;
        }
        pMsg->mInst.setVisible(true);
        nCharacterEdit::GuideIconTag guide_icon_tag;
        ::nCharacterEdit::getGuideIconTag(guide_icon_tag, type);
        setObjectMessage(pMsg->mpMsgKey, guide_icon_tag, 0, false);
        setObjectMessage(pMsg->mpMsg, msg, 0, false);
        cGUIUtility::setPosX(pMsg->mpMsg, cGUIUtility::getMsgWidth(pMsg->mpMsgKey) + mVarMargin);
        if (i != 0) {
            cGUIUnderHelpMsg* pMsgPrev = mGUIUnderHelpMsgArray[i - 1];
            s32 width = cGUIUtility::getMsgWidth(pMsgPrev->mpMsgKey) + cGUIUtility::getMsgWidth(pMsgPrev->mpMsg);
            width += mVarGap;
            pMsg->mInst.setRefPositionX(pMsgPrev->mInst.getRefPositionX() + width);
        }
        break;
    }
}

__attribute__((weak)) void uGUICharacterSelect::updateWait() {
    DDON_STUB("uGUICharacterSelect::updateWait")
    /* stub */
}

void uGUICharacterSelect::updateUnderHelp() {
    u32 length = mGUIUnderHelpMsgArray.length();
    for (u32 i = 0; i < length; i++) {
        bool isCtrl = static_cast<s32>(mProc) < PR_DELETE_INPUT_CODE;
        mGUIUnderHelpMsgArray[i]->mInst.setVisible(isCtrl);
        if (i == HELP_MSG_SAVE || i == HELP_MSG_CLAN_MENU) {
            mGUIUnderHelpMsgArray[i]->mInst.setVisible(false);
            if (mProc == PR_CHARACTER_SELECT) {
                const s32 posNow = getCurrentVPos(false);
                if (mpSubVCtrl->getCurrentPos() != 1 && posNow < static_cast<s32>(mGUINameListArray.length()) && !mGUINameListArray[posNow]->mIsNew) {
                    mGUIUnderHelpMsgArray[i]->mInst.setVisible(true);
                }
            }
        }
    }
}

const MtDTI& uGUICharacterSelect::getDTI() const {
    return uGUICharacterSelect::DTI;
}

const MtDTI& uGUICharacterSelect::cGUIUnderHelpMsg::getDTI() const {
    return uGUICharacterSelect::cGUIUnderHelpMsg::DTI;
}

const MtDTI& uGUICharacterSelect::cGUIGPList::getDTI() const {
    return uGUICharacterSelect::cGUIGPList::DTI;
}

const MtDTI& uGUICharacterSelect::cGUINameList::getDTI() const {
    return uGUICharacterSelect::cGUINameList::DTI;
}

const MtDTI& uGUICharacterSelect::cHorizonInfo::getDTI() const {
    return uGUICharacterSelect::cHorizonInfo::DTI;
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

template MtTypedArray<uGUICharacterSelect::cGUIUnderHelpMsg>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIChargesInfo>::~MtTypedArray();

template MtTypedArray<uGUICharacterSelect::cGUIGPList>::~MtTypedArray();

template MtTypedArray<uGUICharacterSelect::cHorizonInfo>::~MtTypedArray();

template MtTypedArray<uGUICharacterSelect::cGUINameList>::~MtTypedArray();

