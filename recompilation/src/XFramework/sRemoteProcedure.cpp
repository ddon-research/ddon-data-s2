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

inline sRemoteProcedure::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sRemoteProcedure::MyDTI sRemoteProcedure::DTI("sRemoteProcedure", &::cSystem::DTI, 18544ul, 0u, 0u);

RPC_ID sRemoteProcedure::sAutoAllocatorTop;

sRemoteProcedure* sRemoteProcedure::mpInstance;

inline sRemoteProcedure::cTemporaryRemoteCall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sRemoteProcedure::cTemporaryRemoteCall::MyDTI sRemoteProcedure::cTemporaryRemoteCall::DTI("sRemoteProcedure::cTemporaryRemoteCall", &::cRemoteCall::DTI, 32ul, 0u, 0u);

MtObject* sRemoteProcedure::MyDTI::newInstance() const {
    return new (16u) sRemoteProcedure;
}

void sRemoteProcedure::makeGroup(MT_CTSTR group_name) {
    DGroupMap::iterator itr = mGroupMap.find(group_name);
    if (itr == mGroupMap.end()) {
        std::pair<DGroupMap::iterator, bool> result = mGroupMap.insert(std::make_pair(group_name, DGroupMap::mapped_type()));
        if (result.second) {
            result.first->second.resize(1);
        }
    }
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

void sRemoteProcedure::sFuncUpdateParallel(cRemoteProcedure* object) {
    if (object == nullptr) {
        return;
    }
    if (!object->mKill) {
        return;
    }
    delete object;
}

void sRemoteProcedure::sync() {
    TCallForAny(sFuncUpdateSerial, false, ++sFrameIndex);
}

void sRemoteProcedure::init() {
    sRemoteProcedure::sAutoAllocatorTop = 1000;
    mAutoAllocator = 1000;
    mSystemAllocator = 0;
    mSynchronizerAllocator = 0;
    mHealthCheckerAllocator = 0;
    mUseTemporary = false;
}

void sRemoteProcedure::final() {
    clearTemporaryAll();
    TCallForAny(sFuncResetObject, false, ++sFrameIndex);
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

void sRemoteProcedure::reset() {
    final();
    init();
}

void sRemoteProcedure::createPropertyProcedures(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "cRemoteProcedure", reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::getElement), reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::setElement), 160u, reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::getElementNum), reinterpret_cast<MT_MFUNC>(&::sRemoteProcedure::setElementNum));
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

void sRemoteProcedure::setElement(cRemoteProcedure* proc, u32) {
}

u32 sRemoteProcedure::getElementNum() {
    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 48);
}

void sRemoteProcedure::setElementNum(u32 num) {
}

void sRemoteProcedure::createPropertyTrace(MtPropertyList& s) {
}

void sRemoteProcedure::createProperty(MtPropertyList& s) {
}

MtUI* sRemoteProcedure::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sRemoteProcedure::makeCategory(MT_CTSTR group_name) {
    DGroupMap::iterator itr = mGroupMap.find(group_name);
    if (itr == mGroupMap.end()) {
        std::pair<DGroupMap::iterator, bool> result = mGroupMap.insert(std::make_pair(group_name, DGroupMap::mapped_type()));
        if (result.second) {
            result.first->second.resize(1);
        }
    }
}

bool sRemoteProcedure::addObject(cRemoteProcedure* object, RPC_ID proc_id, const MtString& group) {
    DGroupMap::iterator group_itr = mGroupMap.find(group);
    if (proc_id == 0) {
        object->setID(mAutoAllocator++);
    } else if (proc_id < ID_APPLICATION) {
        object->setID(proc_id);
    } else if (proc_id < sAutoAllocatorTop) {
        object->setID(proc_id);
    } else {
        return false;
    }
    DObjIDList::iterator itr = mIdMap.find(proc_id);
    lock();
    mIdMap.insert(std::make_pair(object->getID(), object));
    SParallelNode& line_node = group_itr->second[object->mParallelLine];
    addObjectToParallelNode(line_node, object);
    object->addGroup(group_itr->first);
    unlock();
    return true;
}

void sRemoteProcedure::addObjectToParallelNode(sRemoteProcedure::SParallelNode& parallelNode, cRemoteProcedure* object) {
    DObjIndexMap::iterator itr = parallelNode.mObjMap.find(object->getID());
    if (itr != parallelNode.mObjMap.end()) {
        return;
    }
    if (parallelNode.mNextEmptyIndex != 0xfffffffe) {
        u32 emptyIndex = parallelNode.mNextEmptyIndex;
        parallelNode.mNextEmptyIndex = parallelNode.mObjList[emptyIndex].mNextEmpty;
        parallelNode.mObjList[emptyIndex].mpObj = object;
        parallelNode.mObjList[emptyIndex].mNextEmpty = 0xffffffff;
        parallelNode.mObjMap[object->getID()] = emptyIndex;
    } else {
        parallelNode.mObjList.push_back(SNode(object, 0xffffffff));
        parallelNode.mObjMap[object->getID()] = static_cast<u32>(parallelNode.mObjList.size()) - 1;
    }
}

