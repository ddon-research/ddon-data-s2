// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtAllocatorEx.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtExHeapAllocator::getDTI() const {
    return MtExHeapAllocator::DTI;
}

void* MtExHeapAllocator::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtExHeapAllocator::DTI)->memAlloc(sz, align, MtExHeapAllocator::DTI.mID);
}

MtExHeapAllocator::MtExHeapAllocator(MT_CTSTR name, MtAllocator::TYPE type, size_t size, u32 header_num, u16 attr) {
    DDON_STUB("MtExHeapAllocator::MtExHeapAllocator")
    /* stub */
}

MtExHeapAllocator::~MtExHeapAllocator() {
    // Approximate from the ELF
    if (mpBuffer == nullptr) {
        return;
    }
    releaseHeapAll();
    MtMemory::memFree(static_cast<TYPE>(mType), mpBuffer, static_cast<void*>(nullptr));
}

void* MtExHeapAllocator::memAlloc(size_t size, u32 align) {
    return memAlloc(size, align, 0u, 0u);
}

void* MtExHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag) {
    return memAlloc(size, align, user_tag, 0u);
}

__attribute__((weak)) void* MtExHeapAllocator::memAlloc(size_t size, u32 align, u32 user_tag, u32 user_data) {
    DDON_STUB("MtExHeapAllocator::memAlloc")
    return nullptr;
}

void* MtExHeapAllocator::memAllocTail(size_t size, u32 align) {
    return memAllocTail(size, align, 0u, 0u);
}

void* MtExHeapAllocator::memAllocTail(size_t size, u32 align, u32 user_tag) {
    return memAllocTail(size, align, user_tag, 0u);
}

__attribute__((weak)) void* MtExHeapAllocator::memAllocTail(size_t size, u32 align, u32 user_tag, u32 user_data) {
    DDON_STUB("MtExHeapAllocator::memAllocTail")
    return nullptr;
}

__attribute__((weak)) void MtExHeapAllocator::memFree(void* padr) {
    DDON_STUB("MtExHeapAllocator::memFree")
    /* stub */
}

__attribute__((weak)) size_t MtExHeapAllocator::memSize(void* padr) {
    DDON_STUB("MtExHeapAllocator::memSize")
    return {};
}

__attribute__((weak)) size_t MtExHeapAllocator::getMaxAvailSize() {
    DDON_STUB("MtExHeapAllocator::getMaxAvailSize")
    return {};
}

__attribute__((weak)) bool MtExHeapAllocator::releaseHeap(u32 heap_index) {
    DDON_STUB("MtExHeapAllocator::releaseHeap")
    return {};
}

__attribute__((weak)) bool MtExHeapAllocator::releaseHeapAll() {
    DDON_STUB("MtExHeapAllocator::releaseHeapAll")
    return {};
}

__attribute__((weak)) bool MtExHeapAllocator::isEmptyFromHeap(u32 heap_index) {
    DDON_STUB("MtExHeapAllocator::isEmptyFromHeap")
    return {};
}

inline MtExHeapAllocator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtExHeapAllocator::MyDTI MtExHeapAllocator::DTI("MtExHeapAllocator", &::MtAllocator::DTI, 208ul, 0u, 0u);

__attribute__((weak)) MtObject* MtExHeapAllocator::MyDTI::newInstance() const {
    DDON_STUB("MtExHeapAllocator::MyDTI::newInstance")
    return nullptr;
}

