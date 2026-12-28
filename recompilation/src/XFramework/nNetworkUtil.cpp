// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetRanking.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nNetwork::SearchKeyPtr::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::SearchKeyPtr;
}

void nNetwork::SearchKeyPtr::createProperty(MtPropertyList& s) {
    if (mpKey == nullptr) {
        return;
    }
    s << ::MtProperty(static_cast<MtObject*>(this), "Type", &mpKey->mType, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Value", &mpKey->mInt32, 0u, 0u);
}

MtObject* nNetwork::SearchKeyListPtr::MyDTI::newInstance() const {
    return new (16) nNetwork::SearchKeyListPtr;
}

void nNetwork::SearchKeyListPtr::init(MtNetSessionInfo::SearchKeyList& list) {
    mpSearchKeyList = &list;
    mList[0].mpKey = &list.mSearchKey[0];
    mList[1].mpKey = &list.mSearchKey[1];
    mList[2].mpKey = &list.mSearchKey[2];
    mList[3].mpKey = &list.mSearchKey[3];
    mList[4].mpKey = &list.mSearchKey[4];
    mList[5].mpKey = &list.mSearchKey[5];
    mList[6].mpKey = &list.mSearchKey[6];
    mList[7].mpKey = &list.mSearchKey[7];
}

void nNetwork::SearchKeyListPtr::createProperty(MtPropertyList& s) {
    if (mpSearchKeyList == nullptr) {
        return;
    }
    s << ::MtProperty(static_cast<MtObject*>(this), "Trace", static_cast<MT_MFUNC>(&::nNetwork::SearchKeyListPtr::trace), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Attribute", &mpSearchKeyList->mAttribute, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "GameType", &mpSearchKeyList->mGameType, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "GameMode", &mpSearchKeyList->mGameMode, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Num", &mpSearchKeyList->mNum, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mList", static_cast<MtObject*>(&mList[0]), 32u, 8u);
}

void nNetwork::SearchKeyListPtr::trace() {
}

MtUI* nNetwork::SearchKeyListPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::SessionBinaryPtr::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpBinary->mBuffer", &mpBinary->mBuffer[0], 32u, 256u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpBinary->mDataLength", &mpBinary->mDataLength, 0u, 0u);
}

MtUI* nNetwork::SessionBinaryPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nNetwork::SearchFilterPtr::MyDTI::newInstance() const {
    return new (16) nNetwork::SearchFilterPtr;
}

void nNetwork::SearchFilterPtr::createProperty(MtPropertyList& s) {
    if (mpFilter == nullptr) {
        return;
    }
    mKey.createProperty(s);
    s << MtProperty(this, "Operator", &mpFilter->mOperator, 0, 0);
    s << MtProperty(this, "Target", &mpFilter->mTarget, 0, 0);
}

MtObject* nNetwork::SearchFilterListPtr::MyDTI::newInstance() const {
    return new (16) nNetwork::SearchFilterListPtr;
}

void nNetwork::SearchFilterListPtr::createProperty(MtPropertyList& s) {
    if (mpList == nullptr) {
        return;
    }
    s << ::MtProperty(static_cast<MtObject*>(this), "Trace", static_cast<MT_MFUNC>(&::nNetwork::SearchFilterListPtr::trace), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Attribute", &mpList->mAttribute, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "GameType", &mpList->mGameType, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "GameMode", &mpList->mGameMode, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ProcIndex", &mpList->mProcedureIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "NumUsers", &mpList->mNumUsers, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Num", &mpList->mNum, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mList", static_cast<MtObject*>(&mList[0]), 32u, 8u);
}

void nNetwork::SearchFilterListPtr::trace() {
}

MtUI* nNetwork::SearchFilterListPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::SearchFilterListPtr::init(MtNetSession::SearchKeyFilterList& list) {
    mpList = &list;
    mList[0].mpFilter = &list.mFilter[0];
    mList[0].mKey.mpKey = &list.mFilter[0].mSearchKey;
    mList[1].mpFilter = &list.mFilter[1];
    mList[1].mKey.mpKey = &list.mFilter[1].mSearchKey;
    mList[2].mpFilter = &list.mFilter[2];
    mList[2].mKey.mpKey = &list.mFilter[2].mSearchKey;
    mList[3].mpFilter = &list.mFilter[3];
    mList[3].mKey.mpKey = &list.mFilter[3].mSearchKey;
    mList[4].mpFilter = &list.mFilter[4];
    mList[4].mKey.mpKey = &list.mFilter[4].mSearchKey;
    mList[5].mpFilter = &list.mFilter[5];
    mList[5].mKey.mpKey = &list.mFilter[5].mSearchKey;
    mList[6].mpFilter = &list.mFilter[6];
    mList[6].mKey.mpKey = &list.mFilter[6].mSearchKey;
    mList[7].mpFilter = &list.mFilter[7];
    mList[7].mKey.mpKey = &list.mFilter[7].mSearchKey;
}

