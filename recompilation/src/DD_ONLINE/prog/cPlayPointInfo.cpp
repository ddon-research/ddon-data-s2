// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cPlayPointInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cPlayPointInfo::getDTI() const {
    return cPlayPointInfo::DTI;
}

void* cPlayPointInfo::operator new(size_t sz, u32 align) {
    return cPlayPointInfo::getAllocator()->memAlloc(sz, align, cPlayPointInfo::DTI.getID());
}

cPlayPointInfo::cPlayPointInfo() : mPlayPointLimit(0), mPlayPointJobLevel(0) {
    mJobPlayPointList.reserve(10);
}

cPlayPointInfo::~cPlayPointInfo() {
    if (mJobPlayPointList.mLength != 0) {
        u32 v0_0 = mJobPlayPointList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mJobPlayPointList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mJobPlayPointList.mpArray[i0_3];
                v1_0 = mJobPlayPointList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mJobPlayPointList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mJobPlayPointList.mpArray));
    }
    mJobPlayPointList.mpArray = nullptr;
    mJobPlayPointList.mBufsiz = 0;
    mJobPlayPointList.mLength = 0;
}

cPlayPointInfo::cPlayPoint* cPlayPointInfo::getPlayPoint(u8 jobId) {
    for (u8 i = 0; i < mJobPlayPointList.length(); i++) {
        cPlayPointInfo::cPlayPoint* t0 = mJobPlayPointList[i];
        if (t0->mJobId == jobId) {
            return t0;
        }
    }
    return nullptr;
}

cPlayPointInfo::cPlayPoint* cPlayPointInfo::getMyPlayPoint() {
    const cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    const u8 jobId = cContextInterface::getJob(pContext);
    for (u8 i = 0; i < mJobPlayPointList.length(); i++) {
        cPlayPoint* t0 = mJobPlayPointList[i];
        if (t0->mJobId == jobId) {
            return t0;
        }
    }
    return nullptr;
}

MtTypedArray<cPlayPointInfo::cPlayPoint>& cPlayPointInfo::getPlayPointList() {
    return mJobPlayPointList;
}

void cPlayPointInfo::addPlayPoint(u8 jobId, u8 mode, u32 playpoint) {
    if (jobId < 1 || jobId > 10) {
        return;
    }
    cPlayPoint* t1 = getPlayPoint(jobId);
    if (t1 != nullptr) {
        t1->mExpMode = mode;
        t1->mPlayPoint = playpoint;
        return;
    }
    mJobPlayPointList.add(new (16u) cPlayPoint(jobId, mode, playpoint));
}

void cPlayPointInfo::updatePlayPointMode(u8 jobId, u8 mode) {
    cPlayPoint* pPP = getPlayPoint(jobId);
    if (pPP != nullptr) {
        pPP->mExpMode = mode;
    }
}

void cPlayPointInfo::updaptePlayPointValue(u8 jobId, u32 playpoint) {
    cPlayPoint* pPP = getPlayPoint(jobId);
    if (pPP != nullptr) {
        pPP->mPlayPoint = playpoint;
    }
}

inline cPlayPointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlayPointInfo::MyDTI cPlayPointInfo::DTI("cPlayPointInfo", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* cPlayPointInfo::MyDTI::newInstance() const {
    return new (16u) cPlayPointInfo;
}

const MtDTI& cPlayPointInfo::cPlayPoint::getDTI() const {
    return cPlayPointInfo::cPlayPoint::DTI;
}

inline cPlayPointInfo::cPlayPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlayPointInfo::cPlayPoint::MyDTI cPlayPointInfo::cPlayPoint::DTI("cPlayPointInfo::cPlayPoint", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cPlayPointInfo::cPlayPoint::MyDTI::newInstance() const {
    return new (16u) cPlayPointInfo::cPlayPoint;
}

template MtTypedArray<cPlayPointInfo::cPlayPoint>::~MtTypedArray();

