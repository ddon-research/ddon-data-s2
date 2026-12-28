// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sReward.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sReward::MyDTI sReward::DTI("sReward", &::cSystem::DTI, 200ul, 0u, 0u);

sReward* sReward::mpInstance;

inline sReward::cAvailableReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sReward::cAvailableReward::MyDTI sReward::cAvailableReward::DTI("sReward::cAvailableReward", &::MtObject::DTI, 24ul, 0u, 0u);

inline sReward::cReleaseReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sReward::cReleaseReward::MyDTI sReward::cReleaseReward::DTI("sReward::cReleaseReward", &::MtObject::DTI, 16ul, 0u, 0u);

inline sReward::cReleaseRewardEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sReward::cReleaseRewardEdit::MyDTI sReward::cReleaseRewardEdit::DTI("sReward::cReleaseRewardEdit", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sReward::MyDTI::newInstance() const {
    return new (16u) sReward;
}

void* sReward::operator new(size_t sz, u32 align) {
    return sReward::getAllocator()->memAlloc(sz, align, sReward::DTI.getID());
}

MtObject* sReward::cAvailableReward::MyDTI::newInstance() const {
    return new (16u) sReward::cAvailableReward;
}

MtObject* sReward::cReleaseReward::MyDTI::newInstance() const {
    return new (16u) sReward::cReleaseReward;
}

MtObject* sReward::cReleaseRewardEdit::MyDTI::newInstance() const {
    return new (16u) sReward::cReleaseRewardEdit;
}

sReward::sReward() {
    setThreadSafe(true);
    mAvailableReward.setAutoDelete(true);
    mReleaseEmote.setAutoDelete(true);
    mReleaseTalk.setAutoDelete(true);
    mReleaseEdit.setAutoDelete(true);
    mReleaseAbility.setAutoDelete(true);
    reset();
    mpInstance = this;
}

sReward::~sReward() {
    mStatusReceiveReward = 3;
    mStatusAvailableList = 3;
    mStatusReleaseList = 3;
    mStatusAvailableAchieve = 3;
    mIsAvailableAchieve = false;
    if (mAvailableReward.mLength != 0) {
        u32 v0_0 = mAvailableReward.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAvailableReward.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAvailableReward.mpArray[i0_3];
                v1_0 = mAvailableReward.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAvailableReward.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAvailableReward.mpArray));
    }
    mAvailableReward.mpArray = nullptr;
    mAvailableReward.mBufsiz = 0;
    mAvailableReward.mLength = 0;
    if (mReleaseEmote.mLength != 0) {
        u32 v3_0 = mReleaseEmote.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mReleaseEmote.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mReleaseEmote.mpArray[i3_3];
                v4_0 = mReleaseEmote.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseEmote.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseEmote.mpArray));
    }
    mReleaseEmote.mpArray = nullptr;
    mReleaseEmote.mBufsiz = 0;
    mReleaseEmote.mLength = 0;
    if (mReleaseTalk.mLength != 0) {
        u32 v6_0 = mReleaseTalk.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mReleaseTalk.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mReleaseTalk.mpArray[i6_3];
                v7_0 = mReleaseTalk.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseTalk.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseTalk.mpArray));
    }
    mReleaseTalk.mpArray = nullptr;
    mReleaseTalk.mBufsiz = 0;
    mReleaseTalk.mLength = 0;
    if (mReleaseEdit.mLength != 0) {
        u32 v9_0 = mReleaseEdit.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mReleaseEdit.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mReleaseEdit.mpArray[i9_3];
                v10_0 = mReleaseEdit.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseEdit.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseEdit.mpArray));
    }
    mReleaseEdit.mpArray = nullptr;
    mReleaseEdit.mBufsiz = 0;
    mReleaseEdit.mLength = 0;
    if (mReleaseAbility.mLength != 0) {
        u32 v12_0 = mReleaseAbility.mLength;
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            if (mReleaseAbility.mpArray[i12_3] == nullptr) {
                v13_0 = v12_0;
            } else {
                delete mReleaseAbility.mpArray[i12_3];
                v13_0 = mReleaseAbility.mLength;
            }
            if ((i12_3 + 1u) < v13_0) {
                v12_0 = v13_0;
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseAbility.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseAbility.mpArray));
    }
    mReleaseAbility.mpArray = nullptr;
    mReleaseAbility.mBufsiz = 0;
    mReleaseAbility.mLength = 0;
    sReward::mpInstance = nullptr;
}

