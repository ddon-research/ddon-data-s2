// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "nDDOUtility.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/cArea.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sFlag.h"
#include "uGUIBase.h"
inline void* nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::DTI)->memAlloc(sz, align, nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::DTI.getID());
}

inline void nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::DTI)->memFree(p_addr);
}

inline nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::MyDTI nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::DTI("cKeyFrameValueColor", &::MtObject::DTI, 272ul, 0u, 0u);

MtObject* nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::MyDTI::newInstance() const {
    return new (16u) nDDOUtility::cKeyFrameValue<MtVector4, MtObject>;
}

inline void* nDDOUtility::cKeyFrameValue<float, MtObject>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(nDDOUtility::cKeyFrameValue<float, MtObject>::DTI)->memAlloc(sz, align, nDDOUtility::cKeyFrameValue<float, MtObject>::DTI.getID());
}

inline nDDOUtility::cKeyFrameValue<float, MtObject>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDDOUtility::cKeyFrameValue<float, MtObject>::MyDTI nDDOUtility::cKeyFrameValue<float, MtObject>::DTI("cKeyFrameValueF32", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* nDDOUtility::cKeyFrameValue<float, MtObject>::MyDTI::newInstance() const {
    return new (16u) nDDOUtility::cKeyFrameValue<float, MtObject>;
}

#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nDDOUtility::requestOnTutorialFlg(s32 questTarget) {
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 176)) != 550) {
        return;
    }
    sFlag::getInstance()->setFlag(10u, static_cast<u32>(questTarget), true, true, false);
}

void nDDOUtility::arraySuffle(MtArray& dst, s32 begin, s32 end) {
    // Approximate from the ELF
    unsigned int i0_3;
    u32 v0_8;
    if (end <= 0) {
        if (begin >= static_cast<int>(dst.mLength)) {
            return;
        } else {
            i0_3 = 0;
            v0_8 = dst.mLength - begin;
        }
    } else {
        if (begin >= end) {
            return;
        } else {
            i0_3 = 0;
            v0_8 = end - begin;
        }
    }
    for (;;) {
        u32 t0 = MtRandom::instance.nrand();
        MtObject* t1 = dst.mpArray[begin + i0_3];
        dst.mpArray[begin + i0_3] = dst.mpArray[begin + (t0 % (i0_3 + 1u))];
        dst.mpArray[begin + (t0 % (i0_3 + 1u))] = t1;
        if (v0_8 != (i0_3 + 1u)) {
            i0_3 += 1u;
        } else {
            break;
        }
    }
}

nDDOUtility::cRNSplineBase::cRNSplineBase() {
    mMaxDistance = 0.0f;
    mMaxNodeNum = 0;
    mNodeCount = 0;
}

nDDOUtility::cRNSplineBase::~cRNSplineBase() {
}

void nDDOUtility::cRNSplineBase::init() {
    mMaxDistance = 0.0f;
    mNodeCount = 0;
}

void nDDOUtility::cRNSplineBase::addNode(const MtVector3& pos) {
    s32 j0;
    s32 t0 = mNodeCount;
    if (t0 != 0) {
        nDDOUtility::cRNSplineBase::stSplineData* t1 = getNodePtr();
        f32 t2 = t1[t0 - 1].position.x;
        f32 t3 = t1[t0 - 1].position.y;
        const f32 t4 = pos.x;
        const f32 t5 = pos.y;
        f32 t6 = t1[t0 - 1].position.z;
        const f32 t7 = pos.z;
        s32 t8 = mNodeCount;
        getNodePtr()[t8 - 1].distance = ::__builtin_sqrtf((((t2 - t4) * (t2 - t4)) + ((t3 - t5) * (t3 - t5))) + ((t6 - t7) * (t6 - t7)));
        s32 t9 = mNodeCount;
        nDDOUtility::cRNSplineBase::stSplineData* t10 = getNodePtr();
        mMaxDistance = t10[t9 - 1].distance + mMaxDistance;
        s32 t11 = mNodeCount;
        j0 = t11;
    } else {
        mMaxDistance = 0.0f;
        j0 = 0;
    }
    mNodeCount = j0 + 1;
    nDDOUtility::cRNSplineBase::stSplineData* t12 = getNodePtr();
    t12[j0].position.x = pos.x;
    t12[j0].position.y = pos.y;
    t12[j0].position.z = pos.z;
    t12[j0].position.pad_ = 0.0f;
}

__attribute__((weak)) void nDDOUtility::cRNSplineBase::buildSpline() {
    DDON_STUB("nDDOUtility::cRNSplineBase::buildSpline")
    /* stub */
}

__attribute__((weak)) MtVector3 nDDOUtility::cRNSplineBase::getPosition(f32 time) {
    DDON_STUB("nDDOUtility::cRNSplineBase::getPosition")
    __builtin_unreachable();
}

const MtDTI& nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::getDTI() const {
    return nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::DTI;
}

void nDDOUtility::cKeyFrameValue<MtVector4, MtObject>::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "keyNum", &this->keyNum, 2048u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[0].key", &this->value[0].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[0].value", &this->value[0].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[1].key", &this->value[1].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[1].value", &this->value[1].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[2].key", &this->value[2].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[2].value", &this->value[2].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[3].key", &this->value[3].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[3].value", &this->value[3].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[4].key", &this->value[4].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[4].value", &this->value[4].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[5].key", &this->value[5].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[5].value", &this->value[5].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[6].key", &this->value[6].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[6].value", &this->value[6].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[7].key", &this->value[7].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[7].value", &this->value[7].value, 0u, 0u);
}

const MtDTI& nDDOUtility::cKeyFrameValue<float, MtObject>::getDTI() const {
    return nDDOUtility::cKeyFrameValue<float, MtObject>::DTI;
}

void nDDOUtility::cKeyFrameValue<float, MtObject>::operator delete(void* p_addr) {
    ::nDDOUtility::cKeyFrameValue<float, MtObject>::getAllocator()->memFree(p_addr);
}

void nDDOUtility::cKeyFrameValue<float, MtObject>::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "keyNum", &this->keyNum, 2048u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[0].key", &this->value[0].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[0].value", &this->value[0].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[1].key", &this->value[1].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[1].value", &this->value[1].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[2].key", &this->value[2].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[2].value", &this->value[2].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[3].key", &this->value[3].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[3].value", &this->value[3].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[4].key", &this->value[4].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[4].value", &this->value[4].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[5].key", &this->value[5].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[5].value", &this->value[5].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[6].key", &this->value[6].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[6].value", &this->value[6].value, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[7].key", &this->value[7].key, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "value[7].value", &this->value[7].value, 0u, 0u);
}

