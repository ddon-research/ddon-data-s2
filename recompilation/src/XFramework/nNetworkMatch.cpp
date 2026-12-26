// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNetworkMatch.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "cRemoteCall.h"
#include "nNetworkDatabase.h"
#include "nNetworkRemoteCalls.h"
#include "nNetworkRoute.h"
#include "nNetworkSession.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nNetwork::Match::Match() {
    mTerminate = false;
    mEntry = false;
    mMatch = false;
    mpSession = nullptr;
}

const MtDTI& nNetwork::Match::getDTI() const {
    return nNetwork::Match::DTI;
}

void* nNetwork::Match::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::Match::DTI)->memAlloc(sz, align, ::nNetwork::Match::DTI.mID);
}

void nNetwork::Match::move() {
    if (mpSession == nullptr) {
        return;
    }
    const SessionDatabase* pdb = mpSession->mpDatabase;
    if ((pdb->mAttribute & SessionDatabase::SESSION_ONLINE) == 0) {
        return;
    }
    if (((pdb->mMemberList[pdb->mSelfIndex].mAttribute & Member::ATTR_ENTRY) != 0) != mEntry) {
        // workaround
        mEntry = (*reinterpret_cast<const u8*>(reinterpret_cast<const char*>(&pdb->mMemberList[pdb->mSelfIndex]) + 0x14) & Member::ATTR_ENTRY) != 0;
        RpcNetSystem_Entry rpc((pdb->mMemberList[pdb->mSelfIndex].mAttribute & Member::ATTR_ENTRY) != 0);
        mpSession->sendMessage(Session::SEND_OTHERS, rpc);
    }
    if ((pdb->mAttribute & SessionDatabase::SESSION_MATCH) == 0 && mMatch) {
        mMatch = false;
        RpcNetSystem_Match rpc;
        rpc.init(pdb);
        rpc.mMatch = true;
        mpSession->sendMessage(Session::SEND_ALL, rpc);
    }
    if ((pdb->mAttribute & SessionDatabase::SESSION_TERMINATE) == 0 && mTerminate) {
        mTerminate = false;
        RpcNetSystem_Terminate rpc;
        rpc.init(pdb);
        rpc.mTerminate = true;
        mpSession->sendMessage(Session::SEND_ALL, rpc);
    }
}

void nNetwork::Match::setup(nNetwork::Session* ps) {
    mpSession = ps;
}

void nNetwork::Match::process(s32 src, cRemoteCall* prpc) {
    if (prpc == nullptr) {
        return;
    }
    u32 dti = prpc->getDTI().getID();
    if (dti == nNetwork::RpcNetSystem_Entry::DTI.getID()) {
        procEntry(static_cast<nNetwork::RpcNetSystem_Entry&>(*prpc), src);
    } else if (dti == nNetwork::RpcNetSystem_Match::DTI.getID()) {
        procMatch(static_cast<nNetwork::RpcNetSystem_Match&>(*prpc), src);
    } else if (dti == nNetwork::RpcNetSystem_Terminate::DTI.getID()) {
        procTerminate(static_cast<nNetwork::RpcNetSystem_Terminate&>(*prpc), src);
    }
}

void nNetwork::Match::clear() {
    mEntry = false;
    mMatch = false;
    mTerminate = false;
}

void nNetwork::Match::onJoinMember(s32 index, MtNetSession::Member* member) {
    const SessionDatabase* pdb = mpSession->mpDatabase;
    if (pdb->mSelfIndex != index) {
        if ((pdb->mAttribute & SessionDatabase::SESSION_ONLINE) != 0 && (pdb->mMemberList[pdb->mSelfIndex].mAttribute & Member::ATTR_ENTRY) != 0) {
            RpcNetSystem_Entry rpc(true);
            mpSession->sendMessage(index, rpc);
        }
        if ((pdb->mAttribute & SessionDatabase::SESSION_ONLINE) != 0 && pdb->mHostIndex == pdb->mSelfIndex) {
            {
                RpcNetSystem_Match rpc;
                rpc.init(pdb);
                mpSession->sendMessage(index, rpc);
            }
            {
                RpcNetSystem_Terminate rpc;
                rpc.init(pdb);
                mpSession->sendMessage(index, rpc);
            }
        }
    }
}

void nNetwork::Match::onHostMemberChange(s32 index, MtNetSession::Member* member) {
    const SessionDatabase* pdb = mpSession->mpDatabase;
    if (pdb->mSelfIndex == index) {
        {
            RpcNetSystem_Match rpc;
            rpc.init(pdb);
            mpSession->sendMessage(Session::SEND_ALL, rpc);
        }
        {
            RpcNetSystem_Terminate rpc;
            rpc.init(pdb);
            mpSession->sendMessage(Session::SEND_ALL, rpc);
        }
    }
}

bool nNetwork::Match::tryEntry() {
    const SessionDatabase* pdb = mpSession->mpDatabase;
    if ((pdb->mAttribute & SessionDatabase::SESSION_ONLINE) == 0) {
        return false;
    }
    if ((pdb->mMemberList[pdb->mSelfIndex].mAttribute & Member::ATTR_ENTRY) != 0) {
        return false;
    }
    RpcNetSystem_Entry call(true);
    s32 t1 = pdb->mSelfIndex;
    Member& t2 = mpSession->mpDatabase->mMemberList[t1];
    if (((t2.mAttribute & Member::ATTR_ENTRY) != 0) != call.mEntry) {
        // workaround
        if (call.mEntry) {
            t2.mAttribute |= Member::ATTR_ENTRY;
        } else {
            t2.mAttribute &= ~Member::ATTR_ENTRY;
        }
        mpSession->onEntryMember(t1, call.mEntry);
    }
    return true;
}

