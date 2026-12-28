// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "nNetworkRanking.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetCore.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetRanking.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cStateMachine.h"
#include "cStateMachineBase.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::nRanking::Object::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nRanking::Object::MyDTI nNetwork::nRanking::Object::DTI("nNetwork::nRanking::Object", &::MtNetObject::DTI, 18824ul, 0u, 0u);

inline nNetwork::nRanking::Object::StateBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nRanking::Object::StateBase::MyDTI nNetwork::nRanking::Object::StateBase::DTI("nNetwork::nRanking::Object::StateBase", &::cStateMachineBase::StateBase::DTI, 72ul, 0u, 0u);

MtObject* nNetwork::nRanking::Object::MyDTI::newInstance() const {
    return new (16u) nNetwork::nRanking::Object;
}

void* nNetwork::nRanking::Object::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::nRanking::Object::DTI)->memAlloc(sz, align, ::nNetwork::nRanking::Object::DTI.mID);
}

MtObject* nNetwork::nRanking::Object::StateBase::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::nRanking::Object::StateBase;
}

nNetwork::nRanking::Object::Object() {
    mpDriver = nullptr;
    mDriveListener.mpParent = this;
    for (s32 i = 0; i < 16; i++) {
        mpListener[i] = nullptr;
        mListenerUse[i] = false;
    }
    mbFinal = false;
    mListenerNum = 0;
    mUserIndex = 0;
    MtNetObject::clearFatal();
}

nNetwork::nRanking::Object::~Object() {
    removeDriver();
    clearStateFactory();
}

__attribute__((weak)) void nNetwork::nRanking::Object::setup() {
    DDON_STUB("nNetwork::nRanking::Object::setup")
    /* stub */
}

void nNetwork::nRanking::Object::move() {
    if (mpDriver != nullptr) {
        mpDriver->move();
    }
    if (mbFinal && mState == 1) {
        changeState(0, 0.0f);
    }
    updateParallel();
}

void nNetwork::nRanking::Object::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpDriver", reinterpret_cast<MtObject* *>(&mpDriver), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "init", static_cast<MT_MFUNC>(&::nNetwork::nRanking::Object::initForProperty), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "kill", static_cast<MT_MFUNC>(&::nNetwork::nRanking::Object::kill), 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mState", &mState, 1u, 0u);
}

void nNetwork::nRanking::Object::initForProperty() {
    mUserIndex = 0;
    if (mState == STATE_DEAD) {
        createDriver();
        if (mpDriver != nullptr) {
            changeState(STATE_WAIT, 0.0f);
        }
    }
}

void nNetwork::nRanking::Object::kill() {
    changeState(0, 0.0f);
}

MtUI* nNetwork::nRanking::Object::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::nRanking::Object::createDriver() {
    if (mpDriver != nullptr) {
        return;
    }
    if (!(::sNetwork::mpInstance)->::sNetwork::isServiceStart()) {
        return;
    }
    u32 t0 = (::sNetwork::mpInstance)->::sNetwork::getServiceUserIndex();
    if (mUserIndex != t0) {
        return;
    }
    if ((::sNetwork::mpInstance)->::sNetwork::getContext(t0, 0) == nullptr) {
        return;
    }
    MtNetCore* t1 = ::MtNetCore::mpInstance;
    MtNetRanking* t2 = t1->newRanking((::sNetwork::mpInstance)->::sNetwork::getContext(mUserIndex, 0));
    if ((mpDriver = t2) == nullptr) {
        return;
    }
    mpDriver->addListener(static_cast<MtNetRanking::Listener*>(&mDriveListener));
}

void nNetwork::nRanking::Object::clearFatal() {
    this->::MtNetObject::clearFatal();
}

void nNetwork::nRanking::Object::setFatal(const MtNetError* err) {
    this->::MtNetObject::setFatal(err);
    MtNetError e;
    getFatal(&e);
}

void nNetwork::nRanking::Object::setFatal(s32 no, s32 cause, s32 native) {
    this->::MtNetObject::setFatal(no, cause, native);
    MtNetError e;
    getFatal(&e);
}

void nNetwork::nRanking::Object::DriverListener::onNtcDestruct() {
}

void nNetwork::nRanking::Object::DriverListener::onNtcFinalize() {
    mpParent->mbFinal = true;
}

