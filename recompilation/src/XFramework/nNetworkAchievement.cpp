// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkAchievement.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetAchievement.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void nNetwork::nAchievement::Listener::onGetInfoListResult(s32 user_index, s32 id, bool is_award, MtNetError* err) {
}

__attribute__((weak)) void nNetwork::nAchievement::Listener::onGetInfoListComplete(s32 user_index) {
}

__attribute__((weak)) void nNetwork::nAchievement::Listener::onAwardListResult(s32 user_index, s32 id, MtNetError* err) {
}

__attribute__((weak)) void nNetwork::nAchievement::Listener::onAwardListComplete(s32 user_index) {
}

const MtDTI& nNetwork::nAchievement::Object::getDTI() const {
    return nNetwork::nAchievement::Object::DTI;
}

void* nNetwork::nAchievement::Object::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::nAchievement::Object::DTI)->memAlloc(sz, align, ::nNetwork::nAchievement::Object::DTI.mID);
}

nNetwork::nAchievement::Object::Object() {
    DDON_STUB("nNetwork::nAchievement::Object::Object")
    /* stub */
}

nNetwork::nAchievement::Object::~Object() {
    DDON_STUB("nNetwork::nAchievement::Object::~Object")
    /* stub */
}

__attribute__((weak)) void nNetwork::nAchievement::Object::move() {
}

void nNetwork::nAchievement::Object::start() {
    (::MtNetAchievement::mpInstance)->::MtNetAchievement::reqStart(static_cast<u32*>(nullptr));
}

bool nNetwork::nAchievement::Object::award(s32 user_index, s32 id) {
    if (mState == 1) {
        mState = 0;
        (::MtNetAchievement::mpInstance)->::MtNetAchievement::reqAward(static_cast<u32*>(nullptr), user_index, id);
        return true;
    } else {
        return false;
    }
}

bool nNetwork::nAchievement::Object::setVolume(f32 level) {
    return true;
}

bool nNetwork::nAchievement::Object::addListener(nNetwork::nAchievement::Listener* p) {
    s32 i = 0;
    if (mListenerNum <= 15) {
        do {
            if (!mListenerUse[i]) {
                mpListener[i] = p;
                mListenerUse[i] = true;
                mListenerNum = mListenerNum + 1;
                return true;
            }
            i += 1;
        } while (i <= 15);
    }
    return false;
}

void nNetwork::nAchievement::Object::removeListener(nNetwork::nAchievement::Listener* p) {
    // Approximate from the ELF
    nNetwork::nAchievement::Listener* * p0 = &mpListener[0];
    s32 i = 0;
    if (mListenerNum > 0) {
        do {
            if (p == (*p0)) {
                *p0 = nullptr;
                mListenerUse[i] = false;
                mListenerNum = mListenerNum - 1;
                return;
            }
            p0 += static_cast<int>(1);
            i += 1;
        } while (i <= 15);
    }
}

void nNetwork::nAchievement::Object::onInitComplete(u64 option, MtNetError* err) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onInitComplete(option, err);
        }
    }
}

void nNetwork::nAchievement::Object::onStartComplete(MtNetError* err) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onStartComplete(err);
        }
    }
}

void nNetwork::nAchievement::Object::onGetInfoComplete(s32 user_index, s32 id, bool is_award, MtNetError* err) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onGetInfoComplete(user_index, id, is_award, err);
        }
    }
}

void nNetwork::nAchievement::Object::onAwardComplete(s32 user_index, s32 id, MtNetError* err) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onAwardComplete(user_index, id, err);
        }
    }
}

void nNetwork::nAchievement::Object::onGetInfoListResult(s32 user_index, s32 id, bool is_award, MtNetError* err) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onGetInfoListResult(user_index, id, is_award, err);
        }
    }
}

void nNetwork::nAchievement::Object::onGetInfoListComplete(s32 user_index) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onGetInfoListComplete(user_index);
        }
    }
}

void nNetwork::nAchievement::Object::onAwardListResult(s32 user_index, s32 id, MtNetError* err) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onAwardListResult(user_index, id, err);
        }
    }
}