void nNetwork::SessionInfoPtr::createProperty(MtPropertyList& s) {
    if (mpSessionInfo == nullptr) {
        return;
    }
    s << ::MtProperty(static_cast<MtObject*>(this), "SEARCH KEY LIST", static_cast<MtObject*>(&mList), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "NONCE", &mpSessionInfo->mGeneral.mNonce, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "IP", &mpSessionInfo->mGeneral.mAddress.mIpAddress.mData[0], 32u, 4u);
    s << ::MtProperty(static_cast<MtObject*>(this), "PORT", &mpSessionInfo->mGeneral.mAddress.mPort.mData, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBinary", static_cast<MtObject*>(&mBinary), 0u, 0u);
}

MtUI* nNetwork::SessionInfoPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::SessionInfoPtr::init(MtNetSessionInfo& info) {
    mpSessionInfo = &info;
    mList.mpSearchKeyList = &info.mSearchKeyList;
    for (u32 t0 = 0; t0 < 8; t0++) {
        mList.mList[t0].mpKey = &info.mSearchKeyList.mSearchKey[t0];
    }
    mBinary.mpBinary = &info.mBinary;
}

void nNetwork::SearchResultPtr::createProperty(MtPropertyList& s) {
    if (mpSearchResult == nullptr) {
        return;
    }
    s << ::MtProperty(static_cast<MtObject*>(this), "Name", &mName, 3u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Rtt", &mPing.mRtt, 0u, 0u);
    mInfo.::nNetwork::SessionInfoPtr::createProperty(s);
}

MtUI* nNetwork::SearchResultPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::SearchResultPtr::setBinary(MtNetSessionInfo::Binary* binary) {
    ::memset(static_cast<void*>(&mpSearchResult->mSessionInfo.mBinary.mBuffer[0]), 0, 260ul);
    if (binary == nullptr) {
        return;
    }
    mpSearchResult->mSessionInfo.mBinary.mDataLength = binary->mDataLength;
    ::memcpy(static_cast<void*>(&mpSearchResult->mSessionInfo.mBinary.mBuffer[0]), static_cast<const void*>(binary), binary->mDataLength);
}

void nNetwork::SearchResultListPtr::createProperty(MtPropertyList& s) {
    if (mpSearchResultList != nullptr) {
        nNetwork::SearchResultPtr* (nNetwork::SearchResultListPtr::*func)(u32) = &nNetwork::SearchResultListPtr::getSearchResultPtr;
        s << MtProperty(this, MtProperty::TYPE_CLASS, "SearchResultList", reinterpret_cast<MT_MFUNC>(func), reinterpret_cast<MT_MFUNC>(&nNetwork::SearchResultListPtr::setSearchResultPtr), MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_ARRAY, reinterpret_cast<MT_MFUNC>(&nNetwork::SearchResultListPtr::getNum), reinterpret_cast<MT_MFUNC>(&nNetwork::SearchResultListPtr::setNum));
    }
}

nNetwork::SearchResultPtr* nNetwork::SearchResultListPtr::getSearchResultPtr(u32 index) {
    return &mResult[index];
}

void nNetwork::SearchResultListPtr::setSearchResultPtr(nNetwork::SearchResultPtr* pptr, u32 index) {
    mResult[index] = *pptr;
}

u32 nNetwork::SearchResultListPtr::getNum() const {
    return static_cast<u32>(mpSearchResultList->mNum & (~(mpSearchResultList->mNum >> 31)));
}

void nNetwork::SearchResultListPtr::setNum(u32 num) {
    s32 t0 = static_cast<s32>(num - 32) >> 31;
    mpSearchResultList->mNum = (num & t0) | (32 & ~t0);
}

MtUI* nNetwork::SearchResultListPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::SearchResultListPtr::init(MtNetSession::SearchResultList& list) {
    mpSearchResultList = &list;
    for (u32 i = 0; i < 32; i++) {
        mResult[i].init(list.mResult[i]);
    }
}

MtObject* nNetwork::UpdaterPtr::MyDTI::newInstance() const {
    return new (16u) nNetwork::UpdaterPtr;
}

void nNetwork::UpdaterPtr::createProperty(MtPropertyList& s) {
    if (mpUpdater == nullptr) {
        return;
    }
    s << ::MtProperty(static_cast<MtObject*>(this), "BoardId", &mpUpdater->mBoardId, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "UniqueId", static_cast<MtObject*>(&mpUpdater->mUniqueId), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Value", &mpUpdater->mValue, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "OptionNum", &mpUpdater->mOptionNum, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mScoreOptionPtr", static_cast<MtObject*>(&mScoreOptionPtr[0]), 32u, 8u);
}

MtUI* nNetwork::UpdaterPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

MtObject* nNetwork::ScoreOptionPtr::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::ScoreOptionPtr;
}

void nNetwork::ScoreOptionPtr::createProperty(MtPropertyList& s) {
    if (mpScoreOption == nullptr) {
        return;
    }
    s << ::MtProperty(static_cast<MtObject*>(this), "Kind", &mpScoreOption->mKind, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Int8", &mpScoreOption->mInt8, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Int16", &mpScoreOption->mInt16, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Int32", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpScoreOption) + 8))), 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Int64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpScoreOption) + 8))), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Float32", reinterpret_cast<f32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpScoreOption) + 8))), 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Float64", reinterpret_cast<f64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpScoreOption) + 8))), 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Time", reinterpret_cast<u64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpScoreOption) + 8))), 2u, 0u);
}

