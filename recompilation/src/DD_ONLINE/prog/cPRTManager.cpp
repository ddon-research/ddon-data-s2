// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cPRTManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cArea.h"
#include "cNetBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cOmControl.h"
#include "cQuestFunctionManagerBAse.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cPRTManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPRTManager::MyDTI cPRTManager::DTI("cPRTManager", &::cQuestFunctionManagerBase::DTI, 2080ul, 0u, 0u);

MtObject* cPRTManager::MyDTI::newInstance() const {
    return new (16u) cPRTManager;
}

void* cPRTManager::operator new(size_t sz, u32 align) {
    return cPRTManager::getAllocator()->memAlloc(sz, align, cPRTManager::DTI.getID());
}

cPRTManager::cPRTManager() {
    reset();
}

void cPRTManager::reset() {
    mSendPRTNum = 0;
    mPRTStatus = PRT_ST_IDLE;
    mReqBootPRTUniqueId = 0xFFFFFFFF;
    mBootPRTUniqueId = 0xFFFFFFFF;
    mReadyStatus = STATUS_NO_READY;
    mIsReady = false;
    mIsReadyOK = false;
    resetReadyBitAll();
    for (u32 i = 0; i < PRT_MAX; i++) {
        mPRTWork[i].status = PRT_ST_IDLE;
        mPRTWork[i].mySet = false;
        mPRTWork[i].uniqueId = 0xFFFFFFFF;
        mPRTWork[i].data.blockNo = 0xFF;
        mPRTWork[i].data.processNo = 0xFF;
        mPRTWork[i].data.stageNo = 0xFFFF;
        mPRTWork[i].data.questNo = 0xFFFF;
        mPRTWork[i].data.pos = MtVector3::Zero;
        mPRTWork[i].data.scale = 1.0f;
    }
    mAdvanceFlag = false;
    mReqAdvanceFlag = false;
    mReqCancel = false;
    mReqFinalAnswer = false;
    mFinalAnswer = false;
    resetAdvancePRT();
    mIsReturnSession = true;
}

cPRTManager::~cPRTManager() {
}

void cPRTManager::resetAdvancePRT() {
    mAdvancePRTOMType = 0;
    mAdvancePRT.blockNo = 0xFF;
    mAdvancePRT.processNo = 0xFF;
    mAdvancePRT.stageNo = 0xFFFF;
    mAdvancePRT.questNo = 0xFFFF;
    mAdvancePRT.pos.x = MtVector3::Zero.x;
    mAdvancePRT.pos.y = MtVector3::Zero.y;
    mAdvancePRT.pos.z = MtVector3::Zero.z;
    mAdvancePRT.pos.pad_ = 0.0f;
    mAdvancePRT.scale = 1.0f;
}

void cPRTManager::move() {
    if (!sGame::getInstance()->isParty()) {
        releaseWithoutMySetPRT();
    }
    updatePRT();
}

void cPRTManager::releaseWithoutMySetPRT() {
    for (u32 i = 0; i < PRT_MAX; i++) {
        if (mPRTWork[i].status != STATUS_NO_READY) {
            if (mPRTWork[i].mySet) {
                releasePRT(&mPRTWork[i].data, STATUS_READY_OK_ALL);
            } else {
                releasePRT(&mPRTWork[i].data, STATUS_NO_READY);
            }
        }
    }
}

__attribute__((weak)) void cPRTManager::updatePRT() {
    DDON_STUB("cPRTManager::updatePRT")
    /* stub */
}

void cPRTManager::release() {
    reset();
}

void cPRTManager::resetReadyBit(u32 index) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->clrNotifySync(mReadyBit, static_cast<s32>(index));
}

void cPRTManager::resetReadyOKBit(u32 index) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->clrNotifySync(mReadyOKBit, static_cast<s32>(index));
}

void cPRTManager::setReturnSession(bool isReturnSession, bool reqServer) {
    mIsReturnSession = isReturnSession;
    if (!reqServer) {
        return;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setReturnSessionForPRT(isReturnSession);
}

void cPRTManager::setReadyBit(u32 index) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mReadyBit, static_cast<s32>(index));
}

u32 cPRTManager::checkReady() {
    u32 result = STATUS_NO_READY;
    if (mBootPRTUniqueId != 0xFFFFFFFF) {
        s32 ready = 0;
        s32 readyOK = 0;
        for (u32 i = 0; i < 8; i++) {
            if (sGame::getInstance()->isParty(i) && !sGame::getInstance()->isPawn(i)) {
                if (checkReadyBit(i)) {
                    ready++;
                }
                if (checkReadyOKBit(i)) {
                    readyOK++;
                }
            }
        }
        if (ready != 0) {
            result = STATUS_READY;
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyInviteJoinMemberNum() == 0) {
                                if (ready == sGame::getInstance()->getPlayerMemberNum(true)) {
                    result = readyOK == sGame::getInstance()->getPlayerMemberNum(true) ? STATUS_READY_OK_ALL : STATUS_READY_ALL;
                }
            }
        }
    }
    return result;
}

void cPRTManager::setReadyOKBit(u32 index) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mReadyOKBit, static_cast<s32>(index));
}

