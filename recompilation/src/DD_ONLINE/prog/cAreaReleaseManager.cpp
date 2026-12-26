// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cAreaReleaseManager.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/UserSession/S2C.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cNetGameServer.h"
#include "cQuestFunctionManagerBAse.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAreaReleaseManager::getDTI() const {
    return cAreaReleaseManager::DTI;
}

void* cAreaReleaseManager::operator new(size_t sz, u32 align) {
    return cAreaReleaseManager::getAllocator()->memAlloc(sz, align, cAreaReleaseManager::DTI.getID());
}

bool cAreaReleaseManager::isAreaRelease(u16 id) const {
    if (mAreaReleaseInfo.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mAreaReleaseInfo.mpArray[i]) + 8)) == id) {
                return true;
            }
            i += 1u;
        } while (i < mAreaReleaseInfo.mLength);
    }
    return false;
}

void cAreaReleaseManager::setAreaRelease(u16 id) {
    cAreaReleaseInfo* pParam = new (16) cAreaReleaseInfo();
    pParam->mId = id;
    mAreaReleaseInfo.add(pParam);
}

void cAreaReleaseManager::setAreaReleaseByRankUp(u16 id) {
    cAreaReleaseInfo* pParam = new (16u) cAreaReleaseInfo;
    pParam->mId = id;
    mAreaReleaseInfoByRankUp.add(pParam);
    mIsRequested = true;
}

u16 cAreaReleaseManager::getAreaReleaseByRankUp(u32 index) const {
    return static_cast<cAreaReleaseInfo*>(mAreaReleaseInfoByRankUp.mpArray[index])->mId;
}

__attribute__((weak)) bool cAreaReleaseManager::reqGetAreaReleaseInfo() {
    DDON_STUB("cAreaReleaseManager::reqGetAreaReleaseInfo")
    return {};
}

bool cAreaReleaseManager::getAreaReleaseInfo() {
    switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_LEADER_AREA_RELEASE_LIST)) {
    case sNetworkExt::NET_STAT_SUCCESS: {
        nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderAreaReleaseListPacket();
        for (u32 i = 0; i < pPacket->m_ReleaseAreaInfoSetList.length(); i++) {
            for (u32 j = 0; j < pPacket->m_ReleaseAreaInfoSetList.at(i)->m_ReleaseList.length(); j++) {
                setAreaRelease(pPacket->m_ReleaseAreaInfoSetList.at(i)->m_ReleaseList.at(j)->m_unvalue);
            }
        }
        if (mResetStageNo != sGame::getInstance()->getStageNo()) {
            mIsRequested = true;
        }
        return true;
    }
    case sNetworkExt::NET_STAT_ERROR:
        return true;
    default:
        break;
    }
    return false;
}

void cAreaReleaseManager::resetAreaRelease() {
    if (mAreaReleaseInfo.mLength != 0) {
        u32 v0_0 = mAreaReleaseInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAreaReleaseInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAreaReleaseInfo.mpArray[i0_3];
                v1_0 = mAreaReleaseInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAreaReleaseInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAreaReleaseInfo.mpArray));
    }
    mAreaReleaseInfo.mpArray = nullptr;
    mAreaReleaseInfo.mBufsiz = 0;
    mAreaReleaseInfo.mLength = 0;
}

void cAreaReleaseManager::resetAreaReleaseByRankUp() {
    if (mAreaReleaseInfoByRankUp.mLength != 0) {
        u32 v0_0 = mAreaReleaseInfoByRankUp.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAreaReleaseInfoByRankUp.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAreaReleaseInfoByRankUp.mpArray[i0_3];
                v1_0 = mAreaReleaseInfoByRankUp.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAreaReleaseInfoByRankUp.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAreaReleaseInfoByRankUp.mpArray));
    }
    mAreaReleaseInfoByRankUp.mpArray = nullptr;
    mAreaReleaseInfoByRankUp.mBufsiz = 0;
    mAreaReleaseInfoByRankUp.mLength = 0;
}

void cAreaReleaseManager::resetReleaseInfoRequest() {
    mIsRequested = false;
    mResetStageNo = sGame::getInstance()->getStageNo();
}

