// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkDataDef.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nCaplink::cAchievementExtendedInfo::getDTI() const {
    return nCaplink::cAchievementExtendedInfo::DTI;
}

void* nCaplink::cAchievementExtendedInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementExtendedInfo::DTI)->memAlloc(sz, align, ::nCaplink::cAchievementExtendedInfo::DTI.mID);
}

void nCaplink::cAchievementExtendedInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementExtendedInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cAchievementExtendedInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cAchievementExtendedInfo;
}

const MtDTI& nCaplink::cAchievementListInfo::getDTI() const {
    return nCaplink::cAchievementListInfo::DTI;
}

void* nCaplink::cAchievementListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementListInfo::DTI)->memAlloc(sz, align, ::nCaplink::cAchievementListInfo::DTI.mID);
}

void nCaplink::cAchievementListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementListInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cAchievementListInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cAchievementListInfo;
}

const MtDTI& nCaplink::cAchievementRelationInfo::getDTI() const {
    return nCaplink::cAchievementRelationInfo::DTI;
}

void* nCaplink::cAchievementRelationInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementRelationInfo::DTI)->memAlloc(sz, align, ::nCaplink::cAchievementRelationInfo::DTI.mID);
}

void nCaplink::cAchievementRelationInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementRelationInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cAchievementRelationInfo::MyDTI::newInstance() const {
    return new (16u) nCaplink::cAchievementRelationInfo;
}

const MtDTI& nCaplink::cAchievementRewardInfo::getDTI() const {
    return nCaplink::cAchievementRewardInfo::DTI;
}

void* nCaplink::cAchievementRewardInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementRewardInfo::DTI)->memAlloc(sz, align, ::nCaplink::cAchievementRewardInfo::DTI.mID);
}

void nCaplink::cAchievementRewardInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cAchievementRewardInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cAchievementRewardInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cAchievementRewardInfo;
}

const MtDTI& nCaplink::cChatGroupInfo::getDTI() const {
    return nCaplink::cChatGroupInfo::DTI;
}

void* nCaplink::cChatGroupInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cChatGroupInfo::DTI)->memAlloc(sz, align, ::nCaplink::cChatGroupInfo::DTI.mID);
}

void nCaplink::cChatGroupInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cChatGroupInfo::DTI)->memFree(p_addr);
}

nCaplink::cChatGroupInfo::cChatGroupInfo(s32 id_type, MT_CTSTR id, s32 status, s32 visible, MT_CTSTR group_name, s32 group_skin_id, MT_CTSTR owner_unique_id, MT_CTSTR owner_nickname, MT_CTSTR owner_icon, s32 last_chat_id, s32 read_chat_id, s32 member_total, s32 member_limmit, MT_CTSTR update_at) {
    mIdType = id_type;
    mId[32] = 0;
    mId[24] = 0;
    mId[25] = 0;
    mId[26] = 0;
    mId[27] = 0;
    mId[28] = 0;
    mId[29] = 0;
    mId[30] = 0;
    mId[31] = 0;
    mId[16] = 0;
    mId[17] = 0;
    mId[18] = 0;
    mId[19] = 0;
    mId[20] = 0;
    mId[21] = 0;
    mId[22] = 0;
    mId[23] = 0;
    mId[8] = 0;
    mId[9] = 0;
    mId[10] = 0;
    mId[11] = 0;
    mId[12] = 0;
    mId[13] = 0;
    mId[14] = 0;
    mId[15] = 0;
    mId[0] = 0;
    mId[1] = 0;
    mId[2] = 0;
    mId[3] = 0;
    mId[4] = 0;
    mId[5] = 0;
    mId[6] = 0;
    mId[7] = 0;
    size_t t0 = ::strlen(id);
    if (t0 <= 32ul) {
        ::memcpy(static_cast<void*>(&mId[0]), static_cast<const void*>(id), t0);
        mStatus = status;
        mVisible = visible;
        ::memset(static_cast<void*>(&mGroupName[0]), 0, 257ul);
        size_t t1 = ::strlen(group_name);
        if (t1 <= 256ul) {
            ::memcpy(static_cast<void*>(&mGroupName[0]), static_cast<const void*>(group_name), t1);
            mGroupSkinId = group_skin_id;
            mOwnerUniqueId[32] = 0;
            mOwnerUniqueId[24] = 0;
            mOwnerUniqueId[25] = 0;
            mOwnerUniqueId[26] = 0;
            mOwnerUniqueId[27] = 0;
            mOwnerUniqueId[28] = 0;
            mOwnerUniqueId[29] = 0;
            mOwnerUniqueId[30] = 0;
            mOwnerUniqueId[31] = 0;
            mOwnerUniqueId[16] = 0;
            mOwnerUniqueId[17] = 0;
            mOwnerUniqueId[18] = 0;
            mOwnerUniqueId[19] = 0;
            mOwnerUniqueId[20] = 0;
            mOwnerUniqueId[21] = 0;
            mOwnerUniqueId[22] = 0;
            mOwnerUniqueId[23] = 0;
            mOwnerUniqueId[8] = 0;
            mOwnerUniqueId[9] = 0;
            mOwnerUniqueId[10] = 0;
            mOwnerUniqueId[11] = 0;
            mOwnerUniqueId[12] = 0;
            mOwnerUniqueId[13] = 0;
            mOwnerUniqueId[14] = 0;
            mOwnerUniqueId[15] = 0;
            mOwnerUniqueId[0] = 0;
            mOwnerUniqueId[1] = 0;
            mOwnerUniqueId[2] = 0;
            mOwnerUniqueId[3] = 0;
            mOwnerUniqueId[4] = 0;
            mOwnerUniqueId[5] = 0;
            mOwnerUniqueId[6] = 0;
            mOwnerUniqueId[7] = 0;
            size_t t2 = ::strlen(owner_unique_id);
            if (t2 <= 32ul) {
                ::memcpy(static_cast<void*>(&mOwnerUniqueId[0]), static_cast<const void*>(owner_unique_id), t2);
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        } else {
            mGroupSkinId = group_skin_id;
            mOwnerUniqueId[32] = 0;
            mOwnerUniqueId[24] = 0;
            mOwnerUniqueId[25] = 0;
            mOwnerUniqueId[26] = 0;
            mOwnerUniqueId[27] = 0;
            mOwnerUniqueId[28] = 0;
            mOwnerUniqueId[29] = 0;
            mOwnerUniqueId[30] = 0;
            mOwnerUniqueId[31] = 0;
            mOwnerUniqueId[16] = 0;
            mOwnerUniqueId[17] = 0;
            mOwnerUniqueId[18] = 0;
            mOwnerUniqueId[19] = 0;
            mOwnerUniqueId[20] = 0;
            mOwnerUniqueId[21] = 0;
            mOwnerUniqueId[22] = 0;
            mOwnerUniqueId[23] = 0;
            mOwnerUniqueId[8] = 0;
            mOwnerUniqueId[9] = 0;
            mOwnerUniqueId[10] = 0;
            mOwnerUniqueId[11] = 0;
            mOwnerUniqueId[12] = 0;
            mOwnerUniqueId[13] = 0;
            mOwnerUniqueId[14] = 0;
            mOwnerUniqueId[15] = 0;
            mOwnerUniqueId[0] = 0;
            mOwnerUniqueId[1] = 0;
            mOwnerUniqueId[2] = 0;
            mOwnerUniqueId[3] = 0;
            mOwnerUniqueId[4] = 0;
            mOwnerUniqueId[5] = 0;
            mOwnerUniqueId[6] = 0;
            mOwnerUniqueId[7] = 0;
            size_t t2 = ::strlen(owner_unique_id);
            if (t2 <= 32ul) {
                ::memcpy(static_cast<void*>(&mOwnerUniqueId[0]), static_cast<const void*>(owner_unique_id), t2);
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        }
    } else {
        mStatus = status;
        mVisible = visible;
        ::memset(static_cast<void*>(&mGroupName[0]), 0, 257ul);
        size_t t1 = ::strlen(group_name);
        if (t1 <= 256ul) {
            ::memcpy(static_cast<void*>(&mGroupName[0]), static_cast<const void*>(group_name), t1);
            mGroupSkinId = group_skin_id;
            mOwnerUniqueId[32] = 0;
            mOwnerUniqueId[24] = 0;
            mOwnerUniqueId[25] = 0;
            mOwnerUniqueId[26] = 0;
            mOwnerUniqueId[27] = 0;
            mOwnerUniqueId[28] = 0;
            mOwnerUniqueId[29] = 0;
            mOwnerUniqueId[30] = 0;
            mOwnerUniqueId[31] = 0;
            mOwnerUniqueId[16] = 0;
            mOwnerUniqueId[17] = 0;
            mOwnerUniqueId[18] = 0;
            mOwnerUniqueId[19] = 0;
            mOwnerUniqueId[20] = 0;
            mOwnerUniqueId[21] = 0;
            mOwnerUniqueId[22] = 0;
            mOwnerUniqueId[23] = 0;
            mOwnerUniqueId[8] = 0;
            mOwnerUniqueId[9] = 0;
            mOwnerUniqueId[10] = 0;
            mOwnerUniqueId[11] = 0;
            mOwnerUniqueId[12] = 0;
            mOwnerUniqueId[13] = 0;
            mOwnerUniqueId[14] = 0;
            mOwnerUniqueId[15] = 0;
            mOwnerUniqueId[0] = 0;
            mOwnerUniqueId[1] = 0;
            mOwnerUniqueId[2] = 0;
            mOwnerUniqueId[3] = 0;
            mOwnerUniqueId[4] = 0;
            mOwnerUniqueId[5] = 0;
            mOwnerUniqueId[6] = 0;
            mOwnerUniqueId[7] = 0;
            size_t t2 = ::strlen(owner_unique_id);
            if (t2 <= 32ul) {
                ::memcpy(static_cast<void*>(&mOwnerUniqueId[0]), static_cast<const void*>(owner_unique_id), t2);
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        } else {
            mGroupSkinId = group_skin_id;
            mOwnerUniqueId[32] = 0;
            mOwnerUniqueId[24] = 0;
            mOwnerUniqueId[25] = 0;
            mOwnerUniqueId[26] = 0;
            mOwnerUniqueId[27] = 0;
            mOwnerUniqueId[28] = 0;
            mOwnerUniqueId[29] = 0;
            mOwnerUniqueId[30] = 0;
            mOwnerUniqueId[31] = 0;
            mOwnerUniqueId[16] = 0;
            mOwnerUniqueId[17] = 0;
            mOwnerUniqueId[18] = 0;
            mOwnerUniqueId[19] = 0;
            mOwnerUniqueId[20] = 0;
            mOwnerUniqueId[21] = 0;
            mOwnerUniqueId[22] = 0;
            mOwnerUniqueId[23] = 0;
            mOwnerUniqueId[8] = 0;
            mOwnerUniqueId[9] = 0;
            mOwnerUniqueId[10] = 0;
            mOwnerUniqueId[11] = 0;
            mOwnerUniqueId[12] = 0;
            mOwnerUniqueId[13] = 0;
            mOwnerUniqueId[14] = 0;
            mOwnerUniqueId[15] = 0;
            mOwnerUniqueId[0] = 0;
            mOwnerUniqueId[1] = 0;
            mOwnerUniqueId[2] = 0;
            mOwnerUniqueId[3] = 0;
            mOwnerUniqueId[4] = 0;
            mOwnerUniqueId[5] = 0;
            mOwnerUniqueId[6] = 0;
            mOwnerUniqueId[7] = 0;
            size_t t2 = ::strlen(owner_unique_id);
            if (t2 <= 32ul) {
                ::memcpy(static_cast<void*>(&mOwnerUniqueId[0]), static_cast<const void*>(owner_unique_id), t2);
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mOwnerNickname[0]), 0, 1021ul);
                size_t t3 = ::strlen(owner_nickname);
                if (t3 <= 0x3FCul) {
                    ::memcpy(static_cast<void*>(&mOwnerNickname[0]), static_cast<const void*>(owner_nickname), t3);
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mOwnerIcon[0]), 0, 256ul);
                    size_t t4 = ::strlen(owner_icon);
                    if (t4 <= 255ul) {
                        ::memcpy(static_cast<void*>(&mOwnerIcon[0]), static_cast<const void*>(owner_icon), t4);
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mLastChatId = last_chat_id;
                        mReadChatId = read_chat_id;
                        mMemberTotal = member_total;
                        mMemberLimit = member_limmit;
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        }
    }
}

MtObject* nCaplink::cChatGroupInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cChatGroupInfo;
}

const MtDTI& nCaplink::cChatUserInfo::getDTI() const {
    return nCaplink::cChatUserInfo::DTI;
}

void* nCaplink::cChatUserInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cChatUserInfo::DTI)->memAlloc(sz, align, ::nCaplink::cChatUserInfo::DTI.mID);
}

