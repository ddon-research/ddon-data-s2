// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cQuestMemoryPool.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nQuest.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestMemoryPool::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMemoryPool::MyDTI cQuestMemoryPool::DTI("cQuestMemoryPool", &::cQuestFunctionManagerBase::DTI, 0x1C210ul, 0u, 0u);

inline cQuestMemoryPool::cQuestMemoryCore::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMemoryPool::cQuestMemoryCore::MyDTI cQuestMemoryPool::cQuestMemoryCore::DTI("cQuestMemoryPool::cQuestMemoryCore", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cQuestMemoryPool::MyDTI::newInstance() const {
    return new (16u) cQuestMemoryPool;
}

void* cQuestMemoryPool::operator new(size_t sz, u32 align) {
    return cQuestMemoryPool::getAllocator()->memAlloc(sz, align, cQuestMemoryPool::DTI.getID());
}

nQuest::cQuestCommand* cQuestMemoryPool::allocQuestCommand(cQuestTask* pTask) {
    sQuestManagerExt::getInstance()->csLock();
    for (u32 i = 0; i < POOL_QUEST_COMMAND_SIZE; i++) {
        cQuestMemoryBlock<nQuest::cQuestCommand>& memBlock = mQuestCommandPool[i];
        if (!memBlock.isUsed()) {
            memBlock.setUsed(true);
            mUsedNum++;
            sQuestManagerExt::getInstance()->csUnlock();
            return memBlock.getManagedClass();
        }
    }
    sQuestManagerExt::getInstance()->csUnlock();
    return nullptr;
}

void cQuestMemoryPool::freeQuestCommand(nQuest::cQuestCommand* pCommand) {
    sQuestManagerExt::getInstance()->csLock();
    for (u32 i = 0; i < 2400; i++) {
        cQuestMemoryBlock<nQuest::cQuestCommand>& memBlock = mQuestCommandPool[i];
        // workaround
        if (reinterpret_cast<const nQuest::cQuestCommand*>(reinterpret_cast<const u8*>(&memBlock) + 0x10) == pCommand) {
            memBlock.setUsed(false);
            mUsedNum--;
            break;
        }
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMemoryPool::release() {
    if (mUsedNum == 0) {
        return;
    }
    for (u32 i = 0; i < 2400; i++) {
        cQuestMemoryBlock<nQuest::cQuestCommand>& memBlock = mQuestCommandPool[i];
        memBlock.setUsed(false);
    }
}

cQuestMemoryPool::cQuestMemoryPool() {
    mUsedNum = 0;
}

cQuestMemoryPool::~cQuestMemoryPool() {
}

void cQuestMemoryPool::createProperty(MtPropertyList& s) {
}

MtObject* cQuestMemoryPool::cQuestMemoryCore::MyDTI::newInstance() const {
    return new (16u) cQuestMemoryPool::cQuestMemoryCore;
}

cQuestMemoryPool::cQuestMemoryCore::~cQuestMemoryCore() {
}

void cQuestMemoryPool::cQuestMemoryCore::createProperty(MtPropertyList& s) {
}

const MtDTI& cQuestMemoryPool::cQuestMemoryCore::getDTI() const {
    return cQuestMemoryPool::cQuestMemoryCore::DTI;
}

const MtDTI& cQuestMemoryPool::getDTI() const {
    return cQuestMemoryPool::DTI;
}

inline bool cQuestMemoryPool::cQuestMemoryCore::isUsed() const {
    return mIsUsed;
}