void cAreaReleaseManager::disableReleaseInfoRequest() {
    mIsRequested = true;
}

void cAreaReleaseManager::callbackInstanceAreaReset() {
    for (u32 i = 0; i < 8; ++i) {
        mResetStageNoPt[i] = -1;
        cContextInstance* pInst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pInst != nullptr) {
            mResetStageNoPt[i] = cContextInterface::getStageNo(pInst, nullptr);
        }
    }
    mIsRequested = false;
    mResetStageNo = sGame::getInstance()->getStageNo();
}

bool cAreaReleaseManager::isEnableSendMsg() {
    u32 i = 0;
    do {
        sContextManager* t0 = sContextManager::getInstance();
        cContextInstance* pInst = t0->getContextPartyPlayerIndex(i, true);
        if (pInst != nullptr) {
            int t2 = mResetStageNoPt[i];
            s32 t3 = cContextInterface::getStageNo(pInst, static_cast<const cContextCharacter*>(nullptr));
            if (t2 != t3) {
                return false;
            }
        }
        i += 1u;
    } while (i <= 7u);
    return true;
}

cAreaReleaseManager::cAreaReleaseManager() {
    mAreaId = 0;
    mIsRequested = false;
    mResetStageNo = 0;
    mAreaReleaseInfo.mAutoDelete = true;
    mAreaReleaseInfoByRankUp.mAutoDelete = true;
    mResetStageNoPt[6] = -1;
    mResetStageNoPt[7] = -1;
    mResetStageNoPt[4] = -1;
    mResetStageNoPt[5] = -1;
    mResetStageNoPt[2] = -1;
    mResetStageNoPt[3] = -1;
    mResetStageNoPt[0] = -1;
    mResetStageNoPt[1] = -1;
}

cAreaReleaseManager::~cAreaReleaseManager() {
    if (mAreaReleaseInfo.mLength != 0) {
        u32 v0_0 = mAreaReleaseInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAreaReleaseInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAreaReleaseInfo.mpArray[i0_3];
                v1_0 = mAreaReleaseInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAreaReleaseInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAreaReleaseInfo.mpArray));
    }
    mAreaReleaseInfo.mpArray = nullptr;
    mAreaReleaseInfo.mBufsiz = 0;
    mAreaReleaseInfo.mLength = 0;
    if (mAreaReleaseInfoByRankUp.mLength != 0) {
        u32 v3_0 = mAreaReleaseInfoByRankUp.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mAreaReleaseInfoByRankUp.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mAreaReleaseInfoByRankUp.mpArray[i3_3];
                v4_0 = mAreaReleaseInfoByRankUp.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAreaReleaseInfoByRankUp.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAreaReleaseInfoByRankUp.mpArray));
    }
    mAreaReleaseInfoByRankUp.mpArray = nullptr;
    mAreaReleaseInfoByRankUp.mBufsiz = 0;
    mAreaReleaseInfoByRankUp.mLength = 0;
}

void cAreaReleaseManager::createProperty(MtPropertyList& s) {
}

inline cAreaReleaseManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAreaReleaseManager::MyDTI cAreaReleaseManager::DTI("cAreaReleaseManager", &::cQuestFunctionManagerBase::DTI, 120ul, 0u, 0u);

MtObject* cAreaReleaseManager::MyDTI::newInstance() const {
    return new (16u) cAreaReleaseManager;
}

const MtDTI& cAreaReleaseManager::cAreaReleaseInfo::getDTI() const {
    return cAreaReleaseManager::cAreaReleaseInfo::DTI;
}

inline cAreaReleaseManager::cAreaReleaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAreaReleaseManager::cAreaReleaseInfo::MyDTI cAreaReleaseManager::cAreaReleaseInfo::DTI("cAreaReleaseManager::cAreaReleaseInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cAreaReleaseManager::cAreaReleaseInfo::MyDTI::newInstance() const {
    return new (16u) cAreaReleaseManager::cAreaReleaseInfo;
}

template MtTypedArray<cAreaReleaseManager::cAreaReleaseInfo>::~MtTypedArray();

