// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "rSoundSource.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtSynchronize.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rSoundSource::getDTI() const {
    return rSoundSource::DTI;
}

rSoundSource::rSoundSource() {
    mDTIChild = rSoundSource::DTI;
    mAttr = 16;
    mOpenCtr = 0;
    mpFile = nullptr;
    mSelfAllocation = false;
    memset(&mTimeStamp, 0, sizeof(mTimeStamp));
    memset(&mDescriptor, 0, sizeof(mDescriptor));
    mFilePosition = 0;
    mBufferLength = 0;
    mGlobalID = 0;
    mpBuffer = nullptr;
    mMarkerIDToIndexTblNum = 0;
    mpMarkerIDToIndexTbl = nullptr;
    mpMarker = nullptr;
}

__attribute__((noinline)) rSoundSource::~rSoundSource() {
    DDON_STUB("rSoundSource::~rSoundSource")
    /* stub */
}

MtUI* rSoundSource::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rSoundSource::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Channels", &mDescriptor.mChannels, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SampleRate", &mDescriptor.mSampleRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BitPerSample", &mDescriptor.mBits, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BitRate", &mDescriptor.mBitRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Duration", &mDescriptor.mDuration, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Samples", &mDescriptor.mSamples, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Format", &mDescriptor.mFormat, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "MarkerNum", &mDescriptor.mMarkerNum, 1u, 0u);
}

__attribute__((weak)) bool rSoundSource::load(MtStream& in) {
    DDON_STUB("rSoundSource::load")
    return {};
}

void rSoundSource::initIdentifier(u32* pid) const {
    *pid = 0;
}

__attribute__((weak)) bool rSoundSource::prepareToBuffer() {
    DDON_STUB("rSoundSource::prepareToBuffer")
    return {};
}

__attribute__((weak)) bool rSoundSource::open() {
    DDON_STUB("rSoundSource::open")
    return {};
}

bool rSoundSource::close() {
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

u32 rSoundSource::read(void* pdest, u32 size, u32* pid) {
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

void rSoundSource::seekSampleStart(u32* pid) {
    u32 t0 = getSampleStartPos();
    if (mOpenCtr == 0) {
        return;
    }
    *((pid == nullptr) ? (&mGlobalID) : pid) = (t0 < mDescriptor.mStreamSize) ? t0 : (mDescriptor.mStreamSize - 1u);
}

void rSoundSource::seekLoopStart(u32* pid) {
    if (mDescriptor.mLoopStart == mDescriptor.mLoopEnd) {
        return;
    }
    u32 t0 = getLoopStartPos();
    if (mOpenCtr == 0) {
        return;
    }
    *((pid == nullptr) ? (&mGlobalID) : pid) = (t0 < mDescriptor.mStreamSize) ? t0 : (mDescriptor.mStreamSize - 1u);
}

u32 rSoundSource::getLength() const {
    return mDescriptor.mStreamSize;
}

void* rSoundSource::getBuffer() const {
    return mpBuffer;
}

const rSoundSource::Descriptor& rSoundSource::getDescriptor() const {
    return mDescriptor;
}

u32 rSoundSource::getChannelNum() const {
    return mDescriptor.mChannels;
}

u32 rSoundSource::getLoopStartPos() const {
    return 0;
}

u32 rSoundSource::getLoopEndPos() const {
    return 0;
}

u32 rSoundSource::getSampleStartPos() const {
    return 0;
}

bool rSoundSource::createStreamingData(void*, u32) const {
    return false;
}

bool rSoundSource::loadBuffer(rSoundSource::STREAM_CONTEXT*) {
    return false;
}

u32 rSoundSource::getStreamingBufferSize() const {
    return 0;
}

bool rSoundSource::getPlayBuffer(void* * ppBuffer, u32* pSize, void* pContext) {
    if (ppBuffer != nullptr) {
        void* t0 = mpBuffer;
        *ppBuffer = static_cast<void*>(static_cast<char*>(t0) + getSampleStartPos());
        if (pSize != nullptr) {
            *pSize = mDescriptor.mSamples;
        }
        return true;
    } else {
        if (pSize != nullptr) {
            *pSize = mDescriptor.mSamples;
        }
        return true;
    }
}

u32 rSoundSource::getAppendedSample(void* pContext) {
    return mDescriptor.mSamples;
}

u32 rSoundSource::getPcmBytesFromSamples(u32 samples) {
    return ((samples * mDescriptor.mChannels) * mDescriptor.mBits) >> 3;
}

u32 rSoundSource::getMarkerStartPos(u32 markerSamplePos) const {
    return 0;
}

u16 rSoundSource::getMarkerIndexFromID(u16 markerID) const {
    if (markerID < mMarkerIDToIndexTblNum) {
        if (mpMarkerIDToIndexTbl != nullptr) {
            return mpMarkerIDToIndexTbl[markerID];
        }
    }
    return 0xFFFF;
}

__attribute__((weak)) u16 rSoundSource::getMarkerIndexFromSamplePos(u32 samplePos) const {
    DDON_STUB("rSoundSource::getMarkerIndexFromSamplePos")
    return {};
}

u32 rSoundSource::getSamplePosFromMarkerIndex(u16 markerIndex) const {
    // Approximate from the ELF
    if (mpMarker != nullptr) {
        if (markerIndex < (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 156))) {
            return (((mpMarker[markerIndex].sample < mDescriptor.mLoopEnd) || (mDescriptor.mLoopEnd == mDescriptor.mLoopStart)) == false) ? 0u : mpMarker[markerIndex].sample;
        }
    }
    return 0;
}

const MtDTI* rSoundSource::getDTINative() const {
    return &rSoundSource::DTI;
}

bool rSoundSource::checkNativeEncodeParameter(const u32 param) const {
    return true;
}

bool rSoundSource::init() {
    return false;
}

inline rSoundSource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSource::MyDTI rSoundSource::DTI("rSoundSource", &::cResource::DTI, 320ul, 0u, 1u);

MtObject* rSoundSource::MyDTI::newInstance() const {
    return nullptr;
}

rSoundSource::SoundFile::~SoundFile() {
}

