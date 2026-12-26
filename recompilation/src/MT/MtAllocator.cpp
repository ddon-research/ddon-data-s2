// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtBlockAllocator::~MtBlockAllocator() {
    MtMemory::memFree(getType(), mpBuffer, nullptr);
}

MtHeapAllocator::~MtHeapAllocator() {
    MtMemory::memFree(getType(), mpHead, nullptr);
}

MtVirtualAllocator::~MtVirtualAllocator() {
    MtMemory::memFree(TYPE_VIRTUAL, mpCommitFlag, nullptr);
}

const MtDTI& MtAllocator::getDTI() const {
    return MtAllocator::DTI;
}

MtAllocator::~MtAllocator() {
    MtMemory::detach(this);
}

void MtAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    MtMemory::attach(this);
    snprintf(mNameStr, sizeof(mNameStr), "%s", name);
    mNameStr[sizeof(mNameStr) - 1] = '\0';
    mName = mNameStr;
    mType = type;
    mAttr = attr;
    mTotalSize = 0;
    mMaxUsedSize = 0;
    mUsedSize = 0;
    mOwner = reinterpret_cast<uintptr>(scePthreadSelf());
}

void MtAllocator::createProperty(MtPropertyList& s) {
    createInformationProperty(s);
    createAttributeProperty(s);
    createStatisticProperty(s);
    createMapProperty(s);
}

MtUI* MtAllocator::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b26a60 __attribute__((used)) = &MtAllocator::getTotalSize;

static auto ddon_emit_0x01b26a80 __attribute__((used)) = &MtAllocator::getUsedSize;

static auto ddon_emit_0x01b26a90 __attribute__((used)) = &MtAllocator::getAvailSize;

size_t MtAllocator::getMaxAvailSize() {
    return 0;
}

void* MtAllocator::memAllocTail(size_t size, u32 align) {
    return nullptr;
}

void* MtAllocator::memAllocTail(size_t size, u32 align, u32 user_tag) {
    return nullptr;
}

void* MtAllocator::memAllocTail(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return nullptr;
}

void MtAllocator::setDmy(u32) {
}

void MtAllocator::createStatisticProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTotalSize", &mTotalSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUsedSize", &mUsedSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxUsedSize", &mMaxUsedSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Total", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getTotalSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Used", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getUsedSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Avail", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getAvailSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool MtAllocator::mJobSafe;

MtObject* MtAllocator::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& MtBlockAllocator::getDTI() const {
    return MtBlockAllocator::DTI;
}

__attribute__((weak)) void MtBlockAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    DDON_STUB("MtBlockAllocator::initializeAllocator")
    /* stub */
}

__attribute__((weak)) void MtBlockAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u32 block_size, u16 attr) {
    DDON_STUB("MtBlockAllocator::initializeAllocator")
    /* stub */
}

__attribute__((weak)) void* MtBlockAllocator::memAlloc(size_t size, u32 align) {
    DDON_STUB("MtBlockAllocator::memAlloc")
    return nullptr;
}

void* MtBlockAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align);
}

void* MtBlockAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return memAlloc(size, align);
}

__attribute__((weak)) void MtBlockAllocator::memFree(void* padr) {
    DDON_STUB("MtBlockAllocator::memFree")
    /* stub */
}

size_t MtBlockAllocator::memSize(void* padr) {
    return mBlockSize;
}

void MtBlockAllocator::createProperty(MtPropertyList& s) {
    this->MtAllocator::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlockNum", &mBlockNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlockSize", &mBlockSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmptyPt", &mEmptyPt, 1u, 0u);
}

__attribute__((weak)) MtObject* MtBlockAllocator::MyDTI::newInstance() const {
    DDON_STUB("MtBlockAllocator::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& MtDefaultAllocator::getDTI() const {
    return MtDefaultAllocator::DTI;
}

MtDefaultAllocator::MtDefaultAllocator() {
    initializeAllocator("Default", MtAllocator::TYPE_VIRTUAL, 0, 70);
}

void MtDefaultAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    MtAllocator::initializeAllocator(name, type, size, attr);
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align) {
    return memAlloc(size, align, 0u, 0u);
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align, user_tag, 0u);
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    lock();
    size_t tsize = size + align + 0x14;
    uintptr* padr = static_cast<uintptr*>(malloc(tsize));
    if (padr == nullptr) {
        unlock();
        return nullptr;
    }
    uintptr org = reinterpret_cast<uintptr>(padr);
    padr = reinterpret_cast<uintptr*>((org + align + 0x10) & ~(static_cast<uintptr>(align) - 1));
    padr[-1] = size;
    padr[-2] = org;
    mUsedSize += size;
    mTotalSize += size;
    unlock();
    return padr;
}

void MtDefaultAllocator::memFree(void* padr) {
    if (padr != nullptr) {
        uintptr* padr32 = static_cast<uintptr*>(padr);
        size_t size = padr32[-1];
        void* porg = reinterpret_cast<void*>(padr32[-2]);
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.lock();
        }
        mUsedSize -= size;
        mTotalSize -= size;
        free(porg);
        if ((mAttr & 2) != 0 || (mJobSafe && (mAttr & 4) != 0)) {
            mCS.unlock();
        }
    }
}

