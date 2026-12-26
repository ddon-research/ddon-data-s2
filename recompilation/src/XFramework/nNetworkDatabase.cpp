// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkDatabase.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nNetworkMember.h"
#include "nNetworkRoute.h"
#include "nNetworkUtil.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nNetwork::SessionDatabase::getDTI() const {
    return nNetwork::SessionDatabase::DTI;
}

void* nNetwork::SessionDatabase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::SessionDatabase::DTI)->memAlloc(sz, align, ::nNetwork::SessionDatabase::DTI.mID);
}

nNetwork::SessionDatabase::SessionDatabase() {
    MtNetSession::clearSearchResultList(&mSearchResultList);
    mSearchResultListPtr.init(mSearchResultList);
    memset(&mSessionInfo, 0, sizeof(mSessionInfo));
    mSessionInfoPtr.init(mSessionInfo);
    deleteMemberDataAll();
    memset(&mSendBroadcast, 0, sizeof(mSendBroadcast));
    memset(&mRecvBroadcast, 0, sizeof(mRecvBroadcast));
}

nNetwork::SessionDatabase::~SessionDatabase() {
}

MtUI* nNetwork::SessionDatabase::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::SessionDatabase::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "SEARCH RESULT LIST", static_cast<MtObject*>(&mSearchResultListPtr), 4u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "MEMBER LIST", static_cast<MtObject*>(&mMemberList[0]), 33u, 16u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ROUTE LIST", static_cast<MtObject*>(&mRouteList[0]), 33u, 16u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SESSION INFO", static_cast<MtObject*>(&mSessionInfoPtr), 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SESSION STATE", &mAttribute, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "BroadcastSendRate", &mSendBroadcast.mRate, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "BroadvastRecvRate", &mRecvBroadcast.mRate, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSelfKey", &mSelfKey, 0u, 0u);
}

bool nNetwork::SessionDatabase::isValid(s32 member_index) const {
    if (static_cast<unsigned int>(member_index) > 15) {
        return false;
    } else {
        return mMemberList[member_index].mInfo.mIsValid;
    }
}

s32 nNetwork::SessionDatabase::findRoute(const MtNetUniqueId& uniq_id) const {
    for (s32 route_index = 0; route_index <= 15; route_index += 1) {
        if (mRouteList[route_index].mUniqueId.::MtNetUniqueId::operator==(uniq_id)) {
            return route_index;
        }
    }
    return -1;
}

s32 nNetwork::SessionDatabase::findRoute(u32 key) const {
    for (s32 route_index = 0; route_index <= 15; route_index += 1) {
        if (mRouteList[route_index].mRouteKey == key) {
            return route_index;
        }
    }
    return -1;
}

s32 nNetwork::SessionDatabase::findDirect(s32 peer_id) const {
    for (s32 route_index = 0; route_index <= 15; route_index += 1) {
        if (mRouteList[route_index].mPeerId == peer_id) {
            return route_index;
        }
    }
    return -1;
}

void nNetwork::SessionDatabase::setSelfData(s32 member_index, MtNetSession::Member* member) {
    MtNetSession::copyMember(&mMemberList[member_index].mInfo, member);
    if (member->mIsHost) {
        mHostIndex = member_index;
    }
    mMemberList[member_index].setSelf(true);
    mMemberList[member_index].mId = mSelfKey;
    mMemberList[member_index].mJoinTime = MtNetTime::getInstance()->getTotalTime();
    mMemberList[member_index].mTag = 1;
    mMemberList[member_index].setConfig(mConfig);
    mSelfIndex = member_index;
    mSessionInfo.mSlotNum.mTotalUse++;
    if (member->mIsPrivate) {
        mSessionInfo.mSlotNum.mPrivateUse++;
    } else {
        mSessionInfo.mSlotNum.mPublicUse++;
    }
}

void nNetwork::SessionDatabase::setMemberData(s32 member_index, MtNetSession::Member* member) {
    s32 route_index = -1;
    for (s32 temp_index = 0; temp_index < 16; temp_index++) {
        const nNetwork::Route& route = mRouteList[temp_index];
        if (route.mUniqueId == member->mUniqueId) {
            if (route.mMemberIndex < 0) {
                route_index = temp_index;
                break;
            }
        }
    }
    if (route_index < 0) {
        return;
    }
    if (isValid(member_index)) {
        return;
    }
    if (mRouteList[route_index].mMemberIndex >= 0) {
        return;
    }
    mRouteList[route_index].mMemberIndex = member_index;
    MtNetSession::copyMember(&mMemberList[member_index].mInfo, member);
    if (member->mIsHost) {
        mHostIndex = member_index;
    }
    mMemberList[member_index].mRouteIndex = route_index;
    mMemberList[member_index].setSelf(false);
    mMemberList[member_index].mId = mRouteList[route_index].mRouteKey;
    mMemberList[member_index].mJoinTime = MtNetTime::getInstance()->getTotalTime();
    mMemberList[member_index].setConfig(mRouteList[route_index].mInitConfig);
    mSessionInfo.mSlotNum.mTotalUse++;
    if (member->mIsPrivate) {
        mSessionInfo.mSlotNum.mPrivateUse++;
    } else {
        mSessionInfo.mSlotNum.mPublicUse++;
    }
}

