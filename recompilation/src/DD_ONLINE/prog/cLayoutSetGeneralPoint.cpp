// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "cLayoutSetGeneralPoint.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cLayoutSet.h"
#include "cSetInfo.h"
#include "cSetInfoGeneralPoint.h"
#include "nDDOUtility.h"
#include "rLayout.h"
#include "sGeneralPoint.h"
#include "sWorldOffset.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cLayoutSetGeneralPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSetGeneralPoint::MyDTI cLayoutSetGeneralPoint::DTI("cLayoutSetGeneralPoint", &::cLayoutSet::DTI, 792ul, 0u, 0u);

MtObject* cLayoutSetGeneralPoint::MyDTI::newInstance() const {
    return new (16u) cLayoutSetGeneralPoint;
}

void* cLayoutSetGeneralPoint::operator new(size_t sz, u32 align) {
    return cLayoutSetGeneralPoint::getAllocator()->memAlloc(sz, align, cLayoutSetGeneralPoint::DTI.getID());
}

cLayoutSetGeneralPoint::cLayoutSetGeneralPoint() {
    mGpNoArray.elems[0] = 0;
    mGpNoArray.elems[1] = 0;
    mGpNoArray.elems[2] = 0;
    mGpNoArray.elems[3] = 0;
    mGpNoArray.elems[4] = 0;
    mGpNoArray.elems[5] = 0;
    mGpNoArray.elems[6] = 0;
    mGpNoArray.elems[7] = 0;
    mGpNoArray.elems[8] = 0;
    mGpNoArray.elems[9] = 0;
    mGpNoArray.elems[10] = 0;
    mGpNoArray.elems[11] = 0;
    mGpNoArray.elems[12] = 0;
    mGpNoArray.elems[13] = 0;
    mGpNoArray.elems[14] = 0;
    mGpNoArray.elems[15] = 0;
    mGpNoArray.elems[16] = 0;
    mGpNoArray.elems[17] = 0;
    mGpNoArray.elems[18] = 0;
    mGpNoArray.elems[19] = 0;
    mGpNoArray.elems[20] = 0;
    mGpNoArray.elems[21] = 0;
    mGpNoArray.elems[22] = 0;
    mGpNoArray.elems[23] = 0;
    mGpNoArray.elems[24] = 0;
    mGpNoArray.elems[25] = 0;
    mGpNoArray.elems[26] = 0;
    mGpNoArray.elems[27] = 0;
    mGpNoArray.elems[28] = 0;
    mGpNoArray.elems[29] = 0;
    mGpNoArray.elems[30] = 0;
    mGpNoArray.elems[31] = 0;
    mGpArrayNum = 0;
}

cLayoutSetGeneralPoint::~cLayoutSetGeneralPoint() {
}

void cLayoutSetGeneralPoint::move() {
    this->cLayoutSet::move();
}

MtObject* cLayoutSetGeneralPoint::setLayoutUnit(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    MtAutoCriticalSection cs(&mCS);
    if (pLayout == nullptr) {
        return nullptr;
    }
    if (geGptArrayNum() >= 32) {
        return nullptr;
    }
    if (isCreated(no)) {
        return nullptr;
    }
    rLayout::SetInfo* psi = pLayout->getSetInfo(no);
    if (psi == nullptr) {
        return nullptr;
    }
    cSetInfo* p_info_base = psi->mpInfo;
    if (p_info_base == nullptr) {
        return nullptr;
    }
    cSetInfoGeneralPoint* p_info = static_cast<cSetInfoGeneralPoint*>(p_info_base->cast(cSetInfoGeneralPoint::DTI));
    if (p_info == nullptr) {
        return nullptr;
    }
    const MtDTI* p_dti = MtDTI::from(p_info->mUnitID);
    if (p_dti == nullptr) {
        return nullptr;
    }
    cGeneralPoint* p_gp = sGeneralPoint::getInstance()->createPoint(*p_dti);
    if (p_gp == nullptr) {
        return nullptr;
    }
    p_gp->mPos = sWorldOffset::getInstance()->getOffsetPos(p_info->mPosition);
    p_gp->mAngle = p_info->mAngle;
    p_gp->mRadius = p_info->getRadius();
    p_gp->mObjectID = p_info->getObjectID();
    cGeneralPointLifeArea* p_life_area = static_cast<cGeneralPointLifeArea*>(p_gp->cast(cGeneralPointLifeArea::DTI));
    if (p_life_area != nullptr) {
        p_life_area->mGroup = p_info->getGroup();
    }
    s32 idx = ::sceAtomicIncrement32(reinterpret_cast<volatile s32*>(&mGpArrayNum));
    mGpArray[idx] = p_gp;
    mGpNoArray[idx] = no + 1;
    return nullptr;
}

void cLayoutSetGeneralPoint::finish() {
    for (u32 i = 0; i < 32; i++) {
        mGpArray.elems[i].releaseGpPtr();
    }
    mGpNoArray.fill(0);
}

const MtDTI& cLayoutSetGeneralPoint::getDTI() const {
    return cLayoutSetGeneralPoint::DTI;
}

bool cLayoutSetGeneralPoint::isUseUnitData() const {
    return false;
}

