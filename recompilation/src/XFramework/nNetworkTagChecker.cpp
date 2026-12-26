// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNetworkTagChecker.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "cRemoteCall.h"
#include "nNetworkCoder.h"
#include "nNetworkDatabase.h"
#include "nNetworkQueue.h"
#include "nNetworkSession.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nNetwork::TagChecker::getDTI() const {
    return nNetwork::TagChecker::DTI;
}

nNetwork::TagChecker::TagChecker() {
    mInit = false;
    mDst = 128;
    mRecordSize = 0;
    mpRecordList = nullptr;
    mpSession = nullptr;
}

nNetwork::TagChecker::~TagChecker() {
    if (!mInit) {
        return;
    }
    mpSession->mpPool->free(static_cast<void*>(mpRecordList));
    mpRecordList = nullptr;
    mRecordSize = 0;
    mInit = false;
}

void nNetwork::TagChecker::setup(nNetwork::Session* session) {
    mpSession = session;
}

void nNetwork::TagChecker::final() {
    if (!mInit) {
        return;
    }
    mpSession->mpPool->free(static_cast<void*>(mpRecordList));
    mpRecordList = nullptr;
    mRecordSize = 0;
    mInit = false;
}

__attribute__((weak)) void nNetwork::TagChecker::onLeaveMember(s32 member_index, MtNetSession::Member* member) {
    DDON_STUB("nNetwork::TagChecker::onLeaveMember")
    /* stub */
}

void nNetwork::TagChecker::process(s32 src, cRemoteCall* prpc) {
    u32 dti = prpc->getDTI().getID();
    if (prpc == nullptr) {
        return;
    }
    if (dti == RpcSyncReq::DTI.getID()) {
        procSyncReq(static_cast<RpcSyncReq&>(*prpc), src);
    } else if (dti == RpcSyncAns::DTI.getID()) {
        procSyncAns(static_cast<RpcSyncAns&>(*prpc), src);
    }
}

void nNetwork::TagChecker::procSyncReq(nNetwork::TagChecker::RpcSyncReq& call, s32 member_index) {
    const nNetwork::SessionDatabase* pdb = mpSession->mpDatabase;
    if (pdb->isValid(call.mMemberIndex) && pdb->getId(call.mMemberIndex) == call.mMemberId) {
        mRequestList[call.mMemberIndex] |= 1 << member_index;
        return;
    }
    Record* prec = findRecord(call.mMemberId);
    RpcSyncAns ans;
    ans.mMemberIndex = call.mMemberIndex;
    ans.mMemberId = call.mMemberId;
    if (prec != nullptr && call.mMemberIndex == prec->mMemberIndex) {
        ans.mTag = prec->mLocal;
    } else {
        ans.mTag = 0xFFFFFFFF;
        mpSession->mpDatabase->addKeyHistory(call.mMemberId);
    }
    mpSession->sendMessage(member_index, ans);
}

inline nNetwork::TagChecker::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::TagChecker::MyDTI nNetwork::TagChecker::DTI("nNetwork::TagChecker", &::MtObject::DTI, 112ul, 0u, 0u);

MtObject* nNetwork::TagChecker::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::TagChecker;
}

const MtDTI& nNetwork::TagChecker::RpcSyncReq::getDTI() const {
    return nNetwork::TagChecker::RpcSyncReq::DTI;
}

void nNetwork::TagChecker::RpcSyncReq::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.writeU32(static_cast<u32>(mMemberIndex));
    cod.writeU32(mMemberId);
    cod.writeU32(mTag);
}

void nNetwork::TagChecker::RpcSyncReq::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    mMemberIndex = static_cast<s32>(dec.readU32());
    mMemberId = dec.readU32();
    mTag = dec.readU32();
}

inline nNetwork::TagChecker::RpcSyncReq::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::TagChecker::RpcSyncReq::MyDTI nNetwork::TagChecker::RpcSyncReq::DTI("nNetwork::TagChecker::RpcSyncReq", &::cRemoteCall::DTI, 24ul, 0u, 0u);

MtObject* nNetwork::TagChecker::RpcSyncReq::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::TagChecker::RpcSyncReq;
}

const MtDTI& nNetwork::TagChecker::RpcSyncAns::getDTI() const {
    return nNetwork::TagChecker::RpcSyncAns::DTI;
}

inline nNetwork::TagChecker::RpcSyncAns::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::TagChecker::RpcSyncAns::MyDTI nNetwork::TagChecker::RpcSyncAns::DTI("nNetwork::TagChecker::RpcSyncAns", &::nNetwork::TagChecker::RpcSyncReq::DTI, 24ul, 0u, 0u);

MtObject* nNetwork::TagChecker::RpcSyncAns::MyDTI::newInstance() const {
    // workaround
    return new (::MtMemoryAllocator::getAllocator(::nNetwork::TagChecker::RpcSyncAns::DTI)->memAlloc(sizeof(::nNetwork::TagChecker::RpcSyncAns), 16u, ::nNetwork::TagChecker::RpcSyncAns::DTI.::MtDTI::mID)) ::nNetwork::TagChecker::RpcSyncAns;
}

inline nNetwork::TagChecker::Record* nNetwork::TagChecker::findRecord(u32 member_id) {
    for (u32 i = 0; i < mRecordSize; i++) {
        Record* prec = &mpRecordList[(mTail + mRecordSize - i) % mRecordSize];
        if (prec->mMemberId == member_id) {
            return prec;
        }
    }
    return nullptr;
}

inline void nNetwork::TagChecker::procSyncAns(nNetwork::TagChecker::RpcSyncAns& call, s32 member_index) {
    Record* prec = findRecord(call.mMemberId);
    if (prec != nullptr && call.mMemberIndex == prec->mMemberIndex) {
        prec->mOtherList |= 1 << member_index;
        if (prec->mOther < call.mTag) {
            prec->mOther = call.mTag;
        }
    } else {
        mpSession->mpDatabase->addKeyHistory(call.mMemberId);
    }
}

