// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rFieldAreaList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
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

inline rFieldAreaList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldAreaList::MyDTI rFieldAreaList::DTI("rFieldAreaList", &::cResource::DTI, 128ul, 0u, 0u);

inline rFieldAreaList::cFieldAreaInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldAreaList::cFieldAreaInfo::MyDTI rFieldAreaList::cFieldAreaInfo::DTI("rFieldAreaList::cFieldAreaInfo", &::MtObject::DTI, 88ul, 0u, 0u);

inline rFieldAreaList::cFieldAreaInfo::cStageNo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFieldAreaList::cFieldAreaInfo::cStageNo::MyDTI rFieldAreaList::cFieldAreaInfo::cStageNo::DTI("rFieldAreaList::cFieldAreaInfo::cStageNo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* rFieldAreaList::MyDTI::newInstance() const {
    return new (16u) rFieldAreaList;
}

u32 rFieldAreaList::getDispFieldAreaNum(u32 landId, u32 areaId) const {
    u32 dispNum = 0;
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        if (pInfo->mLandId == landId) {
            if (pInfo->mAreaId == 0 || pInfo->mAreaId == areaId) {
                dispNum++;
            }
        }
    }
    return dispNum;
}

u32 rFieldAreaList::getDispFieldAreaId(u32 landId, u32 areaId, u32 idx) const {
    u32 idxCount = 0;
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        if (pInfo->mLandId != landId) {
            continue;
        }
        if (pInfo->mAreaId != 0 && pInfo->mAreaId != areaId) {
            continue;
        }
        if (idxCount != idx) {
            idxCount++;
            continue;
        }
        return pInfo->mFieldAreaId;
    }
    return 0;
}

const rFieldAreaList::cFieldAreaInfo* rFieldAreaList::getFieldAreaInfo(u32 fieldAreaId) const {
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        if (pInfo->mFieldAreaId == fieldAreaId) {
            return pInfo;
        }
    }
    return nullptr;
}

const rFieldAreaList::cFieldAreaInfo* rFieldAreaList::getFieldAreaInfoFromStageNo(s32 stageNo) const {
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        const u32 stageNum = pInfo->mStageNoList.length();
        for (u32 j = 0; j < stageNum; j++) {
            cFieldAreaInfo::cStageNo* pStageNo = pInfo->mStageNoList[j];
            if (pStageNo == nullptr) {
                continue;
            }
            if (pStageNo->mStageNo == stageNo) {
                return pInfo;
            }
        }
    }
    return nullptr;
}

const rFieldAreaList::cFieldAreaInfo* rFieldAreaList::getFieldAreaInfoFromLandArea(u32 landId, u32 areaId, u32 idx) const {
    u32 idxCount = 0;
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        if (pInfo->mLandId != landId) {
            continue;
        }
        if (pInfo->mAreaId != 0 && pInfo->mAreaId != areaId) {
            continue;
        }
        if (idxCount != idx) {
            idxCount++;
            continue;
        }
        return pInfo;
    }
    return nullptr;
}

u32 rFieldAreaList::getFieldAreaIdFromBelongStage(s32 stageNo) const {
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        const u32 stageNum = pInfo->mStageNoList.length();
        for (u32 j = 0; j < stageNum; j++) {
            cFieldAreaInfo::cStageNo* pStageNo = pInfo->mStageNoList[j];
            if (pStageNo->mStageNo == stageNo) {
                return pInfo->mFieldAreaId;
            }
        }
        const u32 belongStageNum = pInfo->mBelongStageNoList.length();
        for (u32 j = 0; j < belongStageNum; j++) {
            cFieldAreaInfo::cStageNo* pStageNo = pInfo->mBelongStageNoList[j];
            if (pStageNo->mStageNo == stageNo) {
                return pInfo->mFieldAreaId;
            }
        }
    }
    return 0;
}

u32 rFieldAreaList::getFieldAreaIdFromStageList(s32 stageNo) const {
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        const u32 stageNum = pInfo->mStageNoList.length();
        for (u32 j = 0; j < stageNum; j++) {
            cFieldAreaInfo::cStageNo* pStageNo = pInfo->mStageNoList[j];
            if (pStageNo->mStageNo == stageNo) {
                return pInfo->mFieldAreaId;
            }
        }
    }
    return 0;
}

s32 rFieldAreaList::getStageNoFromFieldAreaId(u32 idx, u32 stageNo) const {
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        if (pInfo->mFieldAreaId == idx) {
            const u32 stageNum = pInfo->mStageNoList.length();
            if (stageNum > 0) {
                for (u32 j = 0; j < stageNum; j++) {
                    cFieldAreaInfo::cStageNo* pStageNo = pInfo->mStageNoList[j];
                    if (stageNo != 0 && pStageNo->mStageNo == stageNo) {
                        return stageNo;
                    }
                }
                cFieldAreaInfo::cStageNo* pStageNo = pInfo->mStageNoList[0];
                return pStageNo->mStageNo;
            }
        }
    }
    return 0;
}

rFieldAreaList::~rFieldAreaList() {
    destruct();
}

