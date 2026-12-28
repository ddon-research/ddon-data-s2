// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rFieldAreaAdjoinList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rFieldAreaAdjoinList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldAreaAdjoinList::MyDTI rFieldAreaAdjoinList::DTI("rFieldAreaAdjoinList", &::cResource::DTI, 128ul, 0u, 0u);

inline rFieldAreaAdjoinList::cAdjoinInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldAreaAdjoinList::cAdjoinInfo::MyDTI rFieldAreaAdjoinList::cAdjoinInfo::DTI("rFieldAreaAdjoinList::cAdjoinInfo", &::MtObject::DTI, 48ul, 0u, 0u);

inline rFieldAreaAdjoinList::cAdjoinInfo::cVector3::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldAreaAdjoinList::cAdjoinInfo::cVector3::MyDTI rFieldAreaAdjoinList::cAdjoinInfo::cVector3::DTI("rFieldAreaAdjoinList::cAdjoinInfo::cVector3", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* rFieldAreaAdjoinList::MyDTI::newInstance() const {
    return new (16u) rFieldAreaAdjoinList;
}

s16 rFieldAreaAdjoinList::getFieldAreaId() const {
    return mFieldAreaId;
}

rFieldAreaAdjoinList::cAdjoinInfo* rFieldAreaAdjoinList::getNextStageAdjoinInfo(s32 destinationStageNo, u8 priority) const {
    for (u32 i = 0; i < mArrayNum; i++) {
        if (mpArray[i].mDestinationStageNo == destinationStageNo) {
            if (mpArray[i].mPriority == priority) {
                return &mpArray[i];
            }
        }
    }
    return nullptr;
}

u32 rFieldAreaAdjoinList::getNextStageAdjoinInfoNum(s32 destinationStageNo) const {
    u32 num = 0;
    for (u32 i = 0; i < mArrayNum; i++) {
        if (mpArray[i].mDestinationStageNo == destinationStageNo) {
            num++;
        }
    }
    return num;
}

rFieldAreaAdjoinList::~rFieldAreaAdjoinList() {
    destruct();
}

bool rFieldAreaAdjoinList::load(MtStream& in) {
    MtDataReader r(in, MtDataReader::DEFAULT_BUFFERSIZE);
    u32 header;
    nDDOIO::readData(r, header);
    if (header != 0x414146u) {
        return false;
    }
    u32 dataVersion;
    nDDOIO::readData(r, dataVersion);
    if (dataVersion != 2u) {
        return false;
    }
    nDDOIO::readData(r, mFieldAreaId);
    u32 nArray;
    nDDOIO::readData(r, nArray);
    void* pArray = MtMemoryAllocator::getAllocator(rFieldAreaAdjoinList::DTI)->memAlloc(sizeof(cAdjoinInfo) * nArray, 16u);
    for (u32 i = 0; i < nArray; ++i) {
        cAdjoinInfo* pInfo = static_cast<cAdjoinInfo*>(pArray) + i;
        new (pInfo) cAdjoinInfo;
        nDDOIO::readData(r, pInfo->mDestinationStageNo);
        nDDOIO::readData(r, pInfo->mNextStageNo);
        nDDOIO::readMtArray(r, pInfo->mPositions);
        pInfo->mPriority = r.readU8();
    }
    mpArray = static_cast<cAdjoinInfo*>(pArray);
    mArrayNum = nArray;
    return true;
}

bool rFieldAreaAdjoinList::save(MtStream& out) {
    MtDataWriter w(out, MtDataWriter::DEFAULT_BUFFERSIZE, MtDataWriter::DEFAULT_LABELSIZE);
    w.writeU32(0x414146u);
    w.writeU32(2u);
    w.writeS16(mFieldAreaId);
    w.writeU32(mArrayNum);
    for (u32 i = 0; i < mArrayNum; ++i) {
        cAdjoinInfo* pInfo = &mpArray[i];
        w.writeS16(pInfo->mDestinationStageNo);
        w.writeS16(pInfo->mNextStageNo);
        nDDOIO::writeMtArray(w, pInfo->mPositions);
        w.writeU8(pInfo->mPriority);
    }
    return true;
}

MtObject* rFieldAreaAdjoinList::cAdjoinInfo::MyDTI::newInstance() const {
    return new (16u) rFieldAreaAdjoinList::cAdjoinInfo;
}

MtObject* rFieldAreaAdjoinList::cAdjoinInfo::cVector3::MyDTI::newInstance() const {
    return new (16u) rFieldAreaAdjoinList::cAdjoinInfo::cVector3;
}

void rFieldAreaAdjoinList::cAdjoinInfo::cVector3::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlagId", &mFlagId, 0u, 0u);
}

rFieldAreaAdjoinList::cAdjoinInfo::~cAdjoinInfo() {
    if (mPositions.mLength != 0) {
        u32 v0_0 = mPositions.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mPositions.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mPositions.mpArray[i0_3];
                v1_0 = mPositions.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPositions.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPositions.mpArray));
    }
    mPositions.mpArray = nullptr;
    mPositions.mBufsiz = 0;
    mPositions.mLength = 0;
}

void rFieldAreaAdjoinList::cAdjoinInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDestinationStageNo", &mDestinationStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNextStageNo", &mNextStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPositions", static_cast<MtObject*>(&mPositions), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
}

const MtDTI& rFieldAreaAdjoinList::getDTI() const {
    return rFieldAreaAdjoinList::DTI;
}

MT_CTSTR rFieldAreaAdjoinList::getExt() const {
    return "faa";
}

const MtDTI& rFieldAreaAdjoinList::cAdjoinInfo::getDTI() const {
    return rFieldAreaAdjoinList::cAdjoinInfo::DTI;
}

const MtDTI& rFieldAreaAdjoinList::cAdjoinInfo::cVector3::getDTI() const {
    return rFieldAreaAdjoinList::cAdjoinInfo::cVector3::DTI;
}

template MtTypedArray<rFieldAreaAdjoinList::cAdjoinInfo::cVector3>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<rFieldAreaAdjoinList::cAdjoinInfo::cVector3>&);