cRemoteProcedure* sRemoteProcedure::getObject(RPC_ID rpc_id) {
    DObjIDList::const_iterator itr = mIdMap.find(rpc_id);
    if (itr != mIdMap.end()) {
        return itr->second;
    }
    return nullptr;
}

void sRemoteProcedure::removeObject(cRemoteProcedure* object) {
    lock();
    RPC_ID id;
    cRemoteProcedure::DGroupList::iterator end = object->mRpcGroupList.end();
    for (cRemoteProcedure::DGroupList::iterator itr = object->mRpcGroupList.begin(); itr != end; ++itr) {
        SParallelNode& node = mGroupMap[*itr][object->mParallelLine];
        DObjIndexMap::iterator found = node.mObjMap.find(object->getID());
        if (found != node.mObjMap.end()) {
            node.mObjList[found->second].mNextEmpty = node.mNextEmptyIndex;
            node.mObjList[found->second].mpObj = nullptr;
            node.mNextEmptyIndex = found->second;
            id = object->getID();
            node.mObjMap.erase(id);
        }
    }
    object->mRpcGroupList.clear();
    id = object->getID();
    mIdMap.erase(id);
    object->setID(0);
    unlock();
}

void sRemoteProcedure::addTemporary(RPC_ID id, cRemoteCall& call, s32 from_id) {
    MtObject* obj = mDataTemporary.pop(&id);
    if (obj) {
        MtArray* pa = static_cast<MtArray*>(obj->cast(MtArray::DTI));
        pa->add(new (16u) cTemporaryRemoteCall(&call, from_id));
    } else {
        MtArray* p = new (16u) MtArray;
        p->setAutoDelete(true);
        p->add(new (16u) cTemporaryRemoteCall(&call, from_id));
        mDataTemporary.add(&id, p);
    }
}

void sRemoteProcedure::setUserLocation(u32 range) {
    sRemoteProcedure::sAutoAllocatorTop = range + (sRemoteProcedure::sAutoAllocatorTop);
    mAutoAllocator = sRemoteProcedure::sAutoAllocatorTop;
}

MtObject* sRemoteProcedure::cTemporaryRemoteCall::MyDTI::newInstance() const {
    return new (16u) sRemoteProcedure::cTemporaryRemoteCall;
}

sRemoteProcedure::cTemporaryRemoteCall::~cTemporaryRemoteCall() {
    if (mpObject != nullptr) {
        delete mpObject;
        mpObject = nullptr;
    }
}

const MtDTI& sRemoteProcedure::cTemporaryRemoteCall::getDTI() const {
    return sRemoteProcedure::cTemporaryRemoteCall::DTI;
}

const MtDTI& sRemoteProcedure::getDTI() const {
    return sRemoteProcedure::DTI;
}

inline void sRemoteProcedure::sFuncResetObject(cRemoteProcedure* object) {
    // unproven
}

inline void sRemoteProcedure::sFuncUpdateSerial(cRemoteProcedure* object) {
    // unproven
    if (object == nullptr) {
        return;
    }
    if (!object->isKill()) {
        return;
    }
    delete object;
}

inline sRemoteProcedure::cTemporaryRemoteCall::cTemporaryRemoteCall(MtObject* obj, s32 from_id) {
    // unproven
    mpObject = obj->getDTI().newInstance();
    memcpy(mpObject, obj, obj->getDTI().getSize());
    mFromId = from_id;
}

template <typename Func>
void sRemoteProcedure::TCallForAnyInGroup(sRemoteProcedure::DParallelList& parallelList, Func func, bool isParallel, u32 frameIndex) {
    u32 line_num = parallelList.size();
    for (u32 line_index = 0; line_index < line_num; line_index++) {
        if (isParallel) {
            lock();
        }
        SParallelNode& lineNode = parallelList[line_index];
        u32 size = lineNode.mObjList.size();
        for (u32 i = 0; i < size; i++) {
            SNode& node = lineNode.mObjList[i];
            if (node.mNextEmpty == 0xffffffff) {
                if (node.mpObj->mLastUpdateIndex != frameIndex) {
                    node.mpObj->mLastUpdateIndex = frameIndex;
                    func(node.mpObj);
                }
            }
        }
        if (isParallel) {
            unlock();
        }
    }
}

template void sRemoteProcedure::TCallForAnyInGroup<void(*)(cRemoteProcedure*)>(MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >&, void(*)(cRemoteProcedure*), bool, unsigned int);

#ifdef _CPPLIB_VER
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > > > > std::_Tree<std::_Tmap_traits<MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >, std::less<MtString>, MtStlAllocator<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > >, false> >::find(const MtString&);
#endif

#ifdef _CPPLIB_VER
template MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >& std::map<MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >, std::less<MtString>, MtStlAllocator<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > > >::operator[](const MtString&);
#endif

