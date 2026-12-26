// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sRemoteProcedure.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStlAllocator.h"
#include "../MT/MtStlCustom.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cRemoteCall.h"
#include "cRemoteProcedure.h"
#include "cSystem.h"
#include "nNetworkCoder.h"
#include "sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
u32 sFrameIndex;
}

const MtDTI& sRemoteProcedure::getDTI() const {
    return sRemoteProcedure::DTI;
}

__attribute__((noinline)) sRemoteProcedure::~sRemoteProcedure() {
    DDON_STUB("sRemoteProcedure::~sRemoteProcedure")
    /* stub */
}

void sRemoteProcedure::move() {
    const u32 frameIndex = ++sFrameIndex;
    DGroupMap::iterator itr = mGroupMap.begin();
    DGroupMap::iterator itr_end = mGroupMap.end();
    for (; itr != itr_end; ++itr) {
        TCallForAnyInGroup(itr->second, sFuncUpdateParallel, true, frameIndex);
    }
}

__attribute__((weak)) void sRemoteProcedure::sync() {
    DDON_STUB("sRemoteProcedure::sync")
    /* stub */
}

void sRemoteProcedure::init() {
    sRemoteProcedure::sAutoAllocatorTop = 1000;
    mAutoAllocator = 1000;
    mSystemAllocator = 0;
    mSynchronizerAllocator = 0;
    mHealthCheckerAllocator = 0;
    mUseTemporary = false;
}

__attribute__((weak)) void sRemoteProcedure::final() {
    DDON_STUB("sRemoteProcedure::final")
    /* stub */
}

void sRemoteProcedure::reset() {
    final();
    init();
}

void sRemoteProcedure::createPropertyProcedures(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "cRemoteProcedure", reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::getElement), reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::setElement), 160u, reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::getElementNum), reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::setElementNum));
}

void sRemoteProcedure::createPropertyTrace(MtPropertyList& s) {
}

void sRemoteProcedure::createProperty(MtPropertyList& s) {
}

MtUI* sRemoteProcedure::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sRemoteProcedure::makeCategory(MT_CTSTR group_name) {
    DDON_STUB("sRemoteProcedure::makeCategory")
    /* stub */
}

__attribute__((weak)) void sRemoteProcedure::makeGroup(MT_CTSTR group_name) {
    DDON_STUB("sRemoteProcedure::makeGroup")
    /* stub */
}

__attribute__((weak)) bool sRemoteProcedure::addObject(cRemoteProcedure* object, RPC_ID proc_id, const MtString& group) {
    DDON_STUB("sRemoteProcedure::addObject")
    return {};
}

__attribute__((weak)) void sRemoteProcedure::removeObject(cRemoteProcedure* object) {
    DDON_STUB("sRemoteProcedure::removeObject")
    /* stub */
}

cRemoteProcedure* sRemoteProcedure::getObject(RPC_ID rpc_id) {
    DObjIDList::const_iterator itr = mIdMap.find(rpc_id);
    if (itr != mIdMap.end()) {
        return itr->second;
    }
    return nullptr;
}

void sRemoteProcedure::setUserLocation(u32 range) {
    sRemoteProcedure::sAutoAllocatorTop = range + (sRemoteProcedure::sAutoAllocatorTop);
    mAutoAllocator = sRemoteProcedure::sAutoAllocatorTop;
}

void sRemoteProcedure::receiveNetwork(s32 member_id, u8* data_ptr, u32 data_size) {
    MtMemoryStream stream(data_ptr, data_size, 1);
    u32 rpc_id;
    {
        nNetwork::Decoder dec(stream);
        rpc_id = dec.readU32();
    }
    cRemoteCall* pRpc = cRemoteCall::newInstance(stream);
    if (pRpc != nullptr) {
        cRemoteProcedure* pUnit = getObject(rpc_id);
        if (pUnit != nullptr) {
            pUnit->processRemoteCallBoth(*pRpc, member_id);
        } else if (sRemoteProcedure::getInstance()->mUseTemporary) {
            sRemoteProcedure::getInstance()->addTemporary(rpc_id, *pRpc, member_id);
        }
        delete pRpc;
    }
}

__attribute__((weak)) void sRemoteProcedure::addObjectToParallelNode(sRemoteProcedure::SParallelNode& parallelNode, cRemoteProcedure* object) {
    DDON_STUB("sRemoteProcedure::addObjectToParallelNode")
    /* stub */
}

cRemoteProcedure* sRemoteProcedure::getElement(u32 index) {
    if (index < mIdMap.size()) {
        DObjIDList::iterator itr = mIdMap.begin();
        for (; index != 0; index--) {
            ++itr;
        }
        return itr->second;
    }
    return nullptr;
}

u32 sRemoteProcedure::getElementNum() {
    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 48);
}

void sRemoteProcedure::setElement(cRemoteProcedure* proc, u32) {
}

void sRemoteProcedure::setElementNum(u32 num) {
}

void sRemoteProcedure::sFuncUpdateParallel(cRemoteProcedure* object) {
    if (object == nullptr) {
        return;
    }
    if (!object->mKill) {
        return;
    }
    delete object;
}

__attribute__((weak)) void sRemoteProcedure::addTemporary(RPC_ID id, cRemoteCall& call, s32 from_id) {
    DDON_STUB("sRemoteProcedure::addTemporary")
    /* stub */
}

void sRemoteProcedure::clearTemporaryAll() {
    for (u32 i = 0; i < mDataTemporary.size(); i++) {
        MtObject* t0 = mDataTemporary.at(i);
        if (!t0->isKindOf(MtArray::DTI)) {
            t0 = nullptr;
        }
        MtArray* pArray = static_cast<MtArray*>(t0);
        pArray->deleteAll(true);
        mDataTemporary.del(i);
        delete pArray;
    }
    mDataTemporary.clear();
}

inline sRemoteProcedure::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sRemoteProcedure::MyDTI sRemoteProcedure::DTI("sRemoteProcedure", &::cSystem::DTI, 18544ul, 0u, 0u);

RPC_ID sRemoteProcedure::sAutoAllocatorTop;

sRemoteProcedure* sRemoteProcedure::mpInstance;

MtObject* sRemoteProcedure::MyDTI::newInstance() const {
    return new (16u) sRemoteProcedure;
}

const MtDTI& sRemoteProcedure::cTemporaryRemoteCall::getDTI() const {
    return sRemoteProcedure::cTemporaryRemoteCall::DTI;
}

sRemoteProcedure::cTemporaryRemoteCall::~cTemporaryRemoteCall() {
    if (mpObject != nullptr) {
        delete mpObject;
        mpObject = nullptr;
    }
}

inline sRemoteProcedure::cTemporaryRemoteCall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sRemoteProcedure::cTemporaryRemoteCall::MyDTI sRemoteProcedure::cTemporaryRemoteCall::DTI("sRemoteProcedure::cTemporaryRemoteCall", &::cRemoteCall::DTI, 32ul, 0u, 0u);

MtObject* sRemoteProcedure::cTemporaryRemoteCall::MyDTI::newInstance() const {
    return new (16u) sRemoteProcedure::cTemporaryRemoteCall;
}