void nCaplink::cChatUserInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cChatUserInfo::DTI)->memFree(p_addr);
}

nCaplink::cChatUserInfo::cChatUserInfo(s32 chat_id, MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, s32 chat_type, MT_CTSTR message, s32 stamp_id, MT_CTSTR stamp, MT_CTSTR stamp_comment, MT_CTSTR image, MT_CTSTR image_pixel_size, MT_CTSTR position, s32 platform_id, MT_CTSTR content_id, MT_CTSTR create_at) {
    mChatId = chat_id;
    mUniqueId[32] = 0;
    mUniqueId[24] = 0;
    mUniqueId[25] = 0;
    mUniqueId[26] = 0;
    mUniqueId[27] = 0;
    mUniqueId[28] = 0;
    mUniqueId[29] = 0;
    mUniqueId[30] = 0;
    mUniqueId[31] = 0;
    mUniqueId[16] = 0;
    mUniqueId[17] = 0;
    mUniqueId[18] = 0;
    mUniqueId[19] = 0;
    mUniqueId[20] = 0;
    mUniqueId[21] = 0;
    mUniqueId[22] = 0;
    mUniqueId[23] = 0;
    mUniqueId[8] = 0;
    mUniqueId[9] = 0;
    mUniqueId[10] = 0;
    mUniqueId[11] = 0;
    mUniqueId[12] = 0;
    mUniqueId[13] = 0;
    mUniqueId[14] = 0;
    mUniqueId[15] = 0;
    mUniqueId[0] = 0;
    mUniqueId[1] = 0;
    mUniqueId[2] = 0;
    mUniqueId[3] = 0;
    mUniqueId[4] = 0;
    mUniqueId[5] = 0;
    mUniqueId[6] = 0;
    mUniqueId[7] = 0;
    size_t t0 = ::strlen(unique_id);
    if (t0 <= 32ul) {
        ::memcpy(static_cast<void*>(&mUniqueId[0]), static_cast<const void*>(unique_id), t0);
    }
    mNickname[80] = 0;
    mNickname[72] = 0;
    mNickname[73] = 0;
    mNickname[74] = 0;
    mNickname[75] = 0;
    mNickname[76] = 0;
    mNickname[77] = 0;
    mNickname[78] = 0;
    mNickname[79] = 0;
    mNickname[64] = 0;
    mNickname[65] = 0;
    mNickname[66] = 0;
    mNickname[67] = 0;
    mNickname[68] = 0;
    mNickname[69] = 0;
    mNickname[70] = 0;
    mNickname[71] = 0;
    mNickname[56] = 0;
    mNickname[57] = 0;
    mNickname[58] = 0;
    mNickname[59] = 0;
    mNickname[60] = 0;
    mNickname[61] = 0;
    mNickname[62] = 0;
    mNickname[63] = 0;
    mNickname[48] = 0;
    mNickname[49] = 0;
    mNickname[50] = 0;
    mNickname[51] = 0;
    mNickname[52] = 0;
    mNickname[53] = 0;
    mNickname[54] = 0;
    mNickname[55] = 0;
    mNickname[40] = 0;
    mNickname[41] = 0;
    mNickname[42] = 0;
    mNickname[43] = 0;
    mNickname[44] = 0;
    mNickname[45] = 0;
    mNickname[46] = 0;
    mNickname[47] = 0;
    mNickname[32] = 0;
    mNickname[33] = 0;
    mNickname[34] = 0;
    mNickname[35] = 0;
    mNickname[36] = 0;
    mNickname[37] = 0;
    mNickname[38] = 0;
    mNickname[39] = 0;
    mNickname[24] = 0;
    mNickname[25] = 0;
    mNickname[26] = 0;
    mNickname[27] = 0;
    mNickname[28] = 0;
    mNickname[29] = 0;
    mNickname[30] = 0;
    mNickname[31] = 0;
    mNickname[16] = 0;
    mNickname[17] = 0;
    mNickname[18] = 0;
    mNickname[19] = 0;
    mNickname[20] = 0;
    mNickname[21] = 0;
    mNickname[22] = 0;
    mNickname[23] = 0;
    mNickname[8] = 0;
    mNickname[9] = 0;
    mNickname[10] = 0;
    mNickname[11] = 0;
    mNickname[12] = 0;
    mNickname[13] = 0;
    mNickname[14] = 0;
    mNickname[15] = 0;
    mNickname[0] = 0;
    mNickname[1] = 0;
    mNickname[2] = 0;
    mNickname[3] = 0;
    mNickname[4] = 0;
    mNickname[5] = 0;
    mNickname[6] = 0;
    mNickname[7] = 0;
    size_t t1 = ::strlen(nickname);
    if (t1 <= 80ul) {
        ::memcpy(static_cast<void*>(&mNickname[0]), static_cast<const void*>(nickname), t1);
    }
    ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
    size_t t2 = ::strlen(icon);
    if (t2 <= 256ul) {
        ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
    }
    mChatType = chat_type;
    ::memset(static_cast<void*>(&mMessage[0]), 0, 2049ul);
    size_t t3 = ::strlen(message);
    if (t3 <= 2048ul) {
        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
    }
    mStampId = stamp_id;
    ::memset(static_cast<void*>(&mStamp[0]), 0, 257ul);
    size_t t4 = ::strlen(stamp);
    if (t4 <= 256ul) {
        ::memcpy(static_cast<void*>(&mStamp[0]), static_cast<const void*>(stamp), t4);
    }
    ::memset(static_cast<void*>(&mStampComment[0]), 0, 1025ul);
    size_t t5 = ::strlen(stamp_comment);
    if (t5 <= 1024ul) {
        ::memcpy(static_cast<void*>(&mStampComment[0]), static_cast<const void*>(stamp_comment), t5);
    }
    ::memset(static_cast<void*>(&mImage[0]), 0, 257ul);
    size_t t6 = ::strlen(image);
    if (t6 <= 256ul) {
        ::memcpy(static_cast<void*>(&mImage[0]), static_cast<const void*>(image), t6);
    }
    mImagePixelSize[16] = 0;
    mImagePixelSize[8] = 0;
    mImagePixelSize[9] = 0;
    mImagePixelSize[10] = 0;
    mImagePixelSize[11] = 0;
    mImagePixelSize[12] = 0;
    mImagePixelSize[13] = 0;
    mImagePixelSize[14] = 0;
    mImagePixelSize[15] = 0;
    mImagePixelSize[0] = 0;
    mImagePixelSize[1] = 0;
    mImagePixelSize[2] = 0;
    mImagePixelSize[3] = 0;
    mImagePixelSize[4] = 0;
    mImagePixelSize[5] = 0;
    mImagePixelSize[6] = 0;
    mImagePixelSize[7] = 0;
    size_t t7 = ::strlen(image_pixel_size);
    if (t7 <= 16ul) {
        ::memcpy(static_cast<void*>(&mImagePixelSize[0]), static_cast<const void*>(image_pixel_size), t7);
    }
    ::memset(static_cast<void*>(&mPosition[0]), 0, 2049ul);
    size_t t8 = ::strlen(position);
    if (t8 <= 2048ul) {
        ::memcpy(static_cast<void*>(&mPosition[0]), static_cast<const void*>(position), t8);
    }
    mPlatform_id = platform_id;
    mContentId[32] = 0;
    mContentId[24] = 0;
    mContentId[25] = 0;
    mContentId[26] = 0;
    mContentId[27] = 0;
    mContentId[28] = 0;
    mContentId[29] = 0;
    mContentId[30] = 0;
    mContentId[31] = 0;
    mContentId[16] = 0;
    mContentId[17] = 0;
    mContentId[18] = 0;
    mContentId[19] = 0;
    mContentId[20] = 0;
    mContentId[21] = 0;
    mContentId[22] = 0;
    mContentId[23] = 0;
    mContentId[8] = 0;
    mContentId[9] = 0;
    mContentId[10] = 0;
    mContentId[11] = 0;
    mContentId[12] = 0;
    mContentId[13] = 0;
    mContentId[14] = 0;
    mContentId[15] = 0;
    mContentId[0] = 0;
    mContentId[1] = 0;
    mContentId[2] = 0;
    mContentId[3] = 0;
    mContentId[4] = 0;
    mContentId[5] = 0;
    mContentId[6] = 0;
    mContentId[7] = 0;
    size_t t9 = ::strlen(content_id);
    if (t9 <= 32ul) {
        ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t9);
    }
    mCreatedAt[20] = 0;
    mCreatedAt[16] = 0;
    mCreatedAt[17] = 0;
    mCreatedAt[18] = 0;
    mCreatedAt[19] = 0;
    mCreatedAt[8] = 0;
    mCreatedAt[9] = 0;
    mCreatedAt[10] = 0;
    mCreatedAt[11] = 0;
    mCreatedAt[12] = 0;
    mCreatedAt[13] = 0;
    mCreatedAt[14] = 0;
    mCreatedAt[15] = 0;
    mCreatedAt[0] = 0;
    mCreatedAt[1] = 0;
    mCreatedAt[2] = 0;
    mCreatedAt[3] = 0;
    mCreatedAt[4] = 0;
    mCreatedAt[5] = 0;
    mCreatedAt[6] = 0;
    mCreatedAt[7] = 0;
    size_t t10 = ::strlen(create_at);
    if (t10 <= 20ul) {
        ::memcpy(static_cast<void*>(&mCreatedAt[0]), static_cast<const void*>(create_at), t10);
    }
}