void nNetwork::nAchievement::Object::onAwardListComplete(s32 user_index) {
    // Approximate from the ELF
    for (s32 i = 0; i != 16; i = i + 1) {
        if (mpListener[i] != nullptr) {
            mpListener[i]->onAwardListComplete(user_index);
        }
    }
}

inline nNetwork::nAchievement::Object::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nAchievement::Object::MyDTI nNetwork::nAchievement::Object::DTI("nNetwork::nAchievement::Object", &::MtObject::DTI, 184ul, 0u, 0u);

__attribute__((weak)) MtObject* nNetwork::nAchievement::Object::MyDTI::newInstance() const {
    Object* t1 = new (16u) Object();
    // workaround
    *reinterpret_cast<Object**>(static_cast<MtNetAchievement::Listener*>(&t1->mDriverListener) + 1) = t1;
    MtNetAchievement::mpInstance->addListener(&t1->mDriverListener);
    for (s32 t2 = 0; t2 < Object::MAX_NUM_LISTENER; ++t2) {
        t1->mpListener[t2] = nullptr;
    }
    for (s32 t3 = 0; t3 < Object::MAX_NUM_LISTENER; ++t3) {
        t1->mListenerUse[t3] = false;
    }
    t1->mListenerNum = 0;
    MtNetAchievement::mpInstance->reqInit(nullptr);
    t1->mState = Object::STATE_SYSTEM_WAIT;
    return t1;
}

__attribute__((weak)) void nNetwork::nAchievement::Object::DriverListener::onNtcDestruct() {
}

void nNetwork::nAchievement::Object::DriverListener::onAnsInitSucceed(u32 req_seq, u64 option) {
    mpParent->onInitComplete(option, static_cast<MtNetError*>(nullptr));
}

void nNetwork::nAchievement::Object::DriverListener::onAnsInitFail(u32 req_seq, MtNetError* net_err) {
    mpParent->onInitComplete(0ul, net_err);
}

void nNetwork::nAchievement::Object::DriverListener::onAnsStartSucceed(u32 req_seq) {
    mpParent->onStartComplete(static_cast<MtNetError*>(nullptr));
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onAnsStartFail(u32 req_seq, MtNetError* net_err) {
    mpParent->onStartComplete(net_err);
}

void nNetwork::nAchievement::Object::DriverListener::onAnsGetInfoSucceed(u32 req_seq, s32 user_index, s32 id, bool is_award) {
    mpParent->onGetInfoComplete(user_index, id, is_award, static_cast<MtNetError*>(nullptr));
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onAnsGetInfoFail(u32 req_seq, MtNetError* net_err, s32 user_index, s32 id) {
    mpParent->onGetInfoComplete(user_index, id, false, net_err);
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onAnsAwardSucceed(u32 req_seq, s32 user_index, s32 id) {
    mpParent->onAwardComplete(user_index, id, static_cast<MtNetError*>(nullptr));
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onAnsAwardFail(u32 req_seq, MtNetError* net_err, s32 user_index, s32 id) {
    mpParent->onAwardComplete(user_index, id, net_err);
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onNtcGetInfoListSucceed(s32 user_index, s32 id, bool is_award) {
    mpParent->onGetInfoListResult(user_index, id, is_award, static_cast<MtNetError*>(nullptr));
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onNtcGetInfoListFail(MtNetError* net_err, s32 user_index, s32 id) {
    mpParent->onGetInfoListResult(user_index, id, false, net_err);
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onAnsGetInfoList(u32 req_seq, s32 user_index) {
    mpParent->onGetInfoListComplete(user_index);
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onNtcAwardListSucceed(s32 user_index, s32 id) {
    mpParent->onAwardListResult(user_index, id, static_cast<MtNetError*>(nullptr));
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onNtcAwardListFail(MtNetError* net_err, s32 user_index, s32 id) {
    mpParent->onAwardListResult(user_index, id, net_err);
    mpParent->mState = 1;
}

void nNetwork::nAchievement::Object::DriverListener::onAnsAwardList(u32 req_seq, s32 user_index) {
    mpParent->onAwardListComplete(user_index);
    mpParent->mState = 1;
}