bool nNetwork::Match::tryCancel() {
    const SessionDatabase* pdb = mpSession->mpDatabase;
    if ((pdb->mAttribute & SessionDatabase::SESSION_ONLINE) == 0) {
        return false;
    }
    if ((pdb->mMemberList[pdb->mSelfIndex].mAttribute & Member::ATTR_ENTRY) == 0) {
        return false;
    }
    RpcNetSystem_Entry call(false);
    s32 t1 = pdb->mSelfIndex;
    Member& t2 = mpSession->mpDatabase->mMemberList[t1];
    if (((t2.mAttribute & Member::ATTR_ENTRY) != 0) != call.mEntry) {
        // workaround
        if (call.mEntry) {
            t2.mAttribute |= Member::ATTR_ENTRY;
        } else {
            t2.mAttribute &= ~Member::ATTR_ENTRY;
        }
        mpSession->onEntryMember(t1, call.mEntry);
    }
    return true;
}

bool nNetwork::Match::tryMatch() {
    if ((mpSession->mpDatabase->mAttribute & 1u) != 0) {
        if (mpSession->mpDatabase->mHostIndex == mpSession->mpDatabase->mSelfIndex) {
            if (((mpSession->mpDatabase->mAttribute & 8u) == 0) && !mMatch) {
                mMatch = true;
                return true;
            }
        }
    }
    return false;
}

bool nNetwork::Match::tryTerminate() {
    if ((mpSession->mpDatabase->mAttribute & 1u) != 0) {
        if (mpSession->mpDatabase->mHostIndex == mpSession->mpDatabase->mSelfIndex) {
            if (((mpSession->mpDatabase->mAttribute & 8u) != 0) && !mTerminate) {
                mTerminate = true;
                return true;
            }
        }
    }
    return false;
}

void nNetwork::Match::procMatch(nNetwork::RpcNetSystem_Match& call, s32 member_index) {
    const SessionDatabase* pdb = mpSession->mpDatabase;
    if (!call.mMatch) {
        if ((pdb->mAttribute & SessionDatabase::SESSION_MATCH) != 0) {
            MtNetError err;
            err.mNo = MtNetError::METHOD_SESSION_MOVE | MtNetError::CAUSE_SESSION_NO_HOST;
            err.mCause = MtNetError::ECAUSE_NONE;
            err.mNative = MtNetError::GENERAL;
            const_cast<SessionDatabase*>(pdb)->mRouteList[pdb->mMemberList[member_index].getRouteIndex()].setFatal(err);
        }
    } else {
        if ((pdb->mAttribute & SessionDatabase::SESSION_MATCH) == 0) {
            for (s32 mem = 0; mem < 16; ++mem) {
                if (pdb->isValid(mem)) {
                    const_cast<SessionDatabase*>(pdb)->mMemberList[mem].setMatch((call.mList & (1ul << mem)) != 0);
                }
            }
            const_cast<SessionDatabase*>(pdb)->mAttribute |= SessionDatabase::SESSION_MATCH;
            const_cast<SessionDatabase*>(pdb)->mAttribute &= ~SessionDatabase::SESSION_TERMINATE;
            mpSession->onMatch();
        }
    }
}

void nNetwork::Match::procTerminate(nNetwork::RpcNetSystem_Terminate& call, s32 member_index) {
    const SessionDatabase* pdb = mpSession->mpDatabase;
    if (!call.mTerminate) {
        if ((pdb->mAttribute & SessionDatabase::SESSION_TERMINATE) != 0) {
            MtNetError err;
            err.mNo = MtNetError::METHOD_SESSION_MOVE | MtNetError::CAUSE_SESSION_NO_HOST;
            err.mCause = MtNetError::ECAUSE_NONE;
            err.mNative = MtNetError::GENERAL;
            const_cast<SessionDatabase*>(pdb)->mRouteList[pdb->mMemberList[member_index].getRouteIndex()].setFatal(err);
        }
    } else {
        if ((pdb->mAttribute & SessionDatabase::SESSION_TERMINATE) == 0) {
            for (s32 mem = 0; mem < 16; ++mem) {
                if (pdb->isValid(mem)) {
                    const_cast<SessionDatabase*>(pdb)->mMemberList[mem].setTerminate((call.mList & (1ul << mem)) != 0);
                }
            }
            const_cast<SessionDatabase*>(pdb)->mAttribute &= ~SessionDatabase::SESSION_MATCH;
            const_cast<SessionDatabase*>(pdb)->mAttribute |= SessionDatabase::SESSION_TERMINATE;
            mpSession->onTerminate();
        }
    }
}

inline nNetwork::Match::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Match::MyDTI nNetwork::Match::DTI("nNetwork::Match", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* nNetwork::Match::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Match;
}

inline void nNetwork::Match::procEntry(nNetwork::RpcNetSystem_Entry& call, s32 member_index) {
    if (mpSession->mpDatabase->isEntry(member_index) != call.mEntry) {
        mpSession->mpDatabase->setEntry(member_index, call.mEntry);
        mpSession->onEntryMember(member_index, call.mEntry);
    }
}

