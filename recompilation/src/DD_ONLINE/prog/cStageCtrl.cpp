// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cStageCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "rStageCustom.h"
#include "rStageCustomParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cStageCtrl::Area::MyDTI::newInstance() const {
    return new (16u) cStageCtrl::Area;
}

MtObject* cStageCtrl::MyDTI::newInstance() const {
    return new (16u) cStageCtrl;
}

cStageCtrl::cStageCtrl() : mPartsDungeonNo(-1), mIsInit(false) {
    mAreaArray.deleteAll(true);
    mAreaArray.reserve(24);
    mAreaArray.setAutoDelete(true);
}

cStageCtrl::~cStageCtrl() {
    if (mAreaArray.mLength != 0) {
        u32 v0_0 = mAreaArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAreaArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAreaArray.mpArray[i0_3];
                v1_0 = mAreaArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAreaArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAreaArray.mpArray));
    }
    mAreaArray.mpArray = nullptr;
    mAreaArray.mBufsiz = 0;
    mAreaArray.mLength = 0;
}

void cStageCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAreaArray", static_cast<MtObject*>(&mAreaArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsDungeonNo", &mPartsDungeonNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsInit", &mIsInit, 0u, 0u);
}

void cStageCtrl::clear() {
    if (mAreaArray.mLength != 0) {
        u32 v0_0 = mAreaArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mAreaArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mAreaArray.mpArray[i0_3];
                v1_0 = mAreaArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mAreaArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAreaArray.mpArray));
    }
    mAreaArray.mpArray = nullptr;
    mAreaArray.mBufsiz = 0;
    mAreaArray.mLength = 0;
    mPartsDungeonNo = -1;
    mIsInit = false;
}

cStageCtrl::Area* cStageCtrl::getArea(u32 idx) {
    if (idx < mAreaArray.mLength) {
        return static_cast<Area*>(mAreaArray.getBuffer()[static_cast<int>(idx)]);
    } else {
        return nullptr;
    }
}

void cStageCtrl::createCustomArea(rStageCustom* pRes) {
    mAreaArray.deleteAll(true);
    mIsInit = false;
    if (pRes == nullptr) {
        return;
    }
    rStageCustomParts* pParts = pRes->getParts();
    if (pParts == nullptr) {
        return;
    }
    s32 depth = 0;
    for (u32 i = 0; i < pRes->getAreaNum(); i++) {
        rStageCustom::Area* area = pRes->getArea(i);
        if (area == nullptr) {
            continue;
        }
        s32 areaNo = area->mAreaNo;
        s32 groupNo = area->mGroupNo;
        if (pParts->searchInfo(areaNo) == nullptr) {
            continue;
        }
        Area* pArea = new (16u) Area(areaNo, depth, groupNo);
        if (pArea != nullptr) {
            mAreaArray.add(pArea);
            depth += pParts->getAreaSize(areaNo);
        }
    }
    mIsInit = true;
}

const MtDTI& cStageCtrl::getDTI() const {
    return cStageCtrl::DTI;
}

void cStageCtrl::Area::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAreaNo", &mAreaNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepth", &mDepth, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroupNo", &mGroupNo, 0u, 0u);
}

const MtDTI& cStageCtrl::Area::getDTI() const {
    return cStageCtrl::Area::DTI;
}

inline cStageCtrl::Area::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStageCtrl::Area::MyDTI cStageCtrl::Area::DTI("cStageCtrl::Area", &::MtObject::DTI, 24ul, 0u, 0u);

inline cStageCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStageCtrl::MyDTI cStageCtrl::DTI("cStageCtrl", &::MtObject::DTI, 48ul, 0u, 0u);

template MtTypedArray<cStageCtrl::Area>::~MtTypedArray();

