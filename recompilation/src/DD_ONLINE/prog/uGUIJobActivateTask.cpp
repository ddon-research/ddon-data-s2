// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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

const MtDTI& uGUIJobExam::getDTI() const {
    return uGUIJobExam::DTI;
}

void* uGUIJobExam::operator new(size_t sz, u32 align) {
    return uGUIJobExam::getAllocator()->memAlloc(sz, align, uGUIJobExam::DTI.getID());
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

void uGUIJobExam::kill() {
    this->uGUIBase::kill();
}

__attribute__((weak)) void uGUIJobExam::getPacketData(nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES* pPacket) {
    DDON_STUB("uGUIJobExam::getPacketData")
    /* stub */
}

bool uGUIJobExam::requestGetJobMasOrderProg() {
    // Approximate from the ELF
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

u32 uGUIJobExam::evCtrlDecide(cControl::Message* msg) {
    end();
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    return 1;
}

__attribute__((weak)) void uGUIJobExam::createDisplay() {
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

__attribute__((weak)) void uGUIJobExam::createCtrl() {
    DDON_STUB("uGUIJobExam::createCtrl")
    /* stub */
}

void uGUIJobExam::loop() {
    // Approximate from the ELF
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

inline uGUIJobExam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobExam::MyDTI uGUIJobExam::DTI("uGUIJobExam", &::uGUIBase::DTI, 2928ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIJobExam::MyDTI::newInstance() const {
    DDON_STUB("uGUIJobExam::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void uGUIJobExam::cDispData::updateDisp() {
    DDON_STUB("uGUIJobExam::cDispData::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIJobExam::cTaskData::updateDisp(uGUIJobExam* pOwner) {
    DDON_STUB("uGUIJobExam::cTaskData::updateDisp")
    /* stub */
}

