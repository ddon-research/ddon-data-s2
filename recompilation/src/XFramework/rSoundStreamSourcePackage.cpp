// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "rSoundStreamSourcePackage.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtSynchronize.h"
#include "../generated/shared/nSound.constants.h"
#include "rSoundSource.h"
#include "rSoundSourcePS4_h.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rSoundStreamSourcePackage::PackageFile::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(PackageFile::DTI)->memAlloc(sizeof(PackageFile), 16u, PackageFile::DTI.getID())) PackageFile;
}

u32 rSoundStreamSourcePackage::PackageFile::getLength() {
    if (mLength != 0) {
        return mLength;
    } else {
        return this->MtFileStream::getLength();
    }
}

u32 rSoundStreamSourcePackage::PackageFile::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    return this->MtFileStream::seek(static_cast<s32>(offset + mOffset), origin);
}

MtObject* rSoundStreamSourcePackage::MyDTI::newInstance() const {
    return new (16u) rSoundStreamSourcePackage;
}

rSoundStreamSourcePackage::~rSoundStreamSourcePackage() {
    if (mOpenCtr == 1) {
        close();
    }
    if (mpFile != nullptr) {
        delete mpFile;
    }
    mpFile = nullptr;
}

bool rSoundStreamSourcePackage::load(MtStream& in) {
    if (mpFile == nullptr) {
        mpFile = new (16u) PackageFile;
        if (mpFile == nullptr) {
            return false;
        }
    }
    MtAutoCriticalSection acs(&mCS);
    if (mpBuffer == nullptr && mpFile == nullptr) {
        return false;
    }
    mDescriptor.mStreamSize = in.getLength();
    return true;
}

u32 rSoundStreamSourcePackage::read(void* pdest, u32 size, u32* pid, u32 sourceOffset) {
    u32 t0 = this->rSoundSource::read(pdest, size, pid);
    mFilePosition = sourceOffset + mFilePosition;
    return t0;
}

rSoundSource* rSoundStreamSourcePackage::setSourceParamFromPackage(u32 index, rSoundSource* pSource) {
        MtAutoCriticalSection acs(&mCS);
        HEADER head;
        OFFSET_TABLE offsetTbl;
        rSoundSourceStreamAT9* pStreamSource = nullptr;
        PackageFile* pPackageFile = static_cast<PackageFile*>(mpFile);
        if (pPackageFile == nullptr) {
            return pSource;
        }
        MT_CHAR sourceFilePath[1024];
        memset(sourceFilePath, 0, sizeof(sourceFilePath));
        if (mOpenCtr == 0) {
            if (!rSoundSource::open()) {
                return nullptr;
            }
        }
        pPackageFile->seek(0, MtStream::ORG_BEGIN);
        pPackageFile->read(&head, sizeof(head));
        if (index >= head.sourceNum) {
            return pSource;
        }
        pPackageFile->seek(sizeof(OFFSET_TABLE) * index + sizeof(HEADER), MtStream::ORG_BEGIN);
        pPackageFile->read(&offsetTbl, sizeof(offsetTbl));
        if (offsetTbl.filePathOffset == 0xFFFFFFFF || offsetTbl.filePathLength == 0xFFFFFFFF) {
            return pSource;
        }
        pPackageFile->seek(offsetTbl.filePathOffset, MtStream::ORG_BEGIN);
        pPackageFile->read(sourceFilePath, offsetTbl.filePathLength);
        pStreamSource = static_cast<rSoundSourceStreamAT9*>(pSource);
    if (pStreamSource == nullptr) {
            pPackageFile->setSourceInfo(offsetTbl.sourceLength, offsetTbl.sourceOffset);
                pStreamSource = static_cast<rSoundSourceStreamAT9*>(sResource::getInstance()->create(*pPackageFile, rSoundSourceStreamAT9::DTI, sourceFilePath, cResource::QUALITY_NORMAL));
                pPackageFile->clearSourceInfo();
    }
        if (pStreamSource != nullptr) {
            pStreamSource->mPackageFileOffset = offsetTbl.sourceOffset;
                pStreamSource->mpStreamSourcePackage = this;
    }
    return pStreamSource;
}

const MtDTI& rSoundStreamSourcePackage::PackageFile::getDTI() const {
    return rSoundStreamSourcePackage::PackageFile::DTI;
}

const MtDTI& rSoundStreamSourcePackage::getDTI() const {
    return rSoundStreamSourcePackage::DTI;
}

MT_CTSTR rSoundStreamSourcePackage::getExt() const {
    return "sspr";
}

inline rSoundStreamSourcePackage::PackageFile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundStreamSourcePackage::PackageFile::MyDTI rSoundStreamSourcePackage::PackageFile::DTI("rSoundStreamSourcePackage::PackageFile", &::MtFileStream::DTI, 1120ul, 0u, 0u);

inline rSoundStreamSourcePackage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundStreamSourcePackage::MyDTI rSoundStreamSourcePackage::DTI("rSoundStreamSourcePackage", &::rSoundSource::DTI, 320ul, 0u, 0u);

inline rSoundStreamSourcePackage::PackageFile::PackageFile() {
    mLength = 0;
    mOffset = 0;
}

inline void rSoundStreamSourcePackage::PackageFile::clearSourceInfo() {
    mLength = 0;
    mOffset = 0;
}

inline void* rSoundStreamSourcePackage::PackageFile::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rSoundStreamSourcePackage::PackageFile::DTI)->memAlloc(sz, align, ::rSoundStreamSourcePackage::PackageFile::DTI.getID());
}

inline void rSoundStreamSourcePackage::PackageFile::setSourceInfo(u32 length, u32 offset) {
    mLength = length;
    mOffset = offset;
}

