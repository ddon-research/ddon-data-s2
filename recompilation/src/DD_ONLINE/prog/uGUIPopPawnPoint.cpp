// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopPawnPoint.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/SupportPoint.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const s32 CONTENTS_TO_STATUS_PARAM_TYPE[3] = {
    0,
    1,
    0,
};

static const s32 CLICK_TO_CONTENTS[4] = {
    0,
    1,
    2,
    2,
};

inline uGUIPopPawnPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPawnPoint::MyDTI uGUIPopPawnPoint::DTI("uGUIPopPawnPoint", &::uGUIBase::DTI, 5968ul, 0u, 0u);

MtObject* uGUIPopPawnPoint::MyDTI::newInstance() const {
    return new (16u) uGUIPopPawnPoint;
}

uGUIPopPawnPoint::uGUIPopPawnPoint() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mpInstNull = nullptr;
    mpGUISystemMsg = nullptr;
    mpButtonCtrl = nullptr;
    mpVCtrl = nullptr;
    mpHCtrl = nullptr;
    mpNumBoxCtrl = nullptr;
    memset(&mMain, 0, sizeof(mMain));
    memset(&mVariable, 0, sizeof(mVariable));
    
    mProc = PR_NONE;
    mPawnId = 0;
    mJobArray.fill(0);
    mJobId = 0;
    mPawnPointMax = 0;
    
    mSupportRateVec.setAutoDelete(true);
    
    for (u32 i = 0; i < EBR_BIT_MAX; i++) {
        memset(&mReference.mTblGuide[i], 0, sizeof(mReference.mTblGuide[i]));
    }
    
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(8, 1);
    
    setArcTag(rArchiveListArray::convTagId("uGUIPopPawnPoint"), 0, false);
}

uGUIPopPawnPoint::~uGUIPopPawnPoint() {
    if (mSupportRateVec.mLength != 0) {
        u32 v0_0 = mSupportRateVec.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSupportRateVec.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSupportRateVec.mpArray[i0_3];
                v1_0 = mSupportRateVec.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSupportRateVec.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSupportRateVec.mpArray));
    }
    mSupportRateVec.mpArray = nullptr;
    mSupportRateVec.mBufsiz = 0;
    mSupportRateVec.mLength = 0;
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIPopPawnPoint::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PAWN_POINT_GUI"), 129u, 1435226490l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_PAWN_POINT_GMD", 0u);
}

__attribute__((weak)) void uGUIPopPawnPoint::setup() {
    DDON_STUB("uGUIPopPawnPoint::setup")
    /* stub */
}

u32 uGUIPopPawnPoint::evCtrlStart(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos == 1) {
            setInputEvent(68u);
        }
    }
    return 0;
}

u32 uGUIPopPawnPoint::evCtrlAdjustCursorH(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

u32 uGUIPopPawnPoint::evCtrlDecide(cControl::Message* msg) {
    const s32 vPos = mpVCtrl != nullptr ? mpVCtrl->getCurrentPos() : 0;
    const s32 hPos = mpHCtrl != nullptr ? mpHCtrl->getCurrentPos() : 0;
    if (vPos == 2) {
        if (hPos != 0) {
            if (msg != nullptr) {
                msg->changeSE = 5;
            }
            setInputEvent(69);
        } else {
            if (mUsePoint.mNow == 0) {
                return 0;
            }
            setInputEvent(67);
        }
    } else if (vPos != 1) {
        setInputEvent(67);
    }
    return 0;
}

u32 uGUIPopPawnPoint::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIPopPawnPoint::evCtrlAdjustCursorV(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

__attribute__((weak)) u32 uGUIPopPawnPoint::evCtrlMouse(cControl::Message* msg) {
    DDON_STUB("uGUIPopPawnPoint::evCtrlMouse")
    return {};
}

u32 uGUIPopPawnPoint::evCtrlNumBoxL(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mProc == PR_EDIT) {
            if (mpVCtrl->mCurrentPos == 1) {
                setInputEvent(72u);
            }
        }
    }
    return 0;
}

u32 uGUIPopPawnPoint::evCtrlNumBoxR(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mProc == PR_EDIT) {
            if (mpVCtrl->mCurrentPos == 1) {
                setInputEvent(73u);
            }
        }
    }
    return 0;
}

void uGUIPopPawnPoint::updateExit() {
    end();
}

__attribute__((weak)) void uGUIPopPawnPoint::updateInit() {
    DDON_STUB("uGUIPopPawnPoint::updateInit")
    /* stub */
}

void uGUIPopPawnPoint::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->kill();
    mpGUISystemMsg = nullptr;
}

void uGUIPopPawnPoint::updatePtr() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg->isEnable()) {
        return;
    }
    mpGUISystemMsg = nullptr;
}