void sReward::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "AvailableReward", static_cast<MtObject*>(&mAvailableReward), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ReleaseEmote", static_cast<MtObject*>(&mReleaseEmote), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ReleaseTalk", static_cast<MtObject*>(&mReleaseTalk), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ReleaseEdit", static_cast<MtObject*>(&mReleaseEdit), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ReleaseAbility", static_cast<MtObject*>(&mReleaseAbility), 0u, 0u);
}

MtUI* sReward::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sReward::reset() {
    mStatusReceiveReward = STATUS_SUCCESS;
    mStatusAvailableList = STATUS_SUCCESS;
    mStatusReleaseList = STATUS_SUCCESS;
    mStatusAvailableAchieve = STATUS_SUCCESS;
    mIsAvailableAchieve = false;
    mAvailableReward.deleteAll(true);
    mReleaseEmote.deleteAll(true);
    mReleaseTalk.deleteAll(true);
    mReleaseEdit.deleteAll(true);
    mReleaseAbility.deleteAll(true);
}

void sReward::move() {
    moveReceiveReward();
    
    switch (mStatusAvailableList) {
    case 1:
        static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getPawnLikabilityRewardList();
        mStatusAvailableList = 0;
        break;
    case 0:
        switch (static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->mStatus[cNetGameServer::COM_PAWN_LIKABILITY_REWARD_LIST_GET]) {
        case sNetworkExt::NET_STAT_SUCCESS:
            mStatusAvailableList = 3;
            break;
        case sNetworkExt::NET_STAT_ERROR:
            mStatusAvailableList = 4;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    
    switch (mStatusReleaseList) {
    case 1:
        static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getPawnLikabilityReleasedRewardList();
        mStatusReleaseList = 0;
        break;
    case 0:
        switch (static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->mStatus[cNetGameServer::COM_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET]) {
        case sNetworkExt::NET_STAT_SUCCESS:
            mStatusReleaseList = 3;
            break;
        case sNetworkExt::NET_STAT_ERROR:
            mStatusReleaseList = 4;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    
    switch (mStatusAvailableAchieve) {
    case 1:
        static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getAchievementReceivableReward();
        mStatusAvailableAchieve = 0;
        break;
    case 0:
        switch (static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->mStatus[cNetGameServer::COM_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST]) {
        case sNetworkExt::NET_STAT_SUCCESS: {
            mStatusAvailableAchieve = 3;
            mIsAvailableAchieve = false;
            auto* t1 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->getAchievementGetReceiveableRewardListPacket();
            if (t1 && *reinterpret_cast<const u32*>(reinterpret_cast<const char*>(t1) + 0x18) != 0) {
                mIsAvailableAchieve = true;
            }
            static_cast<sNetworkExt*>(sNetwork::mpInstance)->mpGameServer->clearAchievementGetReceiveableRewardListPacket();
            break;
        }
        case sNetworkExt::NET_STAT_ERROR:
            mStatusAvailableAchieve = 4;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

void sReward::moveReceiveReward() {
    switch (mStatusReceiveReward) {
    case STATUS_REQUEST:
    case STATUS_REQUEST_UPDATE: {
        MtTypedArray<CDataPartnerPawnReward> rewardList;
        rewardList.setAutoDelete(true);
        CDataPartnerPawnReward* pParam = new (16u) CDataPartnerPawnReward;
        if (pParam != nullptr) {
            pParam->m_ucType = mAvailableReward[0]->mRewardType;
            pParam->m_Value.m_unParamTypeId = mAvailableReward[0]->mParamTypeId;
            pParam->m_Value.m_unUID = mAvailableReward[0]->mUid;
            rewardList.add(pParam);
            if (mStatusReceiveReward == STATUS_REQUEST_UPDATE) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnLikabilityReward(rewardList, mAvailableReward[0]->mUid);
            } else {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnLikabilityReward(rewardList, 0);
            }
            mStatusReceiveReward = STATUS_BUSY;
        }
        break;
    }
    case STATUS_BUSY:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_PAWN_LIKABILITY_REWARD_GET)) {
        case sNetworkExt::NET_STAT_SUCCESS:
            mStatusReceiveReward = STATUS_SUCCESS;
            if (mAvailableReward.length() > 0) {
                switch (mAvailableReward[0]->mRewardType) {
                case 1: {
                    cReleaseRewardEdit* pParam = new (16u) cReleaseRewardEdit;
                    if (pParam != nullptr) {
                        pParam->mRewardNo = mAvailableReward[0]->mUid;
                        pParam->mRewardType = mAvailableReward[0]->mParamTypeId;
                        mReleaseEdit.add(pParam);
                    }
                    break;
                }
                case 2: {
                    cReleaseReward* pParam = new (16u) cReleaseReward;
                    if (pParam != nullptr) {
                        pParam->mRewardNo = mAvailableReward[0]->mUid;
                        mReleaseTalk.add(pParam);
                    }
                    break;
                }
                case 3: {
                    cReleaseReward* pParam = new (16u) cReleaseReward;
                    if (pParam != nullptr) {
                        pParam->mRewardNo = mAvailableReward[0]->mUid;
                        mReleaseEmote.add(pParam);
                    }
                    break;
                }
                case 4: {
                    cReleaseReward* pParam = new (16u) cReleaseReward;
                    if (pParam != nullptr) {
                        pParam->mRewardNo = mAvailableReward[0]->mUid;
                        mReleaseAbility.add(pParam);
                    }
                    break;
                }
                }
                mAvailableReward.erase(0);
            }
            break;
        case sNetworkExt::NET_STAT_ERROR:
            mStatusReceiveReward = STATUS_ERROR;
            break;
        }
        break;
    }
}

bool sReward::isAvailableReward() {
    return mAvailableReward.mLength != 0;
}

bool sReward::isAvailableRewardEdit() {
    if (mAvailableReward.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mAvailableReward.mpArray[i]) + 8)) == 1) {
                return true;
            }
            i += 1u;
        } while (i < mAvailableReward.mLength);
    }
    return false;
}

