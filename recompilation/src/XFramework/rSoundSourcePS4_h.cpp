// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "rSoundSourcePS4_h.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtSynchronize.h"
#include "cResource.h"
#include "rSoundSource.h"
#include "rSoundStreamSourcePackage.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rSoundSourceAT9::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSourceAT9::MyDTI rSoundSourceAT9::DTI("rSoundSourceAT9", &::rSoundSource::DTI, 320ul, 0u, 0u);

inline rSoundSourceSeAT9::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSourceSeAT9::MyDTI rSoundSourceSeAT9::DTI("rSoundSourceSeAT9", &::rSoundSourceAT9::DTI, 320ul, 0u, 0u);

inline rSoundSourceStreamAT9::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSourceStreamAT9::MyDTI rSoundSourceStreamAT9::DTI("rSoundSourceStreamAT9", &::rSoundSourceAT9::DTI, 336ul, 0u, 0u);

__attribute__((weak)) MtObject* rSoundSourceAT9::MyDTI::newInstance() const {
    DDON_STUB("rSoundSourceAT9::MyDTI::newInstance")
    return nullptr;
}

rSoundSourceAT9::~rSoundSourceAT9() {
}

bool rSoundSourceAT9::checkNativeEncodeParameter(const u32 encodeParam) const {
    return mEncodeParam == encodeParam;
}

bool rSoundSourceAT9::load(MtStream& in) {
    MtAutoCriticalSection acs(&mCS);
    if (mSelfAllocation) {
        MtMemoryAllocator::getAllocator(rSoundSourceAT9::DTI)->memFree(mpBuffer);
        mpBuffer = nullptr;
        mSelfAllocation = false;
    }
    if (mpFile) {
        delete mpFile;
    }
    if (in.isKindOf(MtFileStream::DTI) || in.isKindOf(rSoundStreamSourcePackage::PackageFile::DTI)) {
        if (mOpenCtr != 0) {
            return false;
        }
        mpFile = new SoundFile;
        mpBuffer = nullptr;
    } else if (in.isKindOf(MtMemoryStream::DTI)) {
        MtMemoryStream& memory_stream = static_cast<MtMemoryStream&>(in);
        mpBuffer = memory_stream.getBuffer();
        mBufferLength = memory_stream.getLength();
    } else {
        mSelfAllocation = true;
        u32 length = in.getLength();
        void* pBuffer = MtMemoryAllocator::getAllocator(rSoundSource::DTI)->memAlloc(length, 16u, rSoundSource::DTI.getID());
        if (!pBuffer) {
            return false;
        }
        in.read(pBuffer, in.getLength());
        MtMemoryStream fileStream(pBuffer, in.getLength(), MtMemoryStream::MODE_READ);
        mpBuffer = pBuffer;
        mBufferLength = static_cast<MtStream&>(fileStream).getLength();
        mDescriptor.mStreamSize = static_cast<MtStream&>(fileStream).getLength();
        return initAT9(fileStream);
    }
    mDescriptor.mStreamSize = in.getLength();
    return initAT9(in);
}

__attribute__((weak)) bool rSoundSourceAT9::initAT9(MtStream& in) {
    DDON_STUB("rSoundSourceAT9::initAT9")
    return {};
}

__attribute__((weak)) MtObject* rSoundSourceSeAT9::MyDTI::newInstance() const {
    DDON_STUB("rSoundSourceSeAT9::MyDTI::newInstance")
    return nullptr;
}

rSoundSourceSeAT9::~rSoundSourceSeAT9() {
    // Approximate from the ELF
}

__attribute__((weak)) MtObject* rSoundSourceStreamAT9::MyDTI::newInstance() const {
    DDON_STUB("rSoundSourceStreamAT9::MyDTI::newInstance")
    return nullptr;
}

rSoundSourceStreamAT9::~rSoundSourceStreamAT9() {
    // Approximate from the ELF
}

bool rSoundSourceStreamAT9::prepareToBuffer() {
    if (mpStreamSourcePackage != nullptr) {
        mCS.lock();
        if (mpBuffer == nullptr) {
            u32 stream_size = mDescriptor.mStreamSize;
            void* pbuf = MtMemoryAllocator::getAllocator(rSoundSource::DTI)->memAlloc(stream_size, 16, rSoundSource::DTI.getID());
            if (pbuf == nullptr) {
                mCS.unlock();
                return false;
            }
            seek(0, nullptr);
            u32 read_size = read(pbuf, mDescriptor.mStreamSize, nullptr);
            if (read_size != mDescriptor.mStreamSize) {
                MtMemoryAllocator::getAllocator(DTI)->memFree(pbuf);
                mCS.unlock();
                return false;
            }
            delete mpFile;
            mpFile = nullptr;
            mpBuffer = pbuf;
            mBufferLength = mDescriptor.mStreamSize;
            mSelfAllocation = true;
        }
        mCS.unlock();
        return true;
    }
    return rSoundSource::prepareToBuffer();
}