void uGUIPopPawnPoint::adjustCursor() {
    u32 dispBit = 0;
    const s32 vPos = (mpVCtrl != nullptr) ? mpVCtrl->getCurrentPos() : 0;
    const s32 hPos = (mpHCtrl != nullptr) ? mpHCtrl->getCurrentPos() : 0;
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    switch (mProc) {
    case PR_NONE:
    case PR_INIT:
    case PR_EDIT:
    case PR_EDIT_JOB:
        switch (vPos) {
        case 0:
            mReference.mPulldown.setFocus(true);
            break;
        case 1: {
            s32 index = 1;
            mReference.mNumBox[index].setFocus(true);
            dispBit |= EBR_INP_NUM;
            break;
        }
        case 2:
            if (hPos <= 1) {
                mReference.mBtn[hPos].setFocus(true);
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    mReference.mBtnGuide.setDispBit(dispBit);
}

bool uGUIPopPawnPoint::setupPulldownJob() {
    u32 array_index = 0;
    cPawnListVec& myPawnList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList;
    for (u32 i = 0; i < myPawnList.length(); i++) {
        const cPawnListParam* pPawnParam = myPawnList[i];
        if (pPawnParam != nullptr && pPawnParam->m_nPawnId == mPawnId) {
            if (pPawnParam->mpMyCacheData != nullptr) {
                const MtTypedArray<CDataCharacterJobData>& job_list = pPawnParam->mpMyCacheData->PawnInfo().m_CharacterJobDataList;
                for (s32 j = 0; j < cGUIUtility::GetValidJobNum(); j++) {
                    const nGUIExt::JobParam* pJobParam = cGUIUtility::GetJobParam(j);
                    if (pJobParam != nullptr) {
                        for (u32 k = 0; k < job_list.length(); k++) {
                            const CCharacterJobData* pJobData = job_list[k];
                            if (pJobData != nullptr && pJobData->m_ucJob == pJobParam->mJobId) {
                                mJobArray[array_index++] = pJobData->m_ucJob;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (array_index == 0) {
        return false;
    }
    mReference.mPulldown.setVisibleSize(array_index);
    mReference.mPulldown.deleteMsgList();
    u32 job_index = 0;
    for (u32 i = 0; i < array_index; i++) {
        mReference.mPulldown.addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mJobArray[i]), "");
        if (mJobArray[i] == mJobId) {
            job_index = i;
        }
    }
    mReference.mPulldown.setIdx(job_index);
    const u32 index = mReference.mPulldown.getIdx();
    if (index < 10 && mJobArray[index] != 0) {
        mReference.mJobIcon.set(mJobArray[index]);
    }
    return true;
}

void uGUIPopPawnPoint::setupRateData() {
    nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES* pRate = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSupportPointRatePacket();
    if (pRate != nullptr) {
        mSupportRateVec.setAutoDelete(true);
        mSupportRateVec.deleteAll(true);
        MtTypedArray<CDataSupportRate>& list = pRate->m_SupportRate;
        for (u32 i = 0; i < list.length(); i++) {
            mSupportRateVec.add(new (16u) CDataSupportRate(list[i]->m_ucStatusType, list[i]->m_unRate));
        }
    }
    u32 rateSize = mSupportRateVec.length();
    if (rateSize != 0) {
        for (u32 i = 0; i < rateSize; i++) {
            if (mSupportRateVec[i]->m_ucStatusType == 1) {
                mCalcSetPoint[1].mRate.mNow = mSupportRateVec[i]->m_unRate;
            }
        }
    }
}

__attribute__((weak)) void uGUIPopPawnPoint::resetEdit() {
    DDON_STUB("uGUIPopPawnPoint::resetEdit")
    /* stub */
}

void uGUIPopPawnPoint::updateWait() {
    mReference.mPulldown.update();
    mReference.mBtnGuide.update();
    updatePoint();
    updatePointDisp();
    switch (mProc) {
    case PR_INIT:
        setProc(PR_EDIT);
        break;
    case PR_EDIT:
        for (u32 i = 0; i < 2; ++i) {
            mReference.mBtn[i].update();
        }
        updateNumBox();
        break;
    case PR_EDIT_JOB:
        updatePulldown();
        updateNumBox();
        break;
    case PR_EDIT_JOBPOINT:
        updateNumBox();
        break;
    default:
        break;
    }
}

void uGUIPopPawnPoint::updatePointDisp() {
    MtStringEx<256> str;
    if (checkAdjustPointSet(mRemainPoint)) {
        str.format("%d", mRemainPoint.mNow);
        setObjectMessage(mMain.obj_msg_point_m_num, str, 0, false);
    }
    for (u32 i = 1; i < 2; ++i) {
        if (checkAdjustPointSet(mCalcSetPoint[i].mRate)) {
            setObjectMessage(mMain.obj_msg_list_m_ratio[i], getGMDMsgValNum(3, 0, mCalcSetPoint[i].mRate.mNow, -1, -1), 0, false);
        }
        mCalcSetPoint[i].mPoint.mNow = mCalcSetPoint[i].mRate.mNow * mReference.mNumBox[i].getCurrentNum();
        if (checkAdjustPointSet(mCalcSetPoint[i].mPoint)) {
            str.format("%d", mCalcSetPoint[i].mPoint.mNow);
            setObjectMessage(mMain.obj_msg_list_m_num[i], str, 0, false);
        }
    }
}

void uGUIPopPawnPoint::moveInput() {
    if (mProc != PR_EDIT) {
        if (mProc == PR_EDIT_JOB) {
            mReference.mPulldown.execute();
            mReference.mNumBox[1].moveInput();
        } else {
            if (mProc == PR_EDIT_JOBPOINT) {
                mReference.mNumBox[1].moveInput();
                if (mpButtonCtrl != nullptr) {
                    mpButtonCtrl->execute();
                }
            }
        }
    } else {
        if (mpNumBoxCtrl != nullptr) {
            mpNumBoxCtrl->execute();
        }
        mReference.mPulldown.execute();
        mReference.mNumBox[1].moveInput();
        if (mpHCtrl != nullptr) {
            mpHCtrl->execute();
        }
        if (mpVCtrl != nullptr) {
            mpVCtrl->execute();
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->execute();
        }
    }
}

__attribute__((weak)) void uGUIPopPawnPoint::moveEvent() {
    DDON_STUB("uGUIPopPawnPoint::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIPopPawnPoint::evStart() {
    DDON_STUB("uGUIPopPawnPoint::evStart")
    /* stub */
}

void uGUIPopPawnPoint::settingSupportPointUseInfo() {
    if (mSupportRateVec.mLength != 0) {
        UseSupportPointVec * pVec = &sMenu::getInstance()->mMenuPawnPoint.mUseSupportPointVec;
        pVec->deleteAll(true);
        CDataUseSupportPoint * pData = new (16u) CDataUseSupportPoint();
        if (pData != nullptr) {
            for (u32 i = 0; i < mSupportRateVec.mLength; i++) {
                pData->m_ucStatusType = mSupportRateVec[i]->m_ucStatusType;
                pData->m_ucCharType = 2;
                pData->m_ucJobType = mJobArray[mReference.mPulldown.getIdx()];
                pData->m_unUsePoint = mCalcSetPoint[mSupportRateVec[i]->m_ucStatusType].mPoint.mNow;
                pData->m_unCharID = mPawnId;
                pVec->add(pData);
            }
        }
    }
}

u32 uGUIPopPawnPoint::getConfirmationMessage(MT_STR in_str, u32* analyze) {
    u32 analyzeNum = 0;
    MtStringEx<512> str("");
    MtStringEx<128> str2("");
    str.format(getGMDMsg(5, 0));
    str2.format(getGMDMsg(6, 0));
    analyze[analyzeNum++] = mUsePoint.mNow;
    str.concat(str2.ptr());
    for (u32 i = 0; i < mSupportRateVec.length(); i++) {
        if (mCalcSetPoint[mSupportRateVec[i]->m_ucStatusType].mPoint.mNow != 0) {
            MtStringEx<256> strAdd("");
            if (mSupportRateVec[i]->m_ucStatusType == 1) {
                strAdd.format(getGMDMsg(7, 0));
                analyze[analyzeNum++] = mReference.mNumBox[1].getNum();
                str.concat(strAdd.ptr());
            }
        }
    }
    strcpy(in_str, str.ptr());
    return analyzeNum;
}

u32 uGUIPopPawnPoint::getResultMessage(MT_STR in_str, u32* analyze) {
    u32 analyzeNum = 0;
    MtStringEx<512> str("");
    str.format(getGMDMsg(8, 0));
    const nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES* pUse = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSupportPointUsePacket();
    if (pUse != nullptr) {
        const MtTypedArray<CDataUseSupportPointRes>& useVec = pUse->m_UsePoint;
        for (u32 i = 0; i < useVec.length(); i++) {
            MtStringEx<256> strAdd("");
            if (mSupportRateVec[i]->m_ucStatusType == 1) {
                strAdd.format(getGMDMsg(9, 0));
                analyze[analyzeNum++] = useVec[i]->m_unAdjustPoint;
                str.concat(strAdd.ptr());
            }
        }
    }
    strcpy(in_str, str.ptr());
    return analyzeNum;
}

const MtDTI& uGUIPopPawnPoint::getDTI() const {
    return uGUIPopPawnPoint::DTI;
}