bool rFieldAreaList::load(MtStream& in) {
    MtDataReader r(in, MtDataReader::DEFAULT_BUFFERSIZE);
    u32 header;
    nDDOIO::readData(r, header);
    if (header != 0x6c4146u) {
        return false;
    }
    u32 dataVersion;
    nDDOIO::readData(r, dataVersion);
    if (dataVersion != 2u) {
        return false;
    }
    u32 nArray;
    nDDOIO::readData(r, nArray);
    void* pArray = getAllocator()->memAlloc(sizeof(cFieldAreaInfo) * nArray, 16u);
    for (u32 i = 0; i < nArray; i++) {
        cFieldAreaInfo* pInfo = new (&static_cast<cFieldAreaInfo*>(pArray)[i]) cFieldAreaInfo();
        nDDOIO::readData(r, pInfo->mFieldAreaId);
        nDDOIO::readData(r, pInfo->mGmdIdx);
        nDDOIO::readData(r, pInfo->mLandId);
        nDDOIO::readData(r, pInfo->mAreaId);
        nDDOIO::readMtArray(r, pInfo->mStageNoList);
        nDDOIO::readMtArray(r, pInfo->mBelongStageNoList);
    }
    mpArray = static_cast<cFieldAreaInfo*>(pArray);
    mArrayNum = nArray;
    return true;
}

bool rFieldAreaList::save(MtStream& out) {
    MtDataWriter w(out, MtDataWriter::DEFAULT_BUFFERSIZE, MtDataWriter::DEFAULT_LABELSIZE);
    nDDOIO::writeData(w, 0x6c4146u);
    nDDOIO::writeData(w, 2u);
    nDDOIO::writeData(w, mArrayNum);
    for (u32 i = 0; i < mArrayNum; i++) {
        cFieldAreaInfo* pInfo = &mpArray[i];
        nDDOIO::writeData(w, pInfo->mFieldAreaId);
        nDDOIO::writeData(w, pInfo->mGmdIdx);
        nDDOIO::writeData(w, pInfo->mLandId);
        nDDOIO::writeData(w, pInfo->mAreaId);
        nDDOIO::writeMtArray(w, pInfo->mStageNoList);
        nDDOIO::writeMtArray(w, pInfo->mBelongStageNoList);
    }
    return true;
}

MtObject* rFieldAreaList::cFieldAreaInfo::MyDTI::newInstance() const {
    return new (::MtMemoryAllocator::getAllocator(cFieldAreaInfo::DTI)->memAlloc(
        sizeof(cFieldAreaInfo), 16u, cFieldAreaInfo::DTI.::MtDTI::getID())) cFieldAreaInfo;
}

MtObject* rFieldAreaList::cFieldAreaInfo::cStageNo::MyDTI::newInstance() const {
    return new (16u) rFieldAreaList::cFieldAreaInfo::cStageNo;
}

void rFieldAreaList::cFieldAreaInfo::cStageNo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
}

const rFieldAreaList::cFieldAreaInfo::StageNoArray& rFieldAreaList::cFieldAreaInfo::getStageNoList() const {
    return mStageNoList;
}

u32 rFieldAreaList::cFieldAreaInfo::getGMDIndex() const {
    return mGmdIdx;
}

rFieldAreaList::cFieldAreaInfo::~cFieldAreaInfo() {
    if (mStageNoList.mLength != 0) {
        u32 v0_0 = mStageNoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mStageNoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mStageNoList.mpArray[i0_3];
                v1_0 = mStageNoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mStageNoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageNoList.mpArray));
    }
    mStageNoList.mpArray = nullptr;
    mStageNoList.mBufsiz = 0;
    mStageNoList.mLength = 0;
    if (mBelongStageNoList.mLength != 0) {
        u32 v3_0 = mBelongStageNoList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mBelongStageNoList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mBelongStageNoList.mpArray[i3_3];
                v4_0 = mBelongStageNoList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mBelongStageNoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mBelongStageNoList.mpArray));
    }
    mBelongStageNoList.mpArray = nullptr;
    mBelongStageNoList.mBufsiz = 0;
    mBelongStageNoList.mLength = 0;
}

void rFieldAreaList::cFieldAreaInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mVersionId", &mVersionId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFieldAreaId", &mFieldAreaId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGmdIdx", &mGmdIdx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLandId", &mLandId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAreaId", &mAreaId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNoList", static_cast<MtObject*>(&mStageNoList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBelongStageNoList", static_cast<MtObject*>(&mBelongStageNoList), 0u, 0u);
}

MtUI* rFieldAreaList::cFieldAreaInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& rFieldAreaList::getDTI() const {
    return rFieldAreaList::DTI;
}

MT_CTSTR rFieldAreaList::getExt() const {
    return "fal";
}

const MtDTI& rFieldAreaList::cFieldAreaInfo::getDTI() const {
    return rFieldAreaList::cFieldAreaInfo::DTI;
}

const MtDTI& rFieldAreaList::cFieldAreaInfo::cStageNo::getDTI() const {
    return rFieldAreaList::cFieldAreaInfo::cStageNo::DTI;
}

template MtTypedArray<rFieldAreaList::cFieldAreaInfo::cStageNo>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<rFieldAreaList::cFieldAreaInfo::cStageNo>&);

