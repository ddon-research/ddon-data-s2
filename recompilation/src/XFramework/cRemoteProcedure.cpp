// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cRemoteProcedure.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStlAllocator.h"
#include "../MT/MtStlCustom.h"
#include "../MT/MtString.h"
#include "../MT/MtSynchronize.h"
#include "cRemoteCall.h"
#include "sNetwork.h"
#include "sRemoteProcedure.h"
#include "sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cRemoteProcedure::getDTI() const {
    return cRemoteProcedure::DTI;
}

cRemoteProcedure::cRemoteProcedure() {
    DDON_STUB("cRemoteProcedure::cRemoteProcedure")
    /* stub */
}

__attribute__((noinline)) cRemoteProcedure::~cRemoteProcedure() {
    DDON_STUB("cRemoteProcedure::~cRemoteProcedure")
    /* stub */
}

void cRemoteProcedure::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mValid", &mValid, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKill", &mKill, 0u, 0u);
}

MtUI* cRemoteProcedure::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cRemoteProcedure::setup(RPC_ID id, const MtString& group) {
    sRemoteProcedure::getInstance()->addObject(this, id, group);
    mGroup = group;
    mValid = true;
}

void cRemoteProcedure::remove() {
    if ((sRemoteProcedure::mpInstance) == nullptr) {
        return;
    }
    (sRemoteProcedure::mpInstance)->sRemoteProcedure::removeObject(this);
}

void cRemoteProcedure::addGroup(const MtString& group) {
    mRpcGroupList.insert(group);
}

bool cRemoteProcedure::process(cRemoteCall& call, s32 member) {
    if (mpParent != nullptr) {
        if (mpCallback != static_cast<cRemoteProcedure::PROCESS_CALLBACK>(0)) {
            (mpParent->*mpCallback)(call, member);
            return true;
        }
    }
    return false;
}

bool cRemoteProcedure::processRemoteCallDefault(cRemoteCall& call, bool isParallel, s32 member_id) {
    return false;
}

bool cRemoteProcedure::processRemoteCallBoth(cRemoteCall& call, s32 member_id) {
    bool result = false;
    IStateMachineRpcReceiver* t1 = getRpcReceiveStateMachine();
    if (t1 != nullptr && t1->processRemoteCallInStateMachine(call, true)) {
        result = true;
    } else {
        result = processRemoteCall(call, true, member_id);
    }
    t1 = getRpcReceiveStateMachine();
    if (t1 != nullptr && t1->processRemoteCallInStateMachine(call, false)) {
        result = true;
    } else {
        result = processRemoteCall(call, false, member_id) | result;
    }
    return result;
}

bool cRemoteProcedure::processRemoteCall(cRemoteCall& call, bool issParallel, s32 member_id) {
    return false;
}

IStateMachineRpcReceiver* cRemoteProcedure::getRpcReceiveStateMachine() {
    return nullptr;
}

inline cRemoteProcedure::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cRemoteProcedure::MyDTI cRemoteProcedure::DTI("cRemoteProcedure", &::MtObject::DTI, 96ul, 0u, 1u);

MtObject* cRemoteProcedure::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cRemoteProcedureAsync::getDTI() const {
    return cRemoteProcedureAsync::DTI;
}

__attribute__((weak)) void cRemoteProcedureAsync::procMsgMTFN_Async(cRemoteProcedureAsync::MsgMTFN_Async& call, s32 member_index) {
    DDON_STUB("cRemoteProcedureAsync::procMsgMTFN_Async")
    /* stub */
}

__attribute__((weak)) bool cRemoteProcedureAsync::processRemoteCall(cRemoteCall& rpc, bool isParallel, s32 member_id) {
    DDON_STUB("cRemoteProcedureAsync::processRemoteCall")
    return {};
}

inline cRemoteProcedureAsync::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cRemoteProcedureAsync::MyDTI cRemoteProcedureAsync::DTI("cRemoteProcedureAsync", &::cRemoteProcedure::DTI, 112ul, 0u, 0u);

__attribute__((weak)) MtObject* cRemoteProcedureAsync::MyDTI::newInstance() const {
    DDON_STUB("cRemoteProcedureAsync::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cRemoteProcedureAsync::MsgMTFN_Async::getDTI() const {
    return cRemoteProcedureAsync::MsgMTFN_Async::DTI;
}

inline cRemoteProcedureAsync::MsgMTFN_Async::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cRemoteProcedureAsync::MsgMTFN_Async::MyDTI cRemoteProcedureAsync::MsgMTFN_Async::DTI("cRemoteProcedureAsync::MsgMTFN_Async", &::cRemoteCall::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* cRemoteProcedureAsync::MsgMTFN_Async::MyDTI::newInstance() const {
    DDON_STUB("cRemoteProcedureAsync::MsgMTFN_Async::MyDTI::newInstance")
    return nullptr;
}