MtObject* nCaplink::cChatUserInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cChatUserInfo;
}

const MtDTI& nCaplink::cContentInfo::getDTI() const {
    return nCaplink::cContentInfo::DTI;
}

void* nCaplink::cContentInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cContentInfo::DTI)->memAlloc(sz, align, ::nCaplink::cContentInfo::DTI.mID);
}

void nCaplink::cContentInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cContentInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cContentInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cContentInfo;
}

const MtDTI& nCaplink::cContentInviteAvailableUserInfo::getDTI() const {
    return nCaplink::cContentInviteAvailableUserInfo::DTI;
}

void* nCaplink::cContentInviteAvailableUserInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cContentInviteAvailableUserInfo::DTI)->memAlloc(sz, align, ::nCaplink::cContentInviteAvailableUserInfo::DTI.mID);
}

void nCaplink::cContentInviteAvailableUserInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cContentInviteAvailableUserInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cContentInviteAvailableUserInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cContentInviteAvailableUserInfo;
}

const MtDTI& nCaplink::cContentInviteUserInfo::getDTI() const {
    return nCaplink::cContentInviteUserInfo::DTI;
}

void* nCaplink::cContentInviteUserInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cContentInviteUserInfo::DTI)->memAlloc(sz, align, ::nCaplink::cContentInviteUserInfo::DTI.mID);
}

void nCaplink::cContentInviteUserInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cContentInviteUserInfo::DTI)->memFree(p_addr);
}