void cPRTManager::releasePRT(const cPRTManager::PRTData* pData, u8 status) {
    PRTWork* pWork;
    if (pData == nullptr) {
        pWork = searchPRTWork(mAdvancePRT.stageNo, mAdvancePRT.questNo, mAdvancePRT.blockNo, mAdvancePRT.processNo);
    } else {
        pWork = searchPRTWork(pData->stageNo, pData->questNo, pData->blockNo, pData->processNo);
    }
    if (pWork != nullptr) {
        if (mBootPRTUniqueId == pWork->uniqueId) {
            mBootPRTUniqueId = 0xFFFFFFFF;
            resetReady();
        }
        if (pWork->data.stageNo == sGame::getInstance()->getStageNo()) {
            cOmControl* pOmCtl = sOmManager::getInstance()->getOmCtrl(pWork->uniqueId);
            if (pOmCtl != nullptr) {
                sOmManager::getInstance()->releaseOmCtrl(pOmCtl);
            }
        }
        pWork->status = status;
    }
}

bool cPRTManager::requestPRT(const cPRTManager::PRTData& data, bool isMySet) {
    PRTWork* pPRT = searchPRTWork(data.stageNo, data.questNo, data.blockNo, data.processNo);
    if (pPRT != nullptr) {
        if (pPRT->status == PRT_ST_STOP) {
            pPRT->status = PRT_ST_MOVE;
        }
        if (isMySet) {
            pPRT->mySet = true;
        }
        return false;
    }
    pPRT = searchPRTWork(0xFFFF, 0xFFFF, 0xFF, 0xFF);
    if (pPRT == nullptr) {
        return false;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestProcess(data.questNo, data.blockNo, data.stageNo, data.processNo);
    pPRT->status = PRT_ST_REQUEST;
    pPRT->uniqueId = uniqueId;
    pPRT->data.stageNo = data.stageNo;
    pPRT->data.questNo = data.questNo;
    pPRT->data.processNo = data.processNo;
    pPRT->data.blockNo = data.blockNo;
    pPRT->data.pos = data.pos;
    pPRT->data.scale = data.scale;
    pPRT->mySet = isMySet;
    return true;
}

const cPRTManager::PRTData* cPRTManager::getPRTData(u8 index) const {
    return &mPRTWork[index].data;
}

bool cPRTManager::isBootPRT() const {
    return mBootPRTUniqueId != 0xFFFFFFFFu;
}

u8 cPRTManager::getSendPRT(u8 index) const {
    return mSendPRT[index];
}

void cPRTManager::entryParty(u32 index) {
    resetReadyBit(index);
    resetReadyOKBit(index);
    if (sGame::getInstance()->isPawn(index)) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
        sendRequestPRTAll(index);
    } else if (index == static_cast<u32>(sGame::getInstance()->getSelfMemberIndex())) {
        releaseWithoutMySetPRT();
    }
    if (mBootPRTUniqueId != 0xFFFFFFFF) {
        nNetBase::cNetBase* pNetRpc = sGame::getInstance()->getNetBase();
        pNetRpc->sendNetGameEasy(nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_PRT_INFO, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyMemberCharacterId(index, false));
    }
}

void cPRTManager::leaveParty(u32 index) {
    if (index != static_cast<unsigned int>(sGame::getInstance()->getSelfMemberIndex())) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->clrNotifySync(mReadyBit, static_cast<s32>(index));
        static_cast<sNetworkExt*>(sNetwork::getInstance())->clrNotifySync(mReadyOKBit, static_cast<s32>(index));
    }
}

void cPRTManager::createProperty(MtPropertyList& s) {
    this->cQuestFunctionManagerBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPRTStatus", &mPRTStatus, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBootPRTUniqueId", &mBootPRTUniqueId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReadyBit", &mReadyBit, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReadyOKBit", &mReadyOKBit, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReadyStatus", &mReadyStatus, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReady", &mIsReady, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReadyOK", &mIsReadyOK, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFinalAnswer", &mFinalAnswer, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAdvanceFlag", &mAdvanceFlag, 1u, 0u);
}

void cPRTManager::sendMySetPRTAll() {
    for (u32 i = 0; i < PRT_MAX; i++) {
        if (mPRTWork[i].status == PRT_ST_STOP) {
            if (mPRTWork[i].mySet) {
                mPRTWork[i].status = PRT_ST_MOVE;
            }
        }
    }
    sendRequestPRTAll(-1);
}

void cPRTManager::clearPRTInfo() {
    mReqBootPRTUniqueId = 0xFFFFFFFF;
    mBootPRTUniqueId = 0xFFFFFFFF;
    mReadyStatus = 0;
    mIsReady = false;
    mIsReadyOK = false;
    static_cast<sNetworkExt*>(sNetwork::mpInstance)->clrNotifySyncAll(mReadyBit);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->clrNotifySyncAll(mReadyOKBit);
    mAdvanceFlag = false;
    mAdvancePRTOMType = 0;
    mReqCancel = false;
    mReqFinalAnswer = false;
    mFinalAnswer = false;
    mReqAdvanceFlag = false;
    mAdvancePRT.blockNo = 0xFF;
    mAdvancePRT.processNo = 0xFF;
    mAdvancePRT.stageNo = 0xFFFF;
    mAdvancePRT.questNo = 0xFFFF;
    mAdvancePRT.pos.x = MtVector3::Zero.x;
    mAdvancePRT.pos.y = MtVector3::Zero.y;
    mAdvancePRT.pos.z = MtVector3::Zero.z;
    mAdvancePRT.pos.pad_ = 0.0f;
    mAdvancePRT.scale = 1.0f;
}

const MtDTI& cPRTManager::getDTI() const {
    return cPRTManager::DTI;
}