#if __cplusplus < 201402L
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, unsigned int> > > > std::_Tree<std::_Tmap_traits<unsigned int, unsigned int, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, unsigned int> >, false> >::erase(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, unsigned int> > > >);
#endif

#if __cplusplus < 201402L
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, cRemoteProcedure*> > > > std::_Tree<std::_Tmap_traits<unsigned int, cRemoteProcedure*, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, cRemoteProcedure*> >, false> >::erase(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, cRemoteProcedure*> > > >);
#endif

#ifdef _CPPLIB_VER
template long unsigned int std::_Tree<std::_Tmap_traits<unsigned int, cRemoteProcedure*, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, cRemoteProcedure*> >, false> >::erase(const unsigned int&);
#endif

#ifdef _CPPLIB_VER
template long unsigned int std::_Tree<std::_Tmap_traits<unsigned int, unsigned int, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, unsigned int> >, false> >::erase(const unsigned int&);
#endif

#ifdef _CPPLIB_VER
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, unsigned int> > > > std::_Tree<std::_Tmap_traits<unsigned int, unsigned int, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, unsigned int> >, false> >::_Insert_at<std::pair<const unsigned int, unsigned int>&, std::_Tree_node<std::pair<const unsigned int, unsigned int>, void*>*>(bool, std::_Tree_node<std::pair<const unsigned int, unsigned int>, void*>*, std::pair<const unsigned int, unsigned int>&, std::_Tree_node<std::pair<const unsigned int, unsigned int>, void*>*);
#endif

#if __cplusplus < 201402L
template std::pair<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, unsigned int> > > >, bool> std::_Tree<std::_Tmap_traits<unsigned int, unsigned int, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, unsigned int> >, false> >::_Insert_nohint<std::pair<const unsigned int, unsigned int>&, std::_Tree_node<std::pair<const unsigned int, unsigned int>, void*>*>(bool, std::pair<const unsigned int, unsigned int>&, std::_Tree_node<std::pair<const unsigned int, unsigned int>, void*>*);
#endif

#ifdef _CPPLIB_VER
template void std::vector<sRemoteProcedure::SNode, MtStlAllocator<sRemoteProcedure::SNode> >::_Reserve(long unsigned int);
#endif

#ifdef _CPPLIB_VER
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > > > > std::_Tree<std::_Tmap_traits<MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >, std::less<MtString>, MtStlAllocator<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > >, false> >::_Insert_hint<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >&, std::_Tree_node<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >, void*>*>(std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > > > >, std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >&, std::_Tree_node<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >, void*>*);
#endif

#ifdef _CPPLIB_VER
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > > > > std::_Tree<std::_Tmap_traits<MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >, std::less<MtString>, MtStlAllocator<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > >, false> >::_Insert_at<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >&, std::_Tree_node<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >, void*>*>(bool, std::_Tree_node<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >, void*>*, std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >&, std::_Tree_node<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >, void*>*);
#endif

#if __cplusplus < 201402L
template std::pair<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > > > >, bool> std::_Tree<std::_Tmap_traits<MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >, std::less<MtString>, MtStlAllocator<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > > >, false> >::_Insert_nohint<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >&, std::_Tree_node<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >, void*>*>(bool, std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >&, std::_Tree_node<std::pair<const MtString, MtStlVector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> > >, void*>*);
#endif

#if __cplusplus < 201402L
template std::pair<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, cRemoteProcedure*> > > >, bool> std::_Tree<std::_Tmap_traits<unsigned int, cRemoteProcedure*, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, cRemoteProcedure*> >, false> >::_Insert_nohint<std::pair<const unsigned int, cRemoteProcedure*>&, std::_Tree_node<std::pair<const unsigned int, cRemoteProcedure*>, void*>*>(bool, std::pair<const unsigned int, cRemoteProcedure*>&, std::_Tree_node<std::pair<const unsigned int, cRemoteProcedure*>, void*>*);
#endif

#ifdef _CPPLIB_VER
template std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned int, cRemoteProcedure*> > > > std::_Tree<std::_Tmap_traits<unsigned int, cRemoteProcedure*, std::less<unsigned int>, MtStlAllocator<std::pair<const unsigned int, cRemoteProcedure*> >, false> >::_Insert_at<std::pair<const unsigned int, cRemoteProcedure*>&, std::_Tree_node<std::pair<const unsigned int, cRemoteProcedure*>, void*>*>(bool, std::_Tree_node<std::pair<const unsigned int, cRemoteProcedure*>, void*>*, std::pair<const unsigned int, cRemoteProcedure*>&, std::_Tree_node<std::pair<const unsigned int, cRemoteProcedure*>, void*>*);
#endif

#ifdef _CPPLIB_VER
template void std::vector<sRemoteProcedure::SParallelNode, MtStlAllocator<sRemoteProcedure::SParallelNode> >::_Xlen() const;
#endif