void nNetwork::SessionDatabase::deleteMemberData(s32 member_index, MtNetSession::Member* member) {
    mMemberList[member_index].clear();
    mSessionInfo.mSlotNum.mTotalUse = mSessionInfo.mSlotNum.mTotalUse - 1;
    if (member->mIsPrivate) {
        mSessionInfo.mSlotNum.mPrivateUse = mSessionInfo.mSlotNum.mPrivateUse - 1;
    } else {
        mSessionInfo.mSlotNum.mPublicUse = mSessionInfo.mSlotNum.mPublicUse - 1;
    }
}

void nNetwork::SessionDatabase::deleteMemberDataAll() {
    mMemberList[0].clear();
    mMemberList[1].clear();
    mMemberList[2].clear();
    mMemberList[3].clear();
    mMemberList[4].clear();
    mMemberList[5].clear();
    mMemberList[6].clear();
    mMemberList[7].clear();
    mMemberList[8].clear();
    mMemberList[9].clear();
    mMemberList[10].clear();
    mMemberList[11].clear();
    mMemberList[12].clear();
    mMemberList[13].clear();
    mMemberList[14].clear();
    mMemberList[15].clear();
    ::memset(static_cast<void*>(&mSessionInfo), 0, 520ul);
    mConfig[56] = 0;
    mConfig[57] = 0;
    mConfig[58] = 0;
    mConfig[59] = 0;
    mConfig[60] = 0;
    mConfig[61] = 0;
    mConfig[62] = 0;
    mConfig[63] = 0;
    mConfig[48] = 0;
    mConfig[49] = 0;
    mConfig[50] = 0;
    mConfig[51] = 0;
    mConfig[52] = 0;
    mConfig[53] = 0;
    mConfig[54] = 0;
    mConfig[55] = 0;
    mConfig[40] = 0;
    mConfig[41] = 0;
    mConfig[42] = 0;
    mConfig[43] = 0;
    mConfig[44] = 0;
    mConfig[45] = 0;
    mConfig[46] = 0;
    mConfig[47] = 0;
    mConfig[32] = 0;
    mConfig[33] = 0;
    mConfig[34] = 0;
    mConfig[35] = 0;
    mConfig[36] = 0;
    mConfig[37] = 0;
    mConfig[38] = 0;
    mConfig[39] = 0;
    mConfig[24] = 0;
    mConfig[25] = 0;
    mConfig[26] = 0;
    mConfig[27] = 0;
    mConfig[28] = 0;
    mConfig[29] = 0;
    mConfig[30] = 0;
    mConfig[31] = 0;
    mConfig[16] = 0;
    mConfig[17] = 0;
    mConfig[18] = 0;
    mConfig[19] = 0;
    mConfig[20] = 0;
    mConfig[21] = 0;
    mConfig[22] = 0;
    mConfig[23] = 0;
    mConfig[8] = 0;
    mConfig[9] = 0;
    mConfig[10] = 0;
    mConfig[11] = 0;
    mConfig[12] = 0;
    mConfig[13] = 0;
    mConfig[14] = 0;
    mConfig[15] = 0;
    mConfig[0] = 0;
    mConfig[1] = 0;
    mConfig[2] = 0;
    mConfig[3] = 0;
    mConfig[4] = 0;
    mConfig[5] = 0;
    mConfig[6] = 0;
    mConfig[7] = 0;
    mHostIndex = -1;
    mSelfIndex = -1;
    mAttribute = 0;
    ::memset(static_cast<void*>(&mSendBroadcast), 0, 176ul);
}

void nNetwork::SessionDatabase::changeHostIndex(s32 member_index, MtNetSession::Member* member) {
    if (mMemberList[mHostIndex].mInfo.mIsValid) {
        mMemberList[mHostIndex].mInfo.mIsHost = false;
    }
    if (!mMemberList[member_index].mInfo.mIsValid) {
        return;
    }
    mMemberList[member_index].mInfo.mIsHost = true;
    mHostIndex = member_index;
}

