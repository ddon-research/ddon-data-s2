// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsTinyIK.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "cResource.h"
#include "rConstraint.h"
#include "sCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rCnsTinyIK::getDTI() const {
    return rCnsTinyIK::DTI;
}

MT_CTSTR rCnsTinyIK::getExt() const {
    return "tik";
}

void rCnsTinyIK::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIKDir", &mIKDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIKUp", &mIKUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFitDir", &mFitDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFitUp", &mFitUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendMode", &mBlendMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJntRotMode", &mJntRotMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffRotMode", &mEffRotMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFitMode", &mFitMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFitBlendMode", &mFitBlendMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "m3BonePushResist", &m3BonePushResist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "m3BonePullResist", &m3BonePullResist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCollisionMode", &mCollisionMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundOffset", &mGroundOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundBlendDist", &mGroundBlendDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckGroundLengthUpper", &mCheckGroundLengthUpper, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckGroundLengthLower", &mCheckGroundLengthLower, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCashTargetJntNo", &mCashTargetJntNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCashRange", &mCashRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "col_type", &mCollisionParam.type, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "col_group", &mCollisionParam.checkGroupBit, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "col_filter", &mCollisionParam.filter, 2048u, 0u);
}

MtUI* rCnsTinyIK::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rCnsTinyIK::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

inline rCnsTinyIK::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsTinyIK::MyDTI rCnsTinyIK::DTI("rCnsTinyIK", &::cResource::DTI, 496ul, 0u, 0u);

__attribute__((weak)) MtObject* rCnsTinyIK::MyDTI::newInstance() const {
    DDON_STUB("rCnsTinyIK::MyDTI::newInstance")
    return nullptr;
}