size_t MtDefaultAllocator::memSize(void* padr) {
    if (padr != nullptr) {
        return static_cast<size_t>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(padr) + -8));
    } else {
        return 0;
    }
}

MtObject* MtDefaultAllocator::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(MtDefaultAllocator::DTI)->memAlloc(sizeof(MtDefaultAllocator), 16u, MtDefaultAllocator::DTI.getID())) MtDefaultAllocator;
}

const MtDTI& MtHeapAllocator::getDTI() const {
    return MtHeapAllocator::DTI;
}

__attribute__((weak)) void MtHeapAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    DDON_STUB("MtHeapAllocator::initializeAllocator")
    /* stub */
}

void MtHeapAllocator::createProperty(MtPropertyList& s) {
    this->MtAllocator::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRealSize", &mRealSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakNo", &mBreakNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CalledNo", &mpHead->Called_no, 1u, 0u);
}

__attribute__((weak)) void* MtHeapAllocator::memAlloc(size_t size, u32 align_mask) {
    DDON_STUB("MtHeapAllocator::memAlloc")
    return nullptr;
}

void* MtHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align);
}

void* MtHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return memAlloc(size, align);
}

__attribute__((weak)) void MtHeapAllocator::memFree(void* pWork) {
    DDON_STUB("MtHeapAllocator::memFree")
    /* stub */
}

__attribute__((weak)) size_t MtHeapAllocator::memSize(void* pMem) {
    DDON_STUB("MtHeapAllocator::memSize")
    return {};
}

__attribute__((weak)) size_t MtHeapAllocator::getMaxAvailSize() {
    DDON_STUB("MtHeapAllocator::getMaxAvailSize")
    return {};
}

__attribute__((weak)) MtObject* MtHeapAllocator::MyDTI::newInstance() const {
    DDON_STUB("MtHeapAllocator::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& MtVirtualAllocator::getDTI() const {
    return MtVirtualAllocator::DTI;
}

__attribute__((weak)) void MtVirtualAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    DDON_STUB("MtVirtualAllocator::initializeAllocator")
    /* stub */
}

__attribute__((weak)) void MtVirtualAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t p_size, size_t v_size) {
    DDON_STUB("MtVirtualAllocator::initializeAllocator")
    /* stub */
}

__attribute__((weak)) void* MtVirtualAllocator::memAlloc(size_t size, u32 align) {
    DDON_STUB("MtVirtualAllocator::memAlloc")
    return nullptr;
}

void* MtVirtualAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align);
}

void* MtVirtualAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    return memAlloc(size, align);
}

__attribute__((weak)) void MtVirtualAllocator::memFree(void* padrs) {
    DDON_STUB("MtVirtualAllocator::memFree")
    /* stub */
}

__attribute__((weak)) size_t MtVirtualAllocator::memSize(void* padrs) {
    DDON_STUB("MtVirtualAllocator::memSize")
    return {};
}

void MtVirtualAllocator::createProperty(MtPropertyList& s) {
    this->MtAllocator::createProperty(s);
}

__attribute__((weak)) MtObject* MtVirtualAllocator::MyDTI::newInstance() const {
    DDON_STUB("MtVirtualAllocator::MyDTI::newInstance")
    return nullptr;
}

inline MtAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtAllocator::MyDTI MtAllocator::DTI("MtAllocator", &::MtObject::DTI, 104ul, 0u, 1u);

inline MtDefaultAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtDefaultAllocator::MyDTI MtDefaultAllocator::DTI("MtDefaultAllocator", &::MtAllocator::DTI, 104ul, 0u, 0u);

inline MtHeapAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtHeapAllocator::MyDTI MtHeapAllocator::DTI("MtHeapAllocator", &::MtAllocator::DTI, 1136ul, 0u, 0u);

inline MtBlockAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtBlockAllocator::MyDTI MtBlockAllocator::DTI("MtBlockAllocator", &::MtAllocator::DTI, 144ul, 0u, 0u);

inline MtVirtualAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtVirtualAllocator::MyDTI MtVirtualAllocator::DTI("MtVirtualAllocator", &::MtAllocator::DTI, 1304ul, 0u, 0u);

inline void MtAllocator::createAttributeProperty(MtPropertyList& s) {
    s << MtProperty(this, "mAttr", &mAttr, 0, 0);
}

inline void MtAllocator::createInformationProperty(MtPropertyList& s) {
    s << MtProperty(this, "mName", &mName, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "mType", &mType, MtProperty::ATTR_READONLY, 0);
}

inline void MtAllocator::createMapProperty(MtPropertyList& s) {
    s << MtProperty(this, MtProperty::TYPE_U32, "Map", reinterpret_cast<MT_MFUNC>(&MtAllocator::getUsedSize), reinterpret_cast<MT_MFUNC>(&MtAllocator::setDmy), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
}

inline void MtAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void MtBlockAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void MtDefaultAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void MtHeapAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void MtVirtualAllocator::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