MtUI* nNetwork::ScoreOptionPtr::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

const MtDTI& nNetwork::SearchKeyPtr::getDTI() const {
    return nNetwork::SearchKeyPtr::DTI;
}

const MtDTI& nNetwork::SearchKeyListPtr::getDTI() const {
    return nNetwork::SearchKeyListPtr::DTI;
}

const MtDTI& nNetwork::SearchFilterPtr::getDTI() const {
    return nNetwork::SearchFilterPtr::DTI;
}

const MtDTI& nNetwork::SearchFilterListPtr::getDTI() const {
    return nNetwork::SearchFilterListPtr::DTI;
}

const MtDTI& nNetwork::ScoreOptionPtr::getDTI() const {
    return nNetwork::ScoreOptionPtr::DTI;
}

const MtDTI& nNetwork::UpdaterPtr::getDTI() const {
    return nNetwork::UpdaterPtr::DTI;
}

inline nNetwork::SearchKeyPtr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::SearchKeyPtr::MyDTI nNetwork::SearchKeyPtr::DTI("nNetwork::SearchKeyPtr", &::MtObject::DTI, 16ul, 0u, 2u);

inline nNetwork::SearchKeyListPtr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::SearchKeyListPtr::MyDTI nNetwork::SearchKeyListPtr::DTI("nNetwork::SearchKeyListPtr", &::MtObject::DTI, 144ul, 0u, 2u);

inline nNetwork::SearchFilterPtr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::SearchFilterPtr::MyDTI nNetwork::SearchFilterPtr::DTI("nNetwork::SearchFilterPtr", &::MtObject::DTI, 32ul, 0u, 2u);

inline nNetwork::SearchFilterListPtr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::SearchFilterListPtr::MyDTI nNetwork::SearchFilterListPtr::DTI("nNetwork::SearchFilterListPtr", &::MtObject::DTI, 272ul, 0u, 2u);

inline nNetwork::UpdaterPtr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::UpdaterPtr::MyDTI nNetwork::UpdaterPtr::DTI("nNetwork::UpdaterPtr", &::MtObject::DTI, 144ul, 0u, 0u);

inline nNetwork::ScoreOptionPtr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::ScoreOptionPtr::MyDTI nNetwork::ScoreOptionPtr::DTI("nNetwork::ScoreOptionPtr", &::MtObject::DTI, 16ul, 0u, 0u);

inline void* nNetwork::SearchFilterListPtr::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::SearchFilterListPtr::DTI)->memAlloc(sz, align, ::nNetwork::SearchFilterListPtr::DTI.::MtDTI::getID());
}

inline void* nNetwork::SearchFilterPtr::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::SearchFilterPtr::DTI)->memAlloc(sz, align, ::nNetwork::SearchFilterPtr::DTI.::MtDTI::getID());
}

inline void* nNetwork::SearchKeyListPtr::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::SearchKeyListPtr::DTI)->memAlloc(sz, align, ::nNetwork::SearchKeyListPtr::DTI.::MtDTI::getID());
}

inline void nNetwork::SearchResultPtr::init(MtNetSession::SearchResult& result) {
    mpSearchResult = &result;
    mName = result.mName;
    mInfo.init(result.mSessionInfo);
}

inline void* nNetwork::UpdaterPtr::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nNetwork::UpdaterPtr::DTI.::MtDTI::getID());
}