void nNetwork::SessionDatabase::setSearchResult(MtNetSession::SearchResultList* result) {
    if (result == nullptr) {
        mSearchResultList.mNum = 0;
        return;
    }
    mSearchResultList.mNum = result->mNum;
    for (s32 i = 0; i < result->mNum; i++) {
        mSearchResultList.mResult[i].mSessionInfo = result->mResult[i].mSessionInfo;
        memcpy(mSearchResultList.mResult[i].mName, result->mResult[i].mName, sizeof(mSearchResultList.mResult[i].mName));
        mSearchResultList.mResult[i].mUniqueId = result->mResult[i].mUniqueId;
        setPing(i, nullptr);
    }
}

void nNetwork::SessionDatabase::setBinary(s32 session_index, MtNetSessionInfo::Binary* binary) {
    mSearchResultListPtr.mResult[static_cast<unsigned int>(session_index)].setBinary(binary);
}

void nNetwork::SessionDatabase::setPing(s32 session_index, MtNetSession::Ping* ping) {
    if (ping != nullptr) {
        mSearchResultListPtr.mResult[static_cast<unsigned int>(session_index)].mPing.mRtt = ping->mRtt;
    } else {
        mSearchResultListPtr.mResult[static_cast<unsigned int>(session_index)].mPing.mRtt = 0;
    }
}

void nNetwork::SessionDatabase::updateSessionInfo(MtNetSession* ps, bool update_binary, bool update_slot) {
    MtNetSessionInfo info = mSessionInfo;
    ps->getInfo(&mSessionInfo);
    if (!update_slot) {
        mSessionInfo.mSlotNum.mTotalUse = info.mSlotNum.mTotalUse;
        mSessionInfo.mSlotNum.mPublicUse = info.mSlotNum.mPublicUse;
        mSessionInfo.mSlotNum.mPrivateUse = info.mSlotNum.mPrivateUse;
    }
    if (!update_binary) {
        mSessionInfo.mBinary = info.mBinary;
    }
}

void nNetwork::SessionDatabase::updateBroadcast(u32 delta) {
    mSendBroadcast.mWait = static_cast<s32>(mSendBroadcast.mWait - delta);
    if (mSendBroadcast.mWait <= -1) {
        u32 v1_0;
        for (;;) {
            u32 v1_3 = mSendBroadcast.mTotalLength;
            mSendBroadcast.mRate = v1_3 * 4u;
            u32 v1_1 = mSendBroadcast.mTotalCount;
            if (v1_1 == 0) {
                v1_0 = 0;
            } else {
                v1_0 = 2000u / v1_1;
            }
            mSendBroadcast.mIval = v1_0;
            u32 t0 = mSendBroadcast.mHead;
            mSendBroadcast.mHead = (t0 + 1u) & 7u;
            mSendBroadcast.mTotalLength = v1_3 - mSendBroadcast.mRecord[(t0 + 1u) & 7u].mTotal;
            mSendBroadcast.mTotalCount = v1_1 - mSendBroadcast.mRecord[(t0 + 1u) & 7u].mCount;
            mSendBroadcast.mRecord[(t0 + 1u) & 7u].mCount = 0;
            mSendBroadcast.mRecord[(t0 + 1u) & 7u].mTotal = 0;
            mSendBroadcast.mWait = mSendBroadcast.mWait + 250;
            if (mSendBroadcast.mWait > -1) {
                break;
            }
        }
    }
    mRecvBroadcast.mWait = static_cast<s32>(mRecvBroadcast.mWait - delta);
    if (mRecvBroadcast.mWait <= -1) {
        u32 v4_0;
        for (;;) {
            u32 v4_3 = mRecvBroadcast.mTotalLength;
            mRecvBroadcast.mRate = v4_3 * 4u;
            u32 v4_1 = mRecvBroadcast.mTotalCount;
            if (v4_1 == 0) {
                v4_0 = 0;
            } else {
                v4_0 = 2000u / v4_1;
            }
            mRecvBroadcast.mIval = v4_0;
            u32 t1 = mRecvBroadcast.mHead;
            mRecvBroadcast.mHead = (t1 + 1u) & 7u;
            mRecvBroadcast.mTotalLength = v4_3 - mRecvBroadcast.mRecord[(t1 + 1u) & 7u].mTotal;
            mRecvBroadcast.mTotalCount = v4_1 - mRecvBroadcast.mRecord[(t1 + 1u) & 7u].mCount;
            mRecvBroadcast.mRecord[(t1 + 1u) & 7u].mCount = 0;
            mRecvBroadcast.mRecord[(t1 + 1u) & 7u].mTotal = 0;
            mRecvBroadcast.mWait = mRecvBroadcast.mWait + 250;
            if (mRecvBroadcast.mWait > -1) {
                break;
            }
        }
    }
}

inline nNetwork::SessionDatabase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::SessionDatabase::MyDTI nNetwork::SessionDatabase::DTI("nNetwork::SessionDatabase", &::MtObject::DTI, 47968ul, 0u, 0u);

MtObject* nNetwork::SessionDatabase::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::SessionDatabase;
}

