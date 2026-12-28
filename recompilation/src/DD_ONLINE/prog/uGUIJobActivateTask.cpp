// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIJobActivateTask.h"
#include "Protocol/PacketData/JobMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIJobExam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobExam::MyDTI uGUIJobExam::DTI("uGUIJobExam", &::uGUIBase::DTI, 2928ul, 0u, 0u);

MtObject* uGUIJobExam::MyDTI::newInstance() const {
    return new (16u) uGUIJobExam(1u);
}

void* uGUIJobExam::operator new(size_t sz, u32 align) {
    return uGUIJobExam::getAllocator()->memAlloc(sz, align, uGUIJobExam::DTI.getID());
}

void uGUIJobExam::cTaskData::updateDisp(uGUIJobExam* pOwner) {
    MtStringEx<32> Progress;
    MtStringEx<32> Complate;
    MtStringEx<128> Exp;
    Progress.format("%d", mProgressNum);
    Complate.format("%d", mComplateNum);
    switch (mConditionType) {
    default: {
        MtStringEx<64> Enemy;
        Enemy = static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyNameFromGroupId(mTargetID);
        Exp = getGMDJobMasMessage(4);
        pOwner->setMsgAnalyzerWork(0, static_cast<s32>(mTargetRank));
        pOwner->setMsgAnalyzerWork(1, Enemy.ptr());
        break;
    }
    case 5: {
        const u32 lv = mTargetRank != 0 ? mTargetRank : 1;
        Exp.format("%s%d%s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), lv, getGMDJobMasMessage(17));
        break;
    }
    case 2: {
        MtString ItemName;
        cGUIUtility::makeItemName(ItemName, mTargetID, 0);
        Exp.format("%s%s", ItemName.ptr(), getGMDJobMasMessage(5));
        break;
    }
    }
    pOwner->setObjectMessage(pOwner->getObjectFromId(mpInstFixTaskCheck, 4), Exp.ptr(), 0, false);
    pOwner->setObjectMessage(pOwner->getObjectFromId(mpInstFixTaskCheck, 5), getGMDJobMasMessage(3), 0, false);
    pOwner->setObjectMessage(pOwner->getObjectFromId(mpInstFixTaskCheck, 6), Progress.ptr(), 0, false);
    pOwner->setObjectMessage(pOwner->getObjectFromId(mpInstFixTaskCheck, 7), Complate.ptr(), 0, false);
}

void uGUIJobExam::cDispData::updateDisp() {
    for (u32 i = 0; i < 3; i++) {
        mTaskData[i].updateDisp(mpOwner);
        mTaskData[i].setExecuteFlag(true);
        mTaskData[i].setDispFlag(true);
    }
    for (u32 i = mTaskNum; i < 3; i++) {
        mTaskData[i].setExecuteFlag(false);
        mTaskData[i].setDispFlag(false);
    }
}

void uGUIJobExam::loop() {
    (&mDecideButton)->update();
    if (mResult != RESULT_NONE) {
        return;
    }
    if (mRoNo != 0) {
        mpButton->execute();
    } else {
        if (mComSuccessBit == 0) {
            mDispData.updateDisp();
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            mRoNo = 1;
        }
    }
}

u32 uGUIJobExam::evCtrlDecide(cControl::Message* msg) {
    end();
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    return 1;
}

void uGUIJobExam::createCtrl() {
    deleteControl(mpButton);
    mpButton = createControl<cControl>(1, nullptr, 1);
    mpButton->setMessageEvent<uGUIJobExam>(&uGUIJobExam::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mpButton->setMessageEvent<uGUIJobExam>(&uGUIJobExam::evCtrlDecide, nGUIExt::TRG_CANCEL, nullptr);
    mpButton->setMessageEvent<uGUIJobExam>(&uGUIJobExam::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    mpButton->setFocus(true);
    mpButton->setTrgLoop(true);
    mpButton->setUsePresetSE(true);
}

void uGUIJobExam::createDisplay() {
    mDispData.mpOwner = this;
    mDispData.mTaskData[0].mpOwner = this;
    mDispData.mTaskData[1].mpOwner = this;
    mDispData.mTaskData[2].mpOwner = this;
    mJobIcon.setup(static_cast<uGUIBase*>(this), getInstance(32u, false));
    mJobIcon.set(mJobId);
    cGUIObject* t0 = getObjectFromId(63u, 7u);
    setObjectMessage(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mJobId), 0u, false);
    cGUIInstance* t1 = getInstance(170u, false);
    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getJobMasMessageRes(), 14u);
    mDecideButton.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), t1, t2, -1.0f);
    mDecideButton.uGUIBase::cReferenceUIButton::setFocus(true);
    cControl* t3 = mpButton;
    if (t3 != nullptr) {
        cGUIInstAnimation* t4 = mDecideButton.mpInstance;
        t3->addMouseTouchListLight(static_cast<cGUIInstance*>(t4), static_cast<cGUIObject*>((&mDecideButton)->getMouseOverObject()), 0, -1);
        cGUIInstAnimation* pInstAnimOrg = static_cast<cGUIInstAnimation*>(getInstance(56u, false));
        mDispData.mTaskData[0].mpInstFixTaskCheck = pInstAnimOrg;
        cGUIInstAnimation* pInstAnimDup = static_cast<cGUIInstAnimation*>(duplicateInstance(static_cast<cGUIInstance*>(pInstAnimOrg)));
        mDispData.mTaskData[1].mpInstFixTaskCheck = pInstAnimDup;
        mDispData.mTaskData[2].mpInstFixTaskCheck = static_cast<cGUIInstAnimation*>(duplicateInstance(static_cast<cGUIInstance*>(pInstAnimOrg)));
    } else {
        cGUIInstAnimation* pInstAnimOrg = static_cast<cGUIInstAnimation*>(getInstance(56u, false));
        mDispData.mTaskData[0].mpInstFixTaskCheck = pInstAnimOrg;
        cGUIInstAnimation* pInstAnimDup = static_cast<cGUIInstAnimation*>(duplicateInstance(static_cast<cGUIInstance*>(pInstAnimOrg)));
        mDispData.mTaskData[1].mpInstFixTaskCheck = pInstAnimDup;
        mDispData.mTaskData[2].mpInstFixTaskCheck = static_cast<cGUIInstAnimation*>(duplicateInstance(static_cast<cGUIInstance*>(pInstAnimOrg)));
    }
}