u32 sReward::getAvailableRewardEditNo() {
    if (mAvailableReward.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mAvailableReward.mpArray[i]) + 8)) == 1) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mAvailableReward.mpArray[i]) + 16);
            }
            i += 1u;
        } while (i < mAvailableReward.mLength);
    }
    return 0;
}

void sReward::requestGetAvailableList() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if ((mStatusAvailableList - 3u) <= 1u) {
        mStatusAvailableList = 1;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sReward::requestGetReleaseList() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if ((mStatusReleaseList - 3u) <= 1u) {
        mStatusReleaseList = 1;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sReward::requestReceiveReward(bool update) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if ((mStatusReceiveReward - 3u) <= 1u) {
        if (update) {
            mStatusReceiveReward = 2;
        } else {
            mStatusReceiveReward = 1;
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sReward::requestAvailableAchieve() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if ((mStatusAvailableAchieve - 3u) <= 1u) {
        mStatusAvailableAchieve = 1;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sReward::isFinishGetAvailableList() {
    return (mStatusAvailableList - 3u) <= 1u;
}

bool sReward::isFinishGetReleaseList() {
    return (mStatusReleaseList - 3u) <= 1u;
}

bool sReward::isFinishReceiveReward() {
    return (mStatusReceiveReward - 3u) <= 1u;
}

bool sReward::isFinishAvailableAchieve() {
    return (mStatusAvailableAchieve - 3u) <= 1u;
}

u32 sReward::getNextRewardType() {
    if (mAvailableReward.mLength != 0) {
        return *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*mAvailableReward.mpArray) + 8);
    } else {
        return 0;
    }
}

u32 sReward::getNextRewardNo() {
    if (mAvailableReward.mLength != 0) {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mAvailableReward.mpArray) + 16);
    } else {
        return 0;
    }
}

u32 sReward::getTalkReleaseLv() {
    u32 lv = TALK_RELEASE_LV_1;
    for (u32 i = 0; i < mReleaseTalk.length(); i++) {
        if (lv < mReleaseTalk.at(i)->mRewardNo) {
            lv = mReleaseTalk.at(i)->mRewardNo;
        }
    }
    if (lv > TALK_RELEASE_LV_MAX) {
        lv = TALK_RELEASE_LV_MAX;
    }
    return lv;
}

void sReward::resetReleaseReward() {
    if (mReleaseEmote.mLength != 0) {
        u32 v0_0 = mReleaseEmote.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mReleaseEmote.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mReleaseEmote.mpArray[i0_3];
                v1_0 = mReleaseEmote.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseEmote.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseEmote.mpArray));
    }
    mReleaseEmote.mpArray = nullptr;
    mReleaseEmote.mBufsiz = 0;
    mReleaseEmote.mLength = 0;
    if (mReleaseTalk.mLength != 0) {
        u32 v3_0 = mReleaseTalk.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mReleaseTalk.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mReleaseTalk.mpArray[i3_3];
                v4_0 = mReleaseTalk.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseTalk.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseTalk.mpArray));
    }
    mReleaseTalk.mpArray = nullptr;
    mReleaseTalk.mBufsiz = 0;
    mReleaseTalk.mLength = 0;
    if (mReleaseEdit.mLength != 0) {
        u32 v6_0 = mReleaseEdit.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mReleaseEdit.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mReleaseEdit.mpArray[i6_3];
                v7_0 = mReleaseEdit.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseEdit.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseEdit.mpArray));
    }
    mReleaseEdit.mpArray = nullptr;
    mReleaseEdit.mBufsiz = 0;
    mReleaseEdit.mLength = 0;
    if (mReleaseAbility.mLength != 0) {
        u32 v9_0 = mReleaseAbility.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mReleaseAbility.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mReleaseAbility.mpArray[i9_3];
                v10_0 = mReleaseAbility.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mReleaseAbility.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mReleaseAbility.mpArray));
    }
    mReleaseAbility.mpArray = nullptr;
    mReleaseAbility.mBufsiz = 0;
    mReleaseAbility.mLength = 0;
}