nCaplink::cContentInviteUserInfo::cContentInviteUserInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR content_id, MT_CTSTR message, s8 alive, MT_CTSTR create_at) {
    mUniqueId[32] = 0;
    mUniqueId[24] = 0;
    mUniqueId[25] = 0;
    mUniqueId[26] = 0;
    mUniqueId[27] = 0;
    mUniqueId[28] = 0;
    mUniqueId[29] = 0;
    mUniqueId[30] = 0;
    mUniqueId[31] = 0;
    mUniqueId[16] = 0;
    mUniqueId[17] = 0;
    mUniqueId[18] = 0;
    mUniqueId[19] = 0;
    mUniqueId[20] = 0;
    mUniqueId[21] = 0;
    mUniqueId[22] = 0;
    mUniqueId[23] = 0;
    mUniqueId[8] = 0;
    mUniqueId[9] = 0;
    mUniqueId[10] = 0;
    mUniqueId[11] = 0;
    mUniqueId[12] = 0;
    mUniqueId[13] = 0;
    mUniqueId[14] = 0;
    mUniqueId[15] = 0;
    mUniqueId[0] = 0;
    mUniqueId[1] = 0;
    mUniqueId[2] = 0;
    mUniqueId[3] = 0;
    mUniqueId[4] = 0;
    mUniqueId[5] = 0;
    mUniqueId[6] = 0;
    mUniqueId[7] = 0;
    size_t t0 = ::strlen(unique_id);
    if (t0 <= 32ul) {
        ::memcpy(static_cast<void*>(&mUniqueId[0]), static_cast<const void*>(unique_id), t0);
        mNickname[80] = 0;
        mNickname[72] = 0;
        mNickname[73] = 0;
        mNickname[74] = 0;
        mNickname[75] = 0;
        mNickname[76] = 0;
        mNickname[77] = 0;
        mNickname[78] = 0;
        mNickname[79] = 0;
        mNickname[64] = 0;
        mNickname[65] = 0;
        mNickname[66] = 0;
        mNickname[67] = 0;
        mNickname[68] = 0;
        mNickname[69] = 0;
        mNickname[70] = 0;
        mNickname[71] = 0;
        mNickname[56] = 0;
        mNickname[57] = 0;
        mNickname[58] = 0;
        mNickname[59] = 0;
        mNickname[60] = 0;
        mNickname[61] = 0;
        mNickname[62] = 0;
        mNickname[63] = 0;
        mNickname[48] = 0;
        mNickname[49] = 0;
        mNickname[50] = 0;
        mNickname[51] = 0;
        mNickname[52] = 0;
        mNickname[53] = 0;
        mNickname[54] = 0;
        mNickname[55] = 0;
        mNickname[40] = 0;
        mNickname[41] = 0;
        mNickname[42] = 0;
        mNickname[43] = 0;
        mNickname[44] = 0;
        mNickname[45] = 0;
        mNickname[46] = 0;
        mNickname[47] = 0;
        mNickname[32] = 0;
        mNickname[33] = 0;
        mNickname[34] = 0;
        mNickname[35] = 0;
        mNickname[36] = 0;
        mNickname[37] = 0;
        mNickname[38] = 0;
        mNickname[39] = 0;
        mNickname[24] = 0;
        mNickname[25] = 0;
        mNickname[26] = 0;
        mNickname[27] = 0;
        mNickname[28] = 0;
        mNickname[29] = 0;
        mNickname[30] = 0;
        mNickname[31] = 0;
        mNickname[16] = 0;
        mNickname[17] = 0;
        mNickname[18] = 0;
        mNickname[19] = 0;
        mNickname[20] = 0;
        mNickname[21] = 0;
        mNickname[22] = 0;
        mNickname[23] = 0;
        mNickname[8] = 0;
        mNickname[9] = 0;
        mNickname[10] = 0;
        mNickname[11] = 0;
        mNickname[12] = 0;
        mNickname[13] = 0;
        mNickname[14] = 0;
        mNickname[15] = 0;
        mNickname[0] = 0;
        mNickname[1] = 0;
        mNickname[2] = 0;
        mNickname[3] = 0;
        mNickname[4] = 0;
        mNickname[5] = 0;
        mNickname[6] = 0;
        mNickname[7] = 0;
        size_t t1 = ::strlen(nickname);
        if (t1 <= 80ul) {
            ::memcpy(static_cast<void*>(&mNickname[0]), static_cast<const void*>(nickname), t1);
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            } else {
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            }
        } else {
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            } else {
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            }
        }
    } else {
        mNickname[80] = 0;
        mNickname[72] = 0;
        mNickname[73] = 0;
        mNickname[74] = 0;
        mNickname[75] = 0;
        mNickname[76] = 0;
        mNickname[77] = 0;
        mNickname[78] = 0;
        mNickname[79] = 0;
        mNickname[64] = 0;
        mNickname[65] = 0;
        mNickname[66] = 0;
        mNickname[67] = 0;
        mNickname[68] = 0;
        mNickname[69] = 0;
        mNickname[70] = 0;
        mNickname[71] = 0;
        mNickname[56] = 0;
        mNickname[57] = 0;
        mNickname[58] = 0;
        mNickname[59] = 0;
        mNickname[60] = 0;
        mNickname[61] = 0;
        mNickname[62] = 0;
        mNickname[63] = 0;
        mNickname[48] = 0;
        mNickname[49] = 0;
        mNickname[50] = 0;
        mNickname[51] = 0;
        mNickname[52] = 0;
        mNickname[53] = 0;
        mNickname[54] = 0;
        mNickname[55] = 0;
        mNickname[40] = 0;
        mNickname[41] = 0;
        mNickname[42] = 0;
        mNickname[43] = 0;
        mNickname[44] = 0;
        mNickname[45] = 0;
        mNickname[46] = 0;
        mNickname[47] = 0;
        mNickname[32] = 0;
        mNickname[33] = 0;
        mNickname[34] = 0;
        mNickname[35] = 0;
        mNickname[36] = 0;
        mNickname[37] = 0;
        mNickname[38] = 0;
        mNickname[39] = 0;
        mNickname[24] = 0;
        mNickname[25] = 0;
        mNickname[26] = 0;
        mNickname[27] = 0;
        mNickname[28] = 0;
        mNickname[29] = 0;
        mNickname[30] = 0;
        mNickname[31] = 0;
        mNickname[16] = 0;
        mNickname[17] = 0;
        mNickname[18] = 0;
        mNickname[19] = 0;
        mNickname[20] = 0;
        mNickname[21] = 0;
        mNickname[22] = 0;
        mNickname[23] = 0;
        mNickname[8] = 0;
        mNickname[9] = 0;
        mNickname[10] = 0;
        mNickname[11] = 0;
        mNickname[12] = 0;
        mNickname[13] = 0;
        mNickname[14] = 0;
        mNickname[15] = 0;
        mNickname[0] = 0;
        mNickname[1] = 0;
        mNickname[2] = 0;
        mNickname[3] = 0;
        mNickname[4] = 0;
        mNickname[5] = 0;
        mNickname[6] = 0;
        mNickname[7] = 0;
        size_t t1 = ::strlen(nickname);
        if (t1 <= 80ul) {
            ::memcpy(static_cast<void*>(&mNickname[0]), static_cast<const void*>(nickname), t1);
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            } else {
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            }
        } else {
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            } else {
                mContentId[32] = 0;
                mContentId[24] = 0;
                mContentId[25] = 0;
                mContentId[26] = 0;
                mContentId[27] = 0;
                mContentId[28] = 0;
                mContentId[29] = 0;
                mContentId[30] = 0;
                mContentId[31] = 0;
                mContentId[16] = 0;
                mContentId[17] = 0;
                mContentId[18] = 0;
                mContentId[19] = 0;
                mContentId[20] = 0;
                mContentId[21] = 0;
                mContentId[22] = 0;
                mContentId[23] = 0;
                mContentId[8] = 0;
                mContentId[9] = 0;
                mContentId[10] = 0;
                mContentId[11] = 0;
                mContentId[12] = 0;
                mContentId[13] = 0;
                mContentId[14] = 0;
                mContentId[15] = 0;
                mContentId[0] = 0;
                mContentId[1] = 0;
                mContentId[2] = 0;
                mContentId[3] = 0;
                mContentId[4] = 0;
                mContentId[5] = 0;
                mContentId[6] = 0;
                mContentId[7] = 0;
                size_t t3 = ::strlen(content_id);
                if (t3 <= 32ul) {
                    ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t3);
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                } else {
                    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                    size_t t4 = ::strlen(message);
                    if (t4 <= 512ul) {
                        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t4);
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    } else {
                        mAlive = alive;
                        mCreateAt[20] = 0;
                        mCreateAt[16] = 0;
                        mCreateAt[17] = 0;
                        mCreateAt[18] = 0;
                        mCreateAt[19] = 0;
                        mCreateAt[8] = 0;
                        mCreateAt[9] = 0;
                        mCreateAt[10] = 0;
                        mCreateAt[11] = 0;
                        mCreateAt[12] = 0;
                        mCreateAt[13] = 0;
                        mCreateAt[14] = 0;
                        mCreateAt[15] = 0;
                        mCreateAt[0] = 0;
                        mCreateAt[1] = 0;
                        mCreateAt[2] = 0;
                        mCreateAt[3] = 0;
                        mCreateAt[4] = 0;
                        mCreateAt[5] = 0;
                        mCreateAt[6] = 0;
                        mCreateAt[7] = 0;
                        size_t t5 = ::strlen(create_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mCreateAt[0]), static_cast<const void*>(create_at), t5);
                        }
                    }
                }
            }
        }
    }
}

