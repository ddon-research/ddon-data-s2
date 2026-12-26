// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rMovie.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void rMovie::usage() {
}

bool rMovie::isOnMemory() const {
    return false;
}

bool rMovie::isOnDisk() const {
    return false;
}

void* rMovie::getBuffer() const {
    return nullptr;
}

u32 rMovie::getBufferSize() const {
    return 0;
}

const char* rMovie::getPath() const {
    return nullptr;
}

MtObject* rMovie::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& rMovieOnDisk::getDTI() const {
    return rMovieOnDisk::DTI;
}

__attribute__((weak)) bool rMovieOnDisk::load(MtStream& in) {
    DDON_STUB("rMovieOnDisk::load")
    return {};
}

void rMovieOnDisk::clear() {
    // Approximate from the ELF
    if (mPath.value == nullptr) {
        return;
    }
    if (static_cast<const void*>("") == static_cast<const void*>(mPath.value->str)) {
        return;
    }
    if (__atomic_fetch_add(&mPath.value->ref, -1, __ATOMIC_SEQ_CST) == 1) {
        (MtString::mpAllocator)->memFree(static_cast<void*>(mPath.value));
    }
    mPath.value = nullptr;
}

bool rMovieOnDisk::isOnDisk() const {
    return true;
}

const char* rMovieOnDisk::getPath() const {
    return mPath.ptr();
}

MT_CTSTR rMovieOnDisk::getExt() const {
    return "mp4";
}

rMovieOnDisk::~rMovieOnDisk() {
    mPath = "";
}

MtObject* rMovieOnDisk::MyDTI::newInstance() const {
    return new (16u) rMovieOnDisk;
}

const MtDTI& rMovieOnDiskInterMediate::getDTI() const {
    return rMovieOnDiskInterMediate::DTI;
}

rMovieOnDiskInterMediate::~rMovieOnDiskInterMediate() {
}

__attribute__((weak)) MtObject* rMovieOnDiskInterMediate::MyDTI::newInstance() const {
    DDON_STUB("rMovieOnDiskInterMediate::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rMovieOnMemory::getDTI() const {
    return rMovieOnMemory::DTI;
}

bool rMovieOnMemory::load(MtStream& in) {
    clear();
    mStreamBufferSize = in.getLength();
    void* t0 = MtMemoryAllocator::getAllocator(rMovieOnMemory::DTI)->memAlloc(mStreamBufferSize, 16u);
    mpStreamBuffer = t0;
    in.read(t0, mStreamBufferSize);
    return true;
}

void rMovieOnMemory::clear() {
    MtMemoryAllocator::getAllocator(rMovieOnMemory::DTI)->memFree(mpStreamBuffer);
    mpStreamBuffer = nullptr;
}

bool rMovieOnMemory::isOnMemory() const {
    return true;
}

void* rMovieOnMemory::getBuffer() const {
    return mpStreamBuffer;
}

u32 rMovieOnMemory::getBufferSize() const {
    return mStreamBufferSize;
}

MT_CTSTR rMovieOnMemory::getExt() const {
    return "mem.mp4";
}

rMovieOnMemory::~rMovieOnMemory() {
    DDON_STUB("rMovieOnMemory::~rMovieOnMemory")
    /* stub */
}

__attribute__((weak)) MtObject* rMovieOnMemory::MyDTI::newInstance() const {
    DDON_STUB("rMovieOnMemory::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rMovieOnMemoryInterMediate::getDTI() const {
    return rMovieOnMemoryInterMediate::DTI;
}

rMovieOnMemoryInterMediate::~rMovieOnMemoryInterMediate() {
    // Approximate from the ELF
}

__attribute__((weak)) MtObject* rMovieOnMemoryInterMediate::MyDTI::newInstance() const {
    DDON_STUB("rMovieOnMemoryInterMediate::MyDTI::newInstance")
    return nullptr;
}

inline rMovie::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMovie::MyDTI rMovie::DTI("rMovie", &::cResource::DTI, 112ul, 0u, 1u);

inline rMovieOnMemory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMovieOnMemory::MyDTI rMovieOnMemory::DTI("rMovieOnMemory", &::rMovie::DTI, 128ul, 0u, 0u);

inline rMovieOnDisk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMovieOnDisk::MyDTI rMovieOnDisk::DTI("rMovieOnDisk", &::rMovie::DTI, 120ul, 0u, 0u);

inline rMovieOnMemoryInterMediate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMovieOnMemoryInterMediate::MyDTI rMovieOnMemoryInterMediate::DTI("rMovieOnMemoryInterMediate", &::rMovieOnMemory::DTI, 128ul, 0u, 0u);

inline rMovieOnDiskInterMediate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMovieOnDiskInterMediate::MyDTI rMovieOnDiskInterMediate::DTI("rMovieOnDiskInterMediate", &::rMovieOnDisk::DTI, 120ul, 0u, 0u);

inline rMovie::rMovie() {
    // unproven
    setAttribute(ATTR_NATIVE);
}

inline rMovie::~rMovie() {
    // unproven
}

inline void* rMovieOnDisk::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rMovieOnDisk::DTI)->memAlloc(sz, align, ::rMovieOnDisk::DTI.::MtDTI::getID());
}

inline rMovieOnDisk::rMovieOnDisk() {
    // unproven
    setAttribute(getAttr() | ATTR_STREAM);
}

