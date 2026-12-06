// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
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

MtDefaultAllocator::~MtDefaultAllocator() {
    DDON_STUB("MtDefaultAllocator::~MtDefaultAllocator")
    /* stub */
}

const MtDTI& MtAllocator::getDTI() const {
    return MtAllocator::DTI;
}

MtAllocator::~MtAllocator() {
    DDON_STUB("MtAllocator::~MtAllocator")
    /* stub */
}

__attribute__((weak)) void MtAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    DDON_STUB("MtAllocator::initializeAllocator")
    /* stub */
}

__attribute__((weak)) void MtAllocator::createProperty(MtPropertyList& s) {
    DDON_STUB("MtAllocator::createProperty")
    /* stub */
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

__attribute__((weak)) void MtAllocator::setDmy(u32) {
}

void MtAllocator::createStatisticProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTotalSize", &mTotalSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUsedSize", &mUsedSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxUsedSize", &mMaxUsedSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Total", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getTotalSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Used", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getUsedSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U64, "Avail", reinterpret_cast<MT_MFUNC>(&::MtAllocator::getAvailSize), reinterpret_cast<MT_MFUNC>(&::MtAllocator::setDmy), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

inline MtAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtAllocator::MyDTI MtAllocator::DTI("MtAllocator", &::MtObject::DTI, 104ul, 0u, 1u);

bool MtAllocator::mJobSafe;

MtObject* MtAllocator::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& MtDefaultAllocator::getDTI() const {
    return MtDefaultAllocator::DTI;
}

MtDefaultAllocator::MtDefaultAllocator() {
    DDON_STUB("MtDefaultAllocator::MtDefaultAllocator")
    /* stub */
}

__attribute__((weak)) void MtDefaultAllocator::initializeAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u16 attr) {
    DDON_STUB("MtDefaultAllocator::initializeAllocator")
    /* stub */
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align) {
    return memAlloc(size, align, 0u, 0u);
}

void* MtDefaultAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align, user_tag, 0u);
}

__attribute__((weak)) void* MtDefaultAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    DDON_STUB("MtDefaultAllocator::memAlloc")
    return nullptr;
}

__attribute__((weak)) void MtDefaultAllocator::memFree(void* padr) {
    DDON_STUB("MtDefaultAllocator::memFree")
    /* stub */
}

size_t MtDefaultAllocator::memSize(void* padr) {
    // Approximate from the ELF
    if (padr != nullptr) {
        return static_cast<size_t>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(padr) + -8));
    } else {
        return 0;
    }
}

inline MtDefaultAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtDefaultAllocator::MyDTI MtDefaultAllocator::DTI("MtDefaultAllocator", &::MtAllocator::DTI, 104ul, 0u, 0u);

__attribute__((weak)) MtObject* MtDefaultAllocator::MyDTI::newInstance() const {
    DDON_STUB("MtDefaultAllocator::MyDTI::newInstance")
    return nullptr;
}