MtObject* nCaplink::cContentInviteUserInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cContentInviteUserInfo;
}

const MtDTI& nCaplink::cContentTagInfo::getDTI() const {
    return nCaplink::cContentTagInfo::DTI;
}

void* nCaplink::cContentTagInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cContentTagInfo::DTI)->memAlloc(sz, align, ::nCaplink::cContentTagInfo::DTI.mID);
}

MtObject* nCaplink::cContentTagInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cContentTagInfo;
}

const MtDTI& nCaplink::cFreeTagAliveInfo::getDTI() const {
    return nCaplink::cFreeTagAliveInfo::DTI;
}

void* nCaplink::cFreeTagAliveInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cFreeTagAliveInfo::DTI)->memAlloc(sz, align, ::nCaplink::cFreeTagAliveInfo::DTI.mID);
}

void nCaplink::cFreeTagAliveInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cFreeTagAliveInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cFreeTagAliveInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cFreeTagAliveInfo;
}

const MtDTI& nCaplink::cFreeTagInfo::getDTI() const {
    return nCaplink::cFreeTagInfo::DTI;
}

void* nCaplink::cFreeTagInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cFreeTagInfo::DTI)->memAlloc(sz, align, ::nCaplink::cFreeTagInfo::DTI.mID);
}

MtObject* nCaplink::cFreeTagInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cFreeTagInfo;
}

const MtDTI& nCaplink::cFriendEntryInfo::getDTI() const {
    return nCaplink::cFriendEntryInfo::DTI;
}

void* nCaplink::cFriendEntryInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cFriendEntryInfo::DTI)->memAlloc(sz, align, ::nCaplink::cFriendEntryInfo::DTI.mID);
}

nCaplink::cFriendEntryInfo::cFriendEntryInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR message, s32 status, MT_CTSTR request_at, MT_CTSTR update_at) {
    mUniqueId[32] = 0;
    mUniqueId[24] = 0;
    mUniqueId[25] = 0;
    mUniqueId[26] = 0;
    mUniqueId[27] = 0;
    mUniqueId[28] = 0;
    mUniqueId[29] = 0;
    mUniqueId[30] = 0;
    mUniqueId[31] = 0;
    mUniqueId[16] = 0;
    mUniqueId[17] = 0;
    mUniqueId[18] = 0;
    mUniqueId[19] = 0;
    mUniqueId[20] = 0;
    mUniqueId[21] = 0;
    mUniqueId[22] = 0;
    mUniqueId[23] = 0;
    mUniqueId[8] = 0;
    mUniqueId[9] = 0;
    mUniqueId[10] = 0;
    mUniqueId[11] = 0;
    mUniqueId[12] = 0;
    mUniqueId[13] = 0;
    mUniqueId[14] = 0;
    mUniqueId[15] = 0;
    mUniqueId[0] = 0;
    mUniqueId[1] = 0;
    mUniqueId[2] = 0;
    mUniqueId[3] = 0;
    mUniqueId[4] = 0;
    mUniqueId[5] = 0;
    mUniqueId[6] = 0;
    mUniqueId[7] = 0;
    size_t t0 = ::strlen(unique_id);
    if (t0 <= 32ul) {
        ::memcpy(static_cast<void*>(&mUniqueId[0]), static_cast<const void*>(unique_id), t0);
        mNickname[80] = 0;
        mNickname[72] = 0;
        mNickname[73] = 0;
        mNickname[74] = 0;
        mNickname[75] = 0;
        mNickname[76] = 0;
        mNickname[77] = 0;
        mNickname[78] = 0;
        mNickname[79] = 0;
        mNickname[64] = 0;
        mNickname[65] = 0;
        mNickname[66] = 0;
        mNickname[67] = 0;
        mNickname[68] = 0;
        mNickname[69] = 0;
        mNickname[70] = 0;
        mNickname[71] = 0;
        mNickname[56] = 0;
        mNickname[57] = 0;
        mNickname[58] = 0;
        mNickname[59] = 0;
        mNickname[60] = 0;
        mNickname[61] = 0;
        mNickname[62] = 0;
        mNickname[63] = 0;
        mNickname[48] = 0;
        mNickname[49] = 0;
        mNickname[50] = 0;
        mNickname[51] = 0;
        mNickname[52] = 0;
        mNickname[53] = 0;
        mNickname[54] = 0;
        mNickname[55] = 0;
        mNickname[40] = 0;
        mNickname[41] = 0;
        mNickname[42] = 0;
        mNickname[43] = 0;
        mNickname[44] = 0;
        mNickname[45] = 0;
        mNickname[46] = 0;
        mNickname[47] = 0;
        mNickname[32] = 0;
        mNickname[33] = 0;
        mNickname[34] = 0;
        mNickname[35] = 0;
        mNickname[36] = 0;
        mNickname[37] = 0;
        mNickname[38] = 0;
        mNickname[39] = 0;
        mNickname[24] = 0;
        mNickname[25] = 0;
        mNickname[26] = 0;
        mNickname[27] = 0;
        mNickname[28] = 0;
        mNickname[29] = 0;
        mNickname[30] = 0;
        mNickname[31] = 0;
        mNickname[16] = 0;
        mNickname[17] = 0;
        mNickname[18] = 0;
        mNickname[19] = 0;
        mNickname[20] = 0;
        mNickname[21] = 0;
        mNickname[22] = 0;
        mNickname[23] = 0;
        mNickname[8] = 0;
        mNickname[9] = 0;
        mNickname[10] = 0;
        mNickname[11] = 0;
        mNickname[12] = 0;
        mNickname[13] = 0;
        mNickname[14] = 0;
        mNickname[15] = 0;
        mNickname[0] = 0;
        mNickname[1] = 0;
        mNickname[2] = 0;
        mNickname[3] = 0;
        mNickname[4] = 0;
        mNickname[5] = 0;
        mNickname[6] = 0;
        mNickname[7] = 0;
        size_t t1 = ::strlen(nickname);
        if (t1 <= 80ul) {
            ::memcpy(static_cast<void*>(&mNickname[0]), static_cast<const void*>(nickname), t1);
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        } else {
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        }
    } else {
        mNickname[80] = 0;
        mNickname[72] = 0;
        mNickname[73] = 0;
        mNickname[74] = 0;
        mNickname[75] = 0;
        mNickname[76] = 0;
        mNickname[77] = 0;
        mNickname[78] = 0;
        mNickname[79] = 0;
        mNickname[64] = 0;
        mNickname[65] = 0;
        mNickname[66] = 0;
        mNickname[67] = 0;
        mNickname[68] = 0;
        mNickname[69] = 0;
        mNickname[70] = 0;
        mNickname[71] = 0;
        mNickname[56] = 0;
        mNickname[57] = 0;
        mNickname[58] = 0;
        mNickname[59] = 0;
        mNickname[60] = 0;
        mNickname[61] = 0;
        mNickname[62] = 0;
        mNickname[63] = 0;
        mNickname[48] = 0;
        mNickname[49] = 0;
        mNickname[50] = 0;
        mNickname[51] = 0;
        mNickname[52] = 0;
        mNickname[53] = 0;
        mNickname[54] = 0;
        mNickname[55] = 0;
        mNickname[40] = 0;
        mNickname[41] = 0;
        mNickname[42] = 0;
        mNickname[43] = 0;
        mNickname[44] = 0;
        mNickname[45] = 0;
        mNickname[46] = 0;
        mNickname[47] = 0;
        mNickname[32] = 0;
        mNickname[33] = 0;
        mNickname[34] = 0;
        mNickname[35] = 0;
        mNickname[36] = 0;
        mNickname[37] = 0;
        mNickname[38] = 0;
        mNickname[39] = 0;
        mNickname[24] = 0;
        mNickname[25] = 0;
        mNickname[26] = 0;
        mNickname[27] = 0;
        mNickname[28] = 0;
        mNickname[29] = 0;
        mNickname[30] = 0;
        mNickname[31] = 0;
        mNickname[16] = 0;
        mNickname[17] = 0;
        mNickname[18] = 0;
        mNickname[19] = 0;
        mNickname[20] = 0;
        mNickname[21] = 0;
        mNickname[22] = 0;
        mNickname[23] = 0;
        mNickname[8] = 0;
        mNickname[9] = 0;
        mNickname[10] = 0;
        mNickname[11] = 0;
        mNickname[12] = 0;
        mNickname[13] = 0;
        mNickname[14] = 0;
        mNickname[15] = 0;
        mNickname[0] = 0;
        mNickname[1] = 0;
        mNickname[2] = 0;
        mNickname[3] = 0;
        mNickname[4] = 0;
        mNickname[5] = 0;
        mNickname[6] = 0;
        mNickname[7] = 0;
        size_t t1 = ::strlen(nickname);
        if (t1 <= 80ul) {
            ::memcpy(static_cast<void*>(&mNickname[0]), static_cast<const void*>(nickname), t1);
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        } else {
            ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
            size_t t2 = ::strlen(icon);
            if (t2 <= 256ul) {
                ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t2);
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            } else {
                ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
                size_t t3 = ::strlen(message);
                if (t3 <= 512ul) {
                    ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t3);
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                } else {
                    mStatus = status;
                    mRequestAt[20] = 0;
                    mRequestAt[16] = 0;
                    mRequestAt[17] = 0;
                    mRequestAt[18] = 0;
                    mRequestAt[19] = 0;
                    mRequestAt[8] = 0;
                    mRequestAt[9] = 0;
                    mRequestAt[10] = 0;
                    mRequestAt[11] = 0;
                    mRequestAt[12] = 0;
                    mRequestAt[13] = 0;
                    mRequestAt[14] = 0;
                    mRequestAt[15] = 0;
                    mRequestAt[0] = 0;
                    mRequestAt[1] = 0;
                    mRequestAt[2] = 0;
                    mRequestAt[3] = 0;
                    mRequestAt[4] = 0;
                    mRequestAt[5] = 0;
                    mRequestAt[6] = 0;
                    mRequestAt[7] = 0;
                    size_t t4 = ::strlen(request_at);
                    if (t4 <= 20ul) {
                        ::memcpy(static_cast<void*>(&mRequestAt[0]), static_cast<const void*>(request_at), t4);
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    } else {
                        mUpdatedAt[20] = 0;
                        mUpdatedAt[16] = 0;
                        mUpdatedAt[17] = 0;
                        mUpdatedAt[18] = 0;
                        mUpdatedAt[19] = 0;
                        mUpdatedAt[8] = 0;
                        mUpdatedAt[9] = 0;
                        mUpdatedAt[10] = 0;
                        mUpdatedAt[11] = 0;
                        mUpdatedAt[12] = 0;
                        mUpdatedAt[13] = 0;
                        mUpdatedAt[14] = 0;
                        mUpdatedAt[15] = 0;
                        mUpdatedAt[0] = 0;
                        mUpdatedAt[1] = 0;
                        mUpdatedAt[2] = 0;
                        mUpdatedAt[3] = 0;
                        mUpdatedAt[4] = 0;
                        mUpdatedAt[5] = 0;
                        mUpdatedAt[6] = 0;
                        mUpdatedAt[7] = 0;
                        size_t t5 = ::strlen(update_at);
                        if (t5 <= 20ul) {
                            ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t5);
                        }
                    }
                }
            }
        }
    }
}