void nNetwork::nRanking::Object::DriverListener::onNtcDrop(MtNetError* err) {
    (::sNetwork::mpInstance)->::sNetwork::procError(err);
    nNetwork::nRanking::Object* v0_10 = mpParent;
    for (unsigned int i0_3 = 0; i0_3 != 16; i0_3 = i0_3 + 1u) {
        if (v0_10->mpListener[i0_3] != nullptr) {
            v0_10->mpListener[i0_3]->onDrop(err);
        }
    }
}

void nNetwork::nRanking::Object::DriverListener::onAnsUpdateSucceed(u32 req_seq) {
    nNetwork::nRanking::Object* t0 = mpParent;
    for (u32 t1 = 0; t1 < 16; t1++) {
        if (t0->mpListener[t1] != nullptr) {
            t0->mpListener[t1]->onUploadComplete(nullptr);
        }
    }
    mpParent->changeState(1, 0.0f);
}

void nNetwork::nRanking::Object::DriverListener::onAnsUpdateFail(u32 req_seq, MtNetError* err) {
    sNetwork::getInstance()->procError(err);
    nNetwork::nRanking::Object* t0 = mpParent;
    for (s32 t1 = 0; t1 < Object::MAX_NUM_LISTENER; ++t1) {
        if (t0->mpListener[t1] != nullptr) {
            t0->mpListener[t1]->onUploadComplete(err);
        }
    }
    mpParent->changeState(Object::STATE_WAIT, 0.0f);
}

void nNetwork::nRanking::Object::DriverListener::onAnsGetScoreListSucceed(u32 req_seq, MtNetRanking::ScoreList* plist) {
    nNetwork::nRanking::Object* t0 = mpParent;
    for (s32 t1 = 0; t1 < Object::MAX_NUM_LISTENER; ++t1) {
        if (t0->mpListener[t1] != nullptr) {
            t0->mpListener[t1]->onGetScoreComplete(plist, nullptr);
        }
    }
    mpParent->changeState(Object::STATE_WAIT, 0.0f);
}

void nNetwork::nRanking::Object::DriverListener::onAnsGetScoreListFail(u32 req_seq, MtNetError* err) {
    sNetwork::getInstance()->procError(err);
    nNetwork::nRanking::Object* t0 = mpParent;
    for (s32 t1 = 0; t1 < Object::MAX_NUM_LISTENER; ++t1) {
        if (t0->mpListener[t1] != nullptr) {
            t0->mpListener[t1]->onGetScoreComplete(nullptr, err);
        }
    }
    mpParent->changeState(Object::STATE_WAIT, 0.0f);
}

void nNetwork::nRanking::Object::DriverListener::onAnsGetAttachSucceed(u32 req_seq, MtNetRanking::Attach* pattach) {
    nNetwork::nRanking::Object* t0 = mpParent;
    for (s32 t1 = 0; t1 < Object::MAX_NUM_LISTENER; ++t1) {
        if (t0->mpListener[t1] != nullptr) {
            t0->mpListener[t1]->onGetAttachComplete(pattach, nullptr);
        }
    }
    mpParent->changeState(Object::STATE_WAIT, 0.0f);
}

void nNetwork::nRanking::Object::DriverListener::onAnsGetAttachFail(u32 req_seq, MtNetError* err) {
    sNetwork::getInstance()->procError(err);
    nNetwork::nRanking::Object* t0 = mpParent;
    for (s32 t1 = 0; t1 < Object::MAX_NUM_LISTENER; ++t1) {
        if (t0->mpListener[t1] != nullptr) {
            t0->mpListener[t1]->onGetAttachComplete(nullptr, err);
        }
    }
    mpParent->changeState(Object::STATE_WAIT, 0.0f);
}

bool nNetwork::nRanking::StateDead::onEnter() {
    static_cast<nNetwork::nRanking::Object*>(getContextBase())->removeDriver();
    setState(Object::STATE_DEAD);
    return true;
}

bool nNetwork::nRanking::StateWait::onEnter() {
    static_cast<nNetwork::nRanking::Object*>(getContextBase())->createDriver();
    if (getDriver() == nullptr) {
        return false;
    }
    setState(Object::STATE_WAIT);
    return true;
}

void nNetwork::nRanking::StateWait::move() {
}

