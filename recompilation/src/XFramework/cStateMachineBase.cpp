// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cStateMachineBase.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cRemoteProcedure.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cStateMachineBase::StateBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateMachineBase::StateBase::MyDTI cStateMachineBase::StateBase::DTI("cStateMachineBase::StateBase", &::MtObject::DTI, 64ul, 0u, 0u);

bool cStateMachineBase::StateBase::processRemoteCallBoth(cRemoteCall& call, s32 member_id) {
    return false;
}

bool cStateMachineBase::StateBase::processRemoteCall(cRemoteCall& call, bool isParallel, s32 member_id) {
    return false;
}

bool cStateMachineBase::StateBase::processRemoteCallDefault(cRemoteCall& call, bool isParallel, s32 member_id) {
    return false;
}

MtObject* cStateMachineBase::StateBase::MyDTI::newInstance() const {
    return new (16u) cStateMachineBase::StateBase;
}

cStateMachineBase::cStateMachineBase() : mpContext(nullptr), mStateTime(0.0f) {
    mStateStackNum = 0;
    mIsStateInterrupt = false;
}

void cStateMachineBase::registerStateFactory(cStateMachineBase::StateKey key, cStateMachineBase::StateBase* state) {
    mStateFactoryMap.add<StateKey>(&key, state);
}

void cStateMachineBase::updateParallel() {
    if (mStateTrash.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStateTrash.mpArray));
    }
    mStateTrash.mpArray = nullptr;
    mStateTrash.mLength = 0;
    mStateTrash.mBufsiz = 0;
    mStateTime = (sMain::mpInstance)->mDeltaTime + mStateTime;
    if (mStateStackArray.mLength != 0) {
        unsigned int i0_3 = 0;
        const MtDTI* v1_0;
        for (;;) {
            MtObject* v1_9 = mStateStackArray.mpArray[i0_3];
            const MtDTI& t0 = v1_9->getDTI();
            MT_CTSTR v1_1 = cStateMachineBase::StateBase::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v1_9 != nullptr) {
                        StateBase* pState = static_cast<StateBase*>(v1_9);
                        if (!pState->mIsEnd) {
                            sMain* t2 = sMain::mpInstance;
                            u32 t3 = t2->mFrameTimer;
                            if (t3 != pState->mFrameIndex) {
                                f32 t4 = t2->mDeltaTime;
                                f32 t5 = pState->mTime;
                                pState->mTime = t4 + t5;
                                pState->mFrameIndex = t3;
                            }
                            pState->move();
                        }
                    }
                    break;
                }
            }
            if ((i0_3 + 1u) < mStateStackArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

cStateMachineBase::StateBase* cStateMachineBase::changeState(cStateMachineBase::StateKey key, f32 easeTime) {
    StateBase* pState = makeStateFromKey(key);
    if (pState != nullptr) {
        return changeState(pState, easeTime);
    }
    return nullptr;
}

__attribute__((weak)) cStateMachineBase::StateBase* cStateMachineBase::changeState(cStateMachineBase::StateBase* state, f32 easeTime) {
    DDON_STUB("cStateMachineBase::changeState")
    return nullptr;
}

bool cStateMachineBase::processRemoteCallInStateMachine(cRemoteCall& message, bool isParallel) {
    mIsStateInterrupt = false;
    bool b5_0;
    if (mStateStackArray.mLength == 0) {
        b5_0 = false;
    } else {
        unsigned int i0_3 = 0;
        const MtDTI* v1_0;
        for (;;) {
            MtObject* v1_9 = mStateStackArray.mpArray[i0_3];
            const MtDTI& t0 = v1_9->getDTI();
            MT_CTSTR v1_1 = cStateMachineBase::StateBase::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 == v1_0->mName) {
                    if (v1_9 == nullptr) {
                        break;
                    } else {
                        StateBase* pState = static_cast<StateBase*>(v1_9);
                        if (pState->processRemoteCall(message, isParallel, 0)) {
                            b5_0 = true;
                            return b5_0;
                        } else {
                            if (mIsStateInterrupt) {
                                goto loop_1379de0_end;
                            } else {
                                break;
                            }
                        }
                    }
                    break;
                } else {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
            if ((i0_3 + 1u) < mStateStackArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        loop_1379de0_end:;
        b5_0 = false;
    }
    return b5_0;
}

void cStateMachineBase::initializeStateMachineBase(void* context) {
    mpContext = context;
}

void cStateMachineBase::clearStateFactory() {
    for (u32 i = 0; i < mStateFactoryMap.size(); i++) {
        StateBase* pState = static_cast<StateBase*>(mStateFactoryMap.at(i)->cast(StateBase::DTI));
        delete pState;
    }
    mStateFactoryMap.clear();
}

cStateMachineBase::StateBase::StateBase() {
    mIsEnd = false;
    mFrameIndex = 0;
    mpStateMachine = nullptr;
    mpContext = nullptr;
}

cStateMachineBase::StateBase* cStateMachineBase::StateBase::change(cStateMachineBase::StateKey key, f32 easeTime) {
    return mpStateMachine->changeState(key, easeTime);
}

s32 cStateMachineBase::StateBase::getId() const {
    return mId;
}

void* cStateMachineBase::StateBase::getContextBase() const {
    return mpContext;
}

cStateMachineBase::StateBase::~StateBase() {
}

void cStateMachineBase::StateBase::move() {
}

void cStateMachineBase::StateBase::sync() {
}

bool cStateMachineBase::StateBase::onEnter() {
    return false;
}

void cStateMachineBase::StateBase::onLeave() {
}

void cStateMachineBase::StateBase::onSuspend() {
}

void cStateMachineBase::StateBase::onResume() {
}

const MtDTI& cStateMachineBase::StateBase::getDTI() const {
    return cStateMachineBase::StateBase::DTI;
}

inline cStateMachineBase::StateBase* cStateMachineBase::makeStateFromKey(cStateMachineBase::StateKey key) {
    StateBase* pState = static_cast<StateBase*>(mStateFactoryMap.pop(&key)->cast(StateBase::DTI));
    if (pState != nullptr) {
        pState->setId(key);
        return pState;
    }
    return nullptr;
}

inline void cStateMachineBase::StateBase::setId(s32 id) {
    // unproven
    mId = id;
}