MtObject* nCaplink::cFriendEntryInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cFriendEntryInfo;
}

const MtDTI& nCaplink::cFriendInfo::getDTI() const {
    return nCaplink::cFriendInfo::DTI;
}

void* nCaplink::cFriendInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cFriendInfo::DTI)->memAlloc(sz, align, ::nCaplink::cFriendInfo::DTI.mID);
}

nCaplink::cFriendInfo::cFriendInfo(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR labelname, MT_CTSTR memo, MT_CTSTR icon, MT_CTSTR comment, MT_CTSTR accordat, MT_CTSTR updateat, s8 privacy, s8 attribute, s8 alive) : nCaplink::cUserBaseInfo(unique_id, nickname, icon, "") {
    MtMemory::set(mLabelname, 0, sizeof(mLabelname));
    if (strlen(labelname) < sizeof(mLabelname)) {
        MtMemory::copy(mLabelname, labelname, strlen(labelname));
    }
    MtMemory::set(mMemo, 0, sizeof(mMemo));
    if (strlen(memo) < sizeof(mMemo)) {
        MtMemory::copy(mMemo, memo, strlen(memo));
    }
    MtMemory::set(mComment, 0, sizeof(mComment));
    if (strlen(comment) < sizeof(mComment)) {
        MtMemory::copy(mComment, comment, strlen(comment));
    }
    MtMemory::set(mAccordAt, 0, sizeof(mAccordAt));
    if (strlen(accordat) < sizeof(mAccordAt)) {
        MtMemory::copy(mAccordAt, accordat, strlen(accordat));
    }
    MtMemory::set(mUpdatedAt, 0, sizeof(mUpdatedAt));
    if (strlen(updateat) < sizeof(mUpdatedAt)) {
        MtMemory::copy(mUpdatedAt, updateat, strlen(updateat));
    }
    mPrivacy = privacy;
    mAttribute = attribute;
    mAlive = alive;
}

MtObject* nCaplink::cFriendInfo::MyDTI::newInstance() const {
    return new (16u) nCaplink::cFriendInfo;
}

const MtDTI& nCaplink::cIgnoreUserInfo::getDTI() const {
    return nCaplink::cIgnoreUserInfo::DTI;
}

void* nCaplink::cIgnoreUserInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cIgnoreUserInfo::DTI)->memAlloc(sz, align, ::nCaplink::cIgnoreUserInfo::DTI.mID);
}

MtObject* nCaplink::cIgnoreUserInfo::MyDTI::newInstance() const {
    return new (16u) nCaplink::cIgnoreUserInfo;
}

const MtDTI& nCaplink::cNotifyAppInfo::getDTI() const {
    return nCaplink::cNotifyAppInfo::DTI;
}

void* nCaplink::cNotifyAppInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cNotifyAppInfo::DTI)->memAlloc(sz, align, ::nCaplink::cNotifyAppInfo::DTI.mID);
}