bool nNetwork::nRanking::StateUpload::onEnter() {
    mPhase = PHASE_UPLOAD;
    setState(Object::STATE_UPLOAD);
    return true;
}

void nNetwork::nRanking::StateUpload::move() {
    if (mPhase == PHASE_UPLOAD) {
        getDriver()->reqUpdate(nullptr, mpUpdater, mUpdaterNum);
        mPhase = PHASE_UPLOAD_WAIT;
    }
}

bool nNetwork::nRanking::StateGetByRange::onEnter() {
    mPhase = STATE_GET;
    setState(Object::STATE_RANGE);
    return true;
}

void nNetwork::nRanking::StateGetByRange::move() {
    if (mPhase == STATE_GET) {
        getDriver()->reqGetScoreListByRange(&mRequestSeq, mBoardId, mTop, mOffset);
        mPhase = STATE_GET_WAIT;
    }
}

bool nNetwork::nRanking::StateGetByUniqId::onEnter() {
    mPhase = STATE_GET;
    setState(Object::STATE_UNIQ_ID);
    return true;
}

void nNetwork::nRanking::StateGetByUniqId::move() {
    if (mPhase == STATE_GET) {
        getDriver()->reqGetScoreListByUniqueId(&mRequestSeq, mBoardId, mpUniqIdTbl, mSize);
        mPhase = STATE_GET_WAIT;
    }
}

bool nNetwork::nRanking::StateGetByFriendList::onEnter() {
    mPhase = PHASE_GET;
    setState(Object::STATE_FRIEND_LIST);
    return true;
}

void nNetwork::nRanking::StateGetByFriendList::move() {
    switch (mPhase) {
    case PHASE_GET:
        mPhase = PHASE_GET_NEXT;
    case PHASE_GET_NEXT: {
        if (sNetwork::getInstance()->getFriendList() == nullptr) {
            mPhase = PHASE_FATAL;
            break;
        }
        s32 friend_num = sNetwork::getInstance()->getFriendList()->getUniqueIdList(mUniqIdTbl, 2000);
        if (friend_num <= 0 || static_cast<u32>(friend_num) <= mOffset) {
            mPhase = PHASE_FATAL;
            break;
        }
        u32 max_num = friend_num - mOffset;
        if (mSelf) {
            u32 self_index = max_num > 100 ? 100 : max_num;
            MtNetUniqueId uniq_id;
            sNetwork::getInstance()->getContext()->getUniqueId(&uniq_id);
            mUniqIdTbl[mOffset + self_index] = uniq_id;
            if (self_index == max_num) {
                max_num++;
            }
        }
        getDriver()->reqGetScoreListByUniqueId(&mRequestSeq, mBoardId, &mUniqIdTbl[mOffset], max_num);
        mPhase = PHASE_GET_WAIT;
        break;
    }
    case PHASE_FATAL: {
        MtNetError err;
        err.mNo = MtNetError::GENERAL;
        err.mCause = MtNetError::ECAUSE_NONE;
        err.mNative = 0;
        static_cast<nNetwork::nRanking::Object*>(getContextBase())->onGetScoreComplete(nullptr, &err);
        change(Object::STATE_WAIT, 0.0f);
        break;
    }
    }
}

bool nNetwork::nRanking::StateGetAttach::onEnter() {
    mPhase = STATE_GET;
    setState(Object::STATE_ATTACH);
    return true;
}

void nNetwork::nRanking::StateGetAttach::move() {
    if (mPhase == STATE_GET) {
        getDriver()->reqGetAttach(&mRequestSeq, mBoardId, mpUniqId, mpBuf, mBufSize);
        mPhase = STATE_GET_WAIT;
    }
}

const MtDTI& nNetwork::nRanking::Object::getDTI() const {
    return nNetwork::nRanking::Object::DTI;
}

const MtDTI& nNetwork::nRanking::Object::StateBase::getDTI() const {
    return nNetwork::nRanking::Object::StateBase::DTI;
}

inline void nNetwork::nRanking::Object::removeDriver() {
    if (mpDriver == nullptr) {
        return;
    }
    mpDriver->removeListener(&mDriveListener);
    if (mpDriver != nullptr) {
        delete mpDriver;
        mpDriver = nullptr;
    }
    onFinalize();
}

template void TStateMachine<nNetwork::nRanking::Object>::initializeStateMachine(nNetwork::nRanking::Object*);

