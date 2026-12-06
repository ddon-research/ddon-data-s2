// Reconstructed from the game's DWARF debug information.
#include <new>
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

const MtDTI& nNetwork::nRanking::Object::getDTI() const {
    return nNetwork::nRanking::Object::DTI;
}

void* nNetwork::nRanking::Object::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::nRanking::Object::DTI)->memAlloc(sz, align, ::nNetwork::nRanking::Object::DTI.mID);
}

nNetwork::nRanking::Object::Object() {
    DDON_STUB("nNetwork::nRanking::Object::Object")
    /* stub */
}

__attribute__((noinline)) nNetwork::nRanking::Object::~Object() {
    DDON_STUB("nNetwork::nRanking::Object::~Object")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::setup() {
    DDON_STUB("nNetwork::nRanking::Object::setup")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::move() {
    DDON_STUB("nNetwork::nRanking::Object::move")
    /* stub */
}

MtUI* nNetwork::nRanking::Object::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::nRanking::Object::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpDriver", reinterpret_cast<MtObject* *>(&mpDriver), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "init", static_cast<MT_MFUNC>(&::nNetwork::nRanking::Object::initForProperty), 10u);
    s << ::MtProperty(static_cast<MtObject*>(this), "kill", static_cast<MT_MFUNC>(&::nNetwork::nRanking::Object::kill), 10u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mState", &mState, 1u, 0u);
}

__attribute__((weak)) void nNetwork::nRanking::Object::initForProperty() {
    DDON_STUB("nNetwork::nRanking::Object::initForProperty")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::kill() {
    DDON_STUB("nNetwork::nRanking::Object::kill")
    /* stub */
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

inline nNetwork::nRanking::Object::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nRanking::Object::MyDTI nNetwork::nRanking::Object::DTI("nNetwork::nRanking::Object", &::MtNetObject::DTI, 18824ul, 0u, 0u);

__attribute__((weak)) MtObject* nNetwork::nRanking::Object::MyDTI::newInstance() const {
    DDON_STUB("nNetwork::nRanking::Object::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void nNetwork::nRanking::Object::DriverListener::onNtcDestruct() {
}

void nNetwork::nRanking::Object::DriverListener::onNtcFinalize() {
    mpParent->mbFinal = true;
}

void nNetwork::nRanking::Object::DriverListener::onNtcDrop(MtNetError* err) {
    // Approximate from the ELF
    (::sNetwork::mpInstance)->::sNetwork::procError(err);
    nNetwork::nRanking::Object* v0_10 = mpParent;
    for (unsigned int i0_3 = 0; i0_3 != 16; i0_3 = i0_3 + 1u) {
        if (v0_10->mpListener[i0_3] != nullptr) {
            v0_10->mpListener[i0_3]->onDrop(err);
        }
    }
}

__attribute__((weak)) void nNetwork::nRanking::Object::DriverListener::onAnsUpdateSucceed(u32 req_seq) {
    DDON_STUB("nNetwork::nRanking::Object::DriverListener::onAnsUpdateSucceed")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::DriverListener::onAnsUpdateFail(u32 req_seq, MtNetError* err) {
    DDON_STUB("nNetwork::nRanking::Object::DriverListener::onAnsUpdateFail")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::DriverListener::onAnsGetScoreListSucceed(u32 req_seq, MtNetRanking::ScoreList* plist) {
    DDON_STUB("nNetwork::nRanking::Object::DriverListener::onAnsGetScoreListSucceed")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::DriverListener::onAnsGetScoreListFail(u32 req_seq, MtNetError* err) {
    DDON_STUB("nNetwork::nRanking::Object::DriverListener::onAnsGetScoreListFail")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::DriverListener::onAnsGetAttachSucceed(u32 req_seq, MtNetRanking::Attach* pattach) {
    DDON_STUB("nNetwork::nRanking::Object::DriverListener::onAnsGetAttachSucceed")
    /* stub */
}

__attribute__((weak)) void nNetwork::nRanking::Object::DriverListener::onAnsGetAttachFail(u32 req_seq, MtNetError* err) {
    DDON_STUB("nNetwork::nRanking::Object::DriverListener::onAnsGetAttachFail")
    /* stub */
}

const MtDTI& nNetwork::nRanking::Object::StateBase::getDTI() const {
    return nNetwork::nRanking::Object::StateBase::DTI;
}

inline nNetwork::nRanking::Object::StateBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::nRanking::Object::StateBase::MyDTI nNetwork::nRanking::Object::StateBase::DTI("nNetwork::nRanking::Object::StateBase", &::cStateMachineBase::StateBase::DTI, 72ul, 0u, 0u);

__attribute__((weak)) MtObject* nNetwork::nRanking::Object::StateBase::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(nNetwork::nRanking::Object::StateBase::DTI)->memAlloc(sizeof(nNetwork::nRanking::Object::StateBase), 16u, nNetwork::nRanking::Object::StateBase::DTI.getID())) nNetwork::nRanking::Object::StateBase;
}

template void TStateMachine<nNetwork::nRanking::Object>::initializeStateMachine(nNetwork::nRanking::Object*);