nCaplink::cNotifyAppInfo::cNotifyAppInfo(s32 notify_id, MT_CTSTR content_id, MT_CTSTR message, MT_CTSTR param, MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, s32 notify_type, s32 view_type, MT_CTSTR update_at) {
    mNotifyId = notify_id;
    mContentId[32] = 0;
    mContentId[24] = 0;
    mContentId[25] = 0;
    mContentId[26] = 0;
    mContentId[27] = 0;
    mContentId[28] = 0;
    mContentId[29] = 0;
    mContentId[30] = 0;
    mContentId[31] = 0;
    mContentId[16] = 0;
    mContentId[17] = 0;
    mContentId[18] = 0;
    mContentId[19] = 0;
    mContentId[20] = 0;
    mContentId[21] = 0;
    mContentId[22] = 0;
    mContentId[23] = 0;
    mContentId[8] = 0;
    mContentId[9] = 0;
    mContentId[10] = 0;
    mContentId[11] = 0;
    mContentId[12] = 0;
    mContentId[13] = 0;
    mContentId[14] = 0;
    mContentId[15] = 0;
    mContentId[0] = 0;
    mContentId[1] = 0;
    mContentId[2] = 0;
    mContentId[3] = 0;
    mContentId[4] = 0;
    mContentId[5] = 0;
    mContentId[6] = 0;
    mContentId[7] = 0;
    size_t t0 = ::strlen(content_id);
    if (t0 <= 32ul) {
        ::memcpy(static_cast<void*>(&mContentId[0]), static_cast<const void*>(content_id), t0);
    }
    ::memset(static_cast<void*>(&mMessage[0]), 0, 513ul);
    size_t t1 = ::strlen(message);
    if (t1 <= 512ul) {
        ::memcpy(static_cast<void*>(&mMessage[0]), static_cast<const void*>(message), t1);
    }
    ::memset(static_cast<void*>(&mParam[0]), 0, 513ul);
    size_t t2 = ::strlen(param);
    if (t2 <= 512ul) {
        ::memcpy(static_cast<void*>(&mParam[0]), static_cast<const void*>(param), t2);
    }
    mUniqueId[32] = 0;
    mUniqueId[24] = 0;
    mUniqueId[25] = 0;
    mUniqueId[26] = 0;
    mUniqueId[27] = 0;
    mUniqueId[28] = 0;
    mUniqueId[29] = 0;
    mUniqueId[30] = 0;
    mUniqueId[31] = 0;
    mUniqueId[16] = 0;
    mUniqueId[17] = 0;
    mUniqueId[18] = 0;
    mUniqueId[19] = 0;
    mUniqueId[20] = 0;
    mUniqueId[21] = 0;
    mUniqueId[22] = 0;
    mUniqueId[23] = 0;
    mUniqueId[8] = 0;
    mUniqueId[9] = 0;
    mUniqueId[10] = 0;
    mUniqueId[11] = 0;
    mUniqueId[12] = 0;
    mUniqueId[13] = 0;
    mUniqueId[14] = 0;
    mUniqueId[15] = 0;
    mUniqueId[0] = 0;
    mUniqueId[1] = 0;
    mUniqueId[2] = 0;
    mUniqueId[3] = 0;
    mUniqueId[4] = 0;
    mUniqueId[5] = 0;
    mUniqueId[6] = 0;
    mUniqueId[7] = 0;
    size_t t3 = ::strlen(unique_id);
    if (t3 <= 32ul) {
        ::memcpy(static_cast<void*>(&mUniqueId[0]), static_cast<const void*>(unique_id), t3);
    }
    mNickname[80] = 0;
    mNickname[72] = 0;
    mNickname[73] = 0;
    mNickname[74] = 0;
    mNickname[75] = 0;
    mNickname[76] = 0;
    mNickname[77] = 0;
    mNickname[78] = 0;
    mNickname[79] = 0;
    mNickname[64] = 0;
    mNickname[65] = 0;
    mNickname[66] = 0;
    mNickname[67] = 0;
    mNickname[68] = 0;
    mNickname[69] = 0;
    mNickname[70] = 0;
    mNickname[71] = 0;
    mNickname[56] = 0;
    mNickname[57] = 0;
    mNickname[58] = 0;
    mNickname[59] = 0;
    mNickname[60] = 0;
    mNickname[61] = 0;
    mNickname[62] = 0;
    mNickname[63] = 0;
    mNickname[48] = 0;
    mNickname[49] = 0;
    mNickname[50] = 0;
    mNickname[51] = 0;
    mNickname[52] = 0;
    mNickname[53] = 0;
    mNickname[54] = 0;
    mNickname[55] = 0;
    mNickname[40] = 0;
    mNickname[41] = 0;
    mNickname[42] = 0;
    mNickname[43] = 0;
    mNickname[44] = 0;
    mNickname[45] = 0;
    mNickname[46] = 0;
    mNickname[47] = 0;
    mNickname[32] = 0;
    mNickname[33] = 0;
    mNickname[34] = 0;
    mNickname[35] = 0;
    mNickname[36] = 0;
    mNickname[37] = 0;
    mNickname[38] = 0;
    mNickname[39] = 0;
    mNickname[24] = 0;
    mNickname[25] = 0;
    mNickname[26] = 0;
    mNickname[27] = 0;
    mNickname[28] = 0;
    mNickname[29] = 0;
    mNickname[30] = 0;
    mNickname[31] = 0;
    mNickname[16] = 0;
    mNickname[17] = 0;
    mNickname[18] = 0;
    mNickname[19] = 0;
    mNickname[20] = 0;
    mNickname[21] = 0;
    mNickname[22] = 0;
    mNickname[23] = 0;
    mNickname[8] = 0;
    mNickname[9] = 0;
    mNickname[10] = 0;
    mNickname[11] = 0;
    mNickname[12] = 0;
    mNickname[13] = 0;
    mNickname[14] = 0;
    mNickname[15] = 0;
    mNickname[0] = 0;
    mNickname[1] = 0;
    mNickname[2] = 0;
    mNickname[3] = 0;
    mNickname[4] = 0;
    mNickname[5] = 0;
    mNickname[6] = 0;
    mNickname[7] = 0;
    size_t t4 = ::strlen(nickname);
    if (t4 <= 80ul) {
        ::memcpy(static_cast<void*>(&mNickname[0]), static_cast<const void*>(nickname), t4);
    }
    ::memset(static_cast<void*>(&mIcon[0]), 0, 257ul);
    size_t t5 = ::strlen(icon);
    if (t5 <= 256ul) {
        ::memcpy(static_cast<void*>(&mIcon[0]), static_cast<const void*>(icon), t5);
    }
    mNotifyType = notify_type;
    mViewType = view_type;
    mUpdatedAt[20] = 0;
    mUpdatedAt[16] = 0;
    mUpdatedAt[17] = 0;
    mUpdatedAt[18] = 0;
    mUpdatedAt[19] = 0;
    mUpdatedAt[8] = 0;
    mUpdatedAt[9] = 0;
    mUpdatedAt[10] = 0;
    mUpdatedAt[11] = 0;
    mUpdatedAt[12] = 0;
    mUpdatedAt[13] = 0;
    mUpdatedAt[14] = 0;
    mUpdatedAt[15] = 0;
    mUpdatedAt[0] = 0;
    mUpdatedAt[1] = 0;
    mUpdatedAt[2] = 0;
    mUpdatedAt[3] = 0;
    mUpdatedAt[4] = 0;
    mUpdatedAt[5] = 0;
    mUpdatedAt[6] = 0;
    mUpdatedAt[7] = 0;
    size_t t6 = ::strlen(update_at);
    if (t6 <= 20ul) {
        ::memcpy(static_cast<void*>(&mUpdatedAt[0]), static_cast<const void*>(update_at), t6);
    }
}

MtObject* nCaplink::cNotifyAppInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cNotifyAppInfo;
}

const MtDTI& nCaplink::cResourceInfo::getDTI() const {
    return nCaplink::cResourceInfo::DTI;
}

void* nCaplink::cResourceInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cResourceInfo::DTI)->memAlloc(sz, align, ::nCaplink::cResourceInfo::DTI.mID);
}

MtObject* nCaplink::cResourceInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cResourceInfo;
}

const MtDTI& nCaplink::cTagInfo::getDTI() const {
    return nCaplink::cTagInfo::DTI;
}

void* nCaplink::cTagInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cTagInfo::DTI)->memAlloc(sz, align, ::nCaplink::cTagInfo::DTI.mID);
}

void nCaplink::cTagInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cTagInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cTagInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cTagInfo;
}

const MtDTI& nCaplink::cTagVisibleInfo::getDTI() const {
    return nCaplink::cTagVisibleInfo::DTI;
}

void* nCaplink::cTagVisibleInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cTagVisibleInfo::DTI)->memAlloc(sz, align, ::nCaplink::cTagVisibleInfo::DTI.mID);
}

MtObject* nCaplink::cTagVisibleInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cTagVisibleInfo;
}

const MtDTI& nCaplink::cTimelinePostCommentInfo::getDTI() const {
    return nCaplink::cTimelinePostCommentInfo::DTI;
}

MtObject* nCaplink::cTimelinePostCommentInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cTimelinePostCommentInfo;
}

const MtDTI& nCaplink::cTimelinePostInfo::getDTI() const {
    return nCaplink::cTimelinePostInfo::DTI;
}

MtObject* nCaplink::cTimelinePostInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cTimelinePostInfo;
}

const MtDTI& nCaplink::cTimelinePostLikeInfo::getDTI() const {
    return nCaplink::cTimelinePostLikeInfo::DTI;
}

MtObject* nCaplink::cTimelinePostLikeInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cTimelinePostLikeInfo;
}

const MtDTI& nCaplink::cUserBaseInfo::getDTI() const {
    return nCaplink::cUserBaseInfo::DTI;
}

void* nCaplink::cUserBaseInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cUserBaseInfo::DTI)->memAlloc(sz, align, ::nCaplink::cUserBaseInfo::DTI.mID);
}

void nCaplink::cUserBaseInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cUserBaseInfo::DTI)->memFree(p_addr);
}

MtObject* nCaplink::cUserBaseInfo::MyDTI::newInstance() const {
    return new (16u) nCaplink::cUserBaseInfo;
}

const MtDTI& nCaplink::cUserContentInfo::getDTI() const {
    return nCaplink::cUserContentInfo::DTI;
}

void* nCaplink::cUserContentInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cUserContentInfo::DTI)->memAlloc(sz, align, ::nCaplink::cUserContentInfo::DTI.mID);
}

MtObject* nCaplink::cUserContentInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cUserContentInfo;
}

const MtDTI& nCaplink::cUserProfile::getDTI() const {
    return nCaplink::cUserProfile::DTI;
}

