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

MtObject* rMovie::MyDTI::newInstance() const {
    return nullptr;
}

void rMovie::usage() {
}

MtObject* rMovieOnMemory::MyDTI::newInstance() const {
    return new (16u) rMovieOnMemory;
}

rMovieOnMemory::~rMovieOnMemory() {
    ::MtMemoryAllocator::getAllocator(::rMovieOnMemory::DTI)->memFree(mpStreamBuffer);
    mpStreamBuffer = nullptr;
}

void rMovieOnMemory::clear() {
    MtMemoryAllocator::getAllocator(rMovieOnMemory::DTI)->memFree(mpStreamBuffer);
    mpStreamBuffer = nullptr;
}

bool rMovieOnMemory::load(MtStream& in) {
    clear();
    mStreamBufferSize = in.getLength();
    void* t0 = MtMemoryAllocator::getAllocator(rMovieOnMemory::DTI)->memAlloc(mStreamBufferSize, 16u);
    mpStreamBuffer = t0;
    in.read(t0, mStreamBufferSize);
    return true;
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

MtObject* rMovieOnDisk::MyDTI::newInstance() const {
    return new (16u) rMovieOnDisk;
}

rMovieOnDisk::~rMovieOnDisk() {
    mPath = "";
}

void rMovieOnDisk::clear() {
    mPath = "";
}

bool rMovieOnDisk::load(MtStream& in) {
    clear();
    if (!in.isKindOf(::MtFileStream::DTI)) {
        return false;
    }
    MtFileStream& fin = static_cast<MtFileStream&>(in);
    mPath = fin.getPath();
    return true;
}

bool rMovieOnDisk::isOnDisk() const {
    return true;
}

const char* rMovieOnDisk::getPath() const {
    return mPath.ptr();
}

MtObject* rMovieOnMemoryInterMediate::MyDTI::newInstance() const {
    return new (16u) rMovieOnMemoryInterMediate;
}

rMovieOnMemoryInterMediate::~rMovieOnMemoryInterMediate() {
}

MtObject* rMovieOnDiskInterMediate::MyDTI::newInstance() const {
    return new (16u) rMovieOnDiskInterMediate;
}

rMovieOnDiskInterMediate::~rMovieOnDiskInterMediate() {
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

const MtDTI& rMovieOnMemory::getDTI() const {
    return rMovieOnMemory::DTI;
}

MT_CTSTR rMovieOnMemory::getExt() const {
    return "mem.mp4";
}

const MtDTI& rMovieOnDisk::getDTI() const {
    return rMovieOnDisk::DTI;
}

MT_CTSTR rMovieOnDisk::getExt() const {
    return "mp4";
}

const MtDTI& rMovieOnMemoryInterMediate::getDTI() const {
    return rMovieOnMemoryInterMediate::DTI;
}

const MtDTI& rMovieOnDiskInterMediate::getDTI() const {
    return rMovieOnDiskInterMediate::DTI;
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

inline void* rMovieOnDiskInterMediate::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rMovieOnDiskInterMediate::DTI.::MtDTI::getID());
}

inline rMovieOnDiskInterMediate::rMovieOnDiskInterMediate() {
    setAttribute(ATTR_INTERMEDIATE | ATTR_STREAM);
}

inline void* rMovieOnMemory::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rMovieOnMemory::DTI.::MtDTI::getID());
}

inline rMovieOnMemory::rMovieOnMemory() : mpStreamBuffer(nullptr), mStreamBufferSize(0) {
    // unproven
}

inline void* rMovieOnMemoryInterMediate::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rMovieOnMemoryInterMediate::DTI.::MtDTI::getID());
}

inline rMovieOnMemoryInterMediate::rMovieOnMemoryInterMediate() {
    setAttribute(ATTR_INTERMEDIATE);
}