void sReward::setAvailableReward(const MtTypedArray<CDataPartnerPawnReward>& list) {
    resetAvailableReward();
    for (u32 i = 0; i < list.length(); i++) {
        cAvailableReward* pParam = new (16) cAvailableReward;
        if (pParam != nullptr) {
            pParam->mRewardType = list[i]->m_ucType;
            pParam->mParamTypeId = list[i]->m_Value.m_unParamTypeId;
            pParam->mUid = list[i]->m_Value.m_unUID;
            mAvailableReward.add(pParam);
        }
    }
}

void sReward::setReleaseReward(const MtTypedArray<CDataPartnerPawnReward>& list) {
    resetReleaseReward();
    for (u32 i = 0; i < list.length(); i++) {
        switch (list[i]->m_ucType) {
        case 1: {
            cReleaseRewardEdit* pParam = new (16u) cReleaseRewardEdit();
            if (pParam != nullptr) {
                pParam->mRewardType = list[i]->m_Value.m_unParamTypeId;
                pParam->mRewardNo = list[i]->m_Value.m_unUID;
                mReleaseEdit.add(pParam);
            }
            break;
        }
        case 2: {
            cReleaseReward* pParam = new (16u) cReleaseReward();
            if (pParam != nullptr) {
                pParam->mRewardNo = list[i]->m_Value.m_unUID;
                mReleaseTalk.add(pParam);
            }
            break;
        }
        case 3: {
            cReleaseReward* pParam = new (16u) cReleaseReward();
            if (pParam != nullptr) {
                pParam->mRewardNo = list[i]->m_Value.m_unUID;
                mReleaseEmote.add(pParam);
            }
            break;
        }
        case 4: {
            cReleaseReward* pParam = new (16u) cReleaseReward();
            if (pParam != nullptr) {
                pParam->mRewardNo = list[i]->m_Value.m_unUID;
                mReleaseAbility.add(pParam);
            }
            break;
        }
        default:
            break;
        }
    }
}

sReward::cAvailableReward::~cAvailableReward() {
}

void sReward::cAvailableReward::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRewardType", &mRewardType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParamTypeId", &mParamTypeId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUid", &mUid, 0u, 0u);
}

sReward::cReleaseReward::~cReleaseReward() {
}

void sReward::cReleaseReward::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRewardNo", &mRewardNo, 0u, 0u);
}

sReward::cReleaseRewardEdit::~cReleaseRewardEdit() {
}

void sReward::cReleaseRewardEdit::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRewardType", &mRewardType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRewardNo", &mRewardNo, 0u, 0u);
}

const MtDTI& sReward::getDTI() const {
    return sReward::DTI;
}

const MtDTI& sReward::cAvailableReward::getDTI() const {
    return sReward::cAvailableReward::DTI;
}

const MtDTI& sReward::cReleaseReward::getDTI() const {
    return sReward::cReleaseReward::DTI;
}

const MtDTI& sReward::cReleaseRewardEdit::getDTI() const {
    return sReward::cReleaseRewardEdit::DTI;
}

template MtTypedArray<sReward::cReleaseReward>::~MtTypedArray();

template MtTypedArray<sReward::cReleaseRewardEdit>::~MtTypedArray();

template MtTypedArray<sReward::cAvailableReward>::~MtTypedArray();