void nCaplink::cUserProfile::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::cUserProfile::DTI)->memFree(p_addr);
}

nCaplink::cUserProfile::cUserProfile(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR icon_s, MT_CTSTR comment, s32 timeline_skin_id, MT_CTSTR timeline_skin_url, s32 profile_skin_id, MT_CTSTR profile_skin_url, s32 content_total, s8 timeline_privacy, s8 profile_privacy, s8 captalk_privacy, s8 find_srearch, s32 friends_total, s32 tags_total, s32 friend_tags_total, s32 ignores_total) : nCaplink::cUserBaseInfo(unique_id, nickname, icon, icon_s) {
    MtMemory::set(mComment, 0, sizeof(mComment));
    if (strlen(comment) < sizeof(mComment)) {
        MtMemory::copy(mComment, comment, strlen(comment));
    }
    mTimelineSkinId = timeline_skin_id;
    MtMemory::set(mTimelineSkinUrl, 0, sizeof(mTimelineSkinUrl));
    if (strlen(timeline_skin_url) < sizeof(mTimelineSkinUrl)) {
        MtMemory::copy(mTimelineSkinUrl, timeline_skin_url, strlen(timeline_skin_url));
    }
    mProfileSkinId = profile_skin_id;
    MtMemory::set(mProfileSkinUrl, 0, sizeof(mProfileSkinUrl));
    if (strlen(profile_skin_url) < sizeof(mProfileSkinUrl)) {
        MtMemory::copy(mProfileSkinUrl, profile_skin_url, strlen(profile_skin_url));
    }
    mContentTotal = content_total;
    mTimelinePrivacy = timeline_privacy;
    mProfilePrivacy = profile_privacy;
    mCaptalkPrivacy = captalk_privacy;
    mFindSearch = find_srearch;
    mFriendsTotal = friends_total;
    mTagsTotal = tags_total;
    mFriendTagsTotal = friend_tags_total;
    mIgnoresTotal = ignores_total;
}

MtObject* nCaplink::cUserProfile::MyDTI::newInstance() const {
    return new (16u) nCaplink::cUserProfile;
}

const MtDTI& nCaplink::cWebsocketServerInfo::getDTI() const {
    return nCaplink::cWebsocketServerInfo::DTI;
}

void* nCaplink::cWebsocketServerInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cWebsocketServerInfo::DTI)->memAlloc(sz, align, ::nCaplink::cWebsocketServerInfo::DTI.mID);
}

MtObject* nCaplink::cWebsocketServerInfo::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::cWebsocketServerInfo;
}

inline nCaplink::cUserBaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cUserBaseInfo::MyDTI nCaplink::cUserBaseInfo::DTI("cUserBaseInfo", &::MtObject::DTI, 640ul, 0u, 0u);

inline nCaplink::cUserProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cUserProfile::MyDTI nCaplink::cUserProfile::DTI("cUserProfile", &::nCaplink::cUserBaseInfo::DTI, 1704ul, 0u, 0u);

inline nCaplink::cFriendInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cFriendInfo::MyDTI nCaplink::cFriendInfo::DTI("cFriendInfo", &::nCaplink::cUserBaseInfo::DTI, 1968ul, 0u, 0u);

inline nCaplink::cFriendEntryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cFriendEntryInfo::MyDTI nCaplink::cFriendEntryInfo::DTI("cFriendEntryInfo", &::MtObject::DTI, 944ul, 0u, 0u);

inline nCaplink::cIgnoreUserInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cIgnoreUserInfo::MyDTI nCaplink::cIgnoreUserInfo::DTI("cIgnoreUserInfo", &::nCaplink::cUserBaseInfo::DTI, 1176ul, 0u, 0u);

inline nCaplink::cUserContentInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cUserContentInfo::MyDTI nCaplink::cUserContentInfo::DTI("cUserContentInfo", &::MtObject::DTI, 1072ul, 0u, 0u);

inline nCaplink::cContentTagInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cContentTagInfo::MyDTI nCaplink::cContentTagInfo::DTI("cContentTagInfo", &::MtObject::DTI, 584ul, 0u, 0u);

inline nCaplink::cTagInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cTagInfo::MyDTI nCaplink::cTagInfo::DTI("cTagInfo", &::MtObject::DTI, 96ul, 0u, 0u);

inline nCaplink::cTagVisibleInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cTagVisibleInfo::MyDTI nCaplink::cTagVisibleInfo::DTI("cTagVisibleInfo", &::MtObject::DTI, 96ul, 0u, 0u);

inline nCaplink::cContentInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cContentInfo::MyDTI nCaplink::cContentInfo::DTI("cContentInfo", &::MtObject::DTI, 1928ul, 0u, 0u);

inline nCaplink::cContentInviteAvailableUserInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cContentInviteAvailableUserInfo::MyDTI nCaplink::cContentInviteAvailableUserInfo::DTI("cContentInviteAvailableUserInfo", &::MtObject::DTI, 384ul, 0u, 0u);

inline nCaplink::cContentInviteUserInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cContentInviteUserInfo::MyDTI nCaplink::cContentInviteUserInfo::DTI("cContentInviteUserInfo", &::MtObject::DTI, 952ul, 0u, 0u);

inline nCaplink::cAchievementExtendedInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cAchievementExtendedInfo::MyDTI nCaplink::cAchievementExtendedInfo::DTI("cAchievementExtendedInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline nCaplink::cAchievementListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cAchievementListInfo::MyDTI nCaplink::cAchievementListInfo::DTI("cAchievementListInfo", &::MtObject::DTI, 1096ul, 0u, 0u);

inline nCaplink::cAchievementRewardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cAchievementRewardInfo::MyDTI nCaplink::cAchievementRewardInfo::DTI("cAchievementRewardInfo", &::MtObject::DTI, 80ul, 0u, 0u);

inline nCaplink::cAchievementRelationInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cAchievementRelationInfo::MyDTI nCaplink::cAchievementRelationInfo::DTI("cAchievementRelationInfo", &::MtObject::DTI, 2192ul, 0u, 0u);

inline nCaplink::cFreeTagInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cFreeTagInfo::MyDTI nCaplink::cFreeTagInfo::DTI("cFreeTagInfo", &::MtObject::DTI, 72ul, 0u, 0u);

inline nCaplink::cFreeTagAliveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cFreeTagAliveInfo::MyDTI nCaplink::cFreeTagAliveInfo::DTI("cFreeTagAliveInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline nCaplink::cChatUserInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cChatUserInfo::MyDTI nCaplink::cChatUserInfo::DTI("cChatUserInfo", &::MtObject::DTI, 6112ul, 0u, 0u);

inline nCaplink::cChatGroupInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cChatGroupInfo::MyDTI nCaplink::cChatGroupInfo::DTI("cChatGroupInfo", &::MtObject::DTI, 1672ul, 0u, 0u);

inline nCaplink::cTimelinePostInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cTimelinePostInfo::MyDTI nCaplink::cTimelinePostInfo::DTI("cTimelinePostInfo", &::MtObject::DTI, 144ul, 0u, 0u);

inline nCaplink::cTimelinePostLikeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cTimelinePostLikeInfo::MyDTI nCaplink::cTimelinePostLikeInfo::DTI("cTimelinePostLikeInfo", &::MtObject::DTI, 48ul, 0u, 0u);

inline nCaplink::cTimelinePostCommentInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cTimelinePostCommentInfo::MyDTI nCaplink::cTimelinePostCommentInfo::DTI("cTimelinePostCommentInfo", &::MtObject::DTI, 64ul, 0u, 0u);

inline nCaplink::cResourceInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cResourceInfo::MyDTI nCaplink::cResourceInfo::DTI("cResourceInfo", &::MtObject::DTI, 360ul, 0u, 0u);

inline nCaplink::cNotifyAppInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cNotifyAppInfo::MyDTI nCaplink::cNotifyAppInfo::DTI("cNotifyAppInfo", &::MtObject::DTI, 1480ul, 0u, 0u);

inline nCaplink::cWebsocketServerInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::cWebsocketServerInfo::MyDTI nCaplink::cWebsocketServerInfo::DTI("cWebsocketServerInfo", &::MtObject::DTI, 304ul, 0u, 0u);

inline void* nCaplink::cUserProfile::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nCaplink::cUserProfile::DTI)->memAlloc(sz, align, ::nCaplink::cUserProfile::DTI.getID());
}