u32 rSoundSourceStreamAT9::seek(u32 pos, u32* pid) {
    if (mpStreamSourcePackage != nullptr) {
        if (mpStreamSourcePackage->mOpenCtr == 0) {
            return 0;
        }
        u32 packagePos = pos + mPackageFileOffset;
        u32* pPackage = (pid != nullptr) ? pid : &mpStreamSourcePackage->mGlobalID;
        *pPackage = (packagePos < mpStreamSourcePackage->mDescriptor.mStreamSize) ? packagePos : mpStreamSourcePackage->mDescriptor.mStreamSize - 1;
        return *pPackage;
    }
    if (mOpenCtr == 0) {
        return 0;
    }
    u32* p = (pid != nullptr) ? pid : &mGlobalID;
    *p = (pos < mDescriptor.mStreamSize) ? pos : mDescriptor.mStreamSize - 1;
    return *p;
}

u32 rSoundSourceStreamAT9::read(void* pdest, u32 size, u32* pid) {
    if (mpStreamSourcePackage != nullptr) {
        return mpStreamSourcePackage->read(pdest, size, pid, mPackageFileOffset);
    } else {
        if (mOpenCtr != 0) {
            if (mpBuffer != nullptr) {
                u32 t0 = *((pid == nullptr) ? (&mGlobalID) : pid);
                u32 t1 = mBufferLength;
                memcpy(pdest, static_cast<char*>(mpBuffer) + t0, (t1 < (size + t0)) ? (t1 - t0) : size);
                u32 t2 = *((pid == nullptr) ? (&mGlobalID) : pid);
                *((pid == nullptr) ? (&mGlobalID) : pid) = t2 + ((t1 < (size + t0)) ? (t1 - t0) : size);
                mFilePosition = *((pid == nullptr) ? (&mGlobalID) : pid);
                return (t1 < (size + t0)) ? (t1 - t0) : size;
            } else {
                if (mpFile != nullptr) {
                    if (mpFile->isReadable()) {
                        if ((*((pid == nullptr) ? (&mGlobalID) : pid)) != mFilePosition) {
                            mpFile->seek(static_cast<s32>(*((pid == nullptr) ? (&mGlobalID) : pid)), MtStream::ORG_BEGIN);
                            u32 t3 = mpFile->read(pdest, size);
                            u32 t4 = *((pid == nullptr) ? (&mGlobalID) : pid);
                            *((pid == nullptr) ? (&mGlobalID) : pid) = t4 + t3;
                            mFilePosition = *((pid == nullptr) ? (&mGlobalID) : pid);
                            return t3;
                        } else {
                            u32 t3 = mpFile->read(pdest, size);
                            u32 t4 = *((pid == nullptr) ? (&mGlobalID) : pid);
                            *((pid == nullptr) ? (&mGlobalID) : pid) = t4 + t3;
                            mFilePosition = *((pid == nullptr) ? (&mGlobalID) : pid);
                            return t3;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    }
}

bool rSoundSourceStreamAT9::open() {
    if (mpStreamSourcePackage != nullptr) {
        mOpenCtr = mOpenCtr + 1;
        return true;
    } else {
        return this->rSoundSource::open();
    }
}

bool rSoundSourceStreamAT9::close() {
    if (mpStreamSourcePackage != nullptr) {
        mOpenCtr = mOpenCtr - 1;
        return true;
    } else {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if ((mpBuffer == nullptr) && (mpFile == nullptr)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
            return false;
        }
        s32 t0 = mOpenCtr;
        mOpenCtr = t0 - 1;
        if (t0 > 0) {
            if (mOpenCtr == 0) {
                if (mpFile != nullptr) {
                    mpFile->close();
                }
            }
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
            return true;
        } else {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
            return false;
        }
    }
}

static auto ddon_emit_0x01375180 __attribute__((used)) = &rSoundSourceStreamAT9::getSourcePackage;

static auto ddon_emit_0x01375190 __attribute__((used)) = &rSoundSourceStreamAT9::getPackageFileOffset;

const MtDTI& rSoundSourceAT9::getDTI() const {
    return rSoundSourceAT9::DTI;
}

MT_CTSTR rSoundSourceAT9::getExt() const {
    return "at9";
}

const MtDTI* rSoundSourceAT9::getDTINative() const {
    return &rSoundSourceAT9::DTI;
}

const MtDTI& rSoundSourceSeAT9::getDTI() const {
    return rSoundSourceSeAT9::DTI;
}

const MtDTI* rSoundSourceSeAT9::getDTINative() const {
    return &rSoundSourceSeAT9::DTI;
}

const MtDTI& rSoundSourceStreamAT9::getDTI() const {
    return rSoundSourceStreamAT9::DTI;
}

const MtDTI* rSoundSourceStreamAT9::getDTINative() const {
    return &rSoundSourceStreamAT9::DTI;
}