void uGUIJobExam::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    createCtrl();
    createDisplay();
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getJobMasMessageRes(), 19u);
    MT_CTSTR t1 = cGUIUtility::GetJobInfoMsg(mpGMDJobInfo, mJobId);
    setObjectMessage(getObjectFromId(55u, 2u), t0, 0u, false);
    setObjectMessage(getObjectFromId(67u, 2u), t1, 0u, false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobExam::loop);
    mBaseF = mBaseF | 16u;
    setInstNull(static_cast<cGUIInstNull*>(getInstance(2u, false)), true);
    if (mJobId != 0) {
        mRoNo = 0;
        mComSuccessBit = mComSuccessBit | 1u;
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIJobExam::requestGetJobMasOrderProg);
            mServerCommandStatusRsv = 375;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIJobExam::callbackGetJobMasOrderProg);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIJobExam::requestGetJobMasOrderProg);
            mServerCommandStatus = 375;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIJobExam::callbackGetJobMasOrderProg);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
    sQuestManagerExt::getInstance()->notifyOpenJobMaster();
}

bool uGUIJobExam::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOBEXAM_GUI"), 129u, 1436431672l))) == nullptr)) {
        return false;
    }
    if ((mpGMDJobInfo == nullptr) && ((mpGMDJobInfo = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_INFO_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGMDJobMas == nullptr) && ((mpGMDJobMas = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JMASTER_HB_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIJobExam::kill() {
    this->uGUIBase::kill();
}

uGUIJobExam::uGUIJobExam(u32 JobId) : uGUIBase(1u, false) {
    mRoNo = R_NO_COM_WAIT;
    mpGUIRes = nullptr;
    mpGMDJobInfo = nullptr;
    mpGMDJobMas = nullptr;
    mpButton = nullptr;
    mJobId = JobId;
    mComSuccessBit = 0u;
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIJobExam"), 0u, false);
}

uGUIJobExam::~uGUIJobExam() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDJobInfo != nullptr) {
        mpGMDJobInfo->release();
        mpGMDJobInfo = nullptr;
    }
    if (mpGMDJobMas == nullptr) {
        return;
    }
    mpGMDJobMas->release();
    mpGMDJobMas = nullptr;
}

bool uGUIJobExam::requestGetJobMasOrderProg() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getJobMasterOrderProgress(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 2768))) {
        mComSuccessBit = mComSuccessBit & 0xFFFFFFFEu;
        return false;
    } else {
        return true;
    }
}

void uGUIJobExam::callbackGetJobMasOrderProg() {
    mComSuccessBit = mComSuccessBit & 0xFFFFFFFEu;
}

void uGUIJobExam::getPacketData(nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES* pPacket) {
    if ((mComSuccessBit & 1u) == 0) {
        return;
    }
    const ActiveJobOrderVec& list = pPacket->m_ActiveJobOrderList;
    CDataActiveJobOrder* pList = nullptr;
    for (u32 i = 0; i < list.length(); i++) {
        pList = list[i];
        if (pList != nullptr && pList->m_ucReleaseType == 3 && pList->m_unReleaseID == pPacket->m_ucJobID) {
            mDispData.setJobOrderProgData(pList);
            return;
        }
    }
    activateJobOrder();
}

bool uGUIJobExam::requestActivateJobOrder() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getActivateJobOrder(static_cast<unsigned char>(mJobId), static_cast<u8>(3), mJobId, static_cast<u8>(0))) {
        mComSuccessBit = mComSuccessBit & 0xFFFFFFFDu;
        return false;
    } else {
        return true;
    }
}

void uGUIJobExam::callbackActivateJobOrder() {
    mComSuccessBit = mComSuccessBit & 0xFFFFFFFDu;
}

void uGUIJobExam::getPacketData(nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES* pPacket) {
    if ((mComSuccessBit & 2u) == 0) {
        return;
    }
    if (pPacket->m_nResult != 0) {
        return;
    }
    mRoNo = 0;
    mComSuccessBit = mComSuccessBit | 1u;
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIJobExam::requestGetJobMasOrderProg);
        mServerCommandStatusRsv = 375;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIJobExam::callbackGetJobMasOrderProg);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIJobExam::requestGetJobMasOrderProg);
        mServerCommandStatus = 375;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIJobExam::callbackGetJobMasOrderProg);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

const MtDTI& uGUIJobExam::getDTI() const {
    return uGUIJobExam::DTI;
}

