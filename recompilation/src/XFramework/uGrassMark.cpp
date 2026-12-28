// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGrassMark.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "rGrassWind.h"
#include "sGrass.h"
#include "uCoord.h"
#include "uGrassEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGrassMark::MyDTI::newInstance() const {
    return nullptr;
}

void uGrassMark::usage() {
}

MtObject* uGrassMarkPoint::MyDTI::newInstance() const {
    return new (16u) uGrassMarkPoint(MtFloat3(0.0f, 0.0f, 0.0f), 100.0f);
}

MtObject* uGrassMarkLine::MyDTI::newInstance() const {
    return new (16u) uGrassMarkLine(MtFloat3(0.0f, 0.0f, 0.0f), MtFloat3(0.0f, 0.0f, 0.0f), 100.0f);
}

uGrassMark::~uGrassMark() {
    (sGrass::mpInstance)->sGrass::delMark(static_cast<MtObject*>(this));
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void uGrassMark::createProperty(MtPropertyList& s) {
    this->uGrassEffect::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMark", &mMark, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFreeze", &mFreeze, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColorTeak", &mColorTeak, 0u, 0u);
}

MtUI* uGrassMark::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassMarkPoint::createProperty(MtPropertyList& s) {
    this->uGrassMark::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPoint", &mPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuation", &mAttenuation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
}

MtUI* uGrassMarkPoint::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassMarkPoint::getAABB(MtAABB& aabb) {
    aabb.minpos.x = mAABB.minpos.x;
    aabb.minpos.y = mAABB.minpos.y;
    aabb.minpos.z = mAABB.minpos.z;
    aabb.minpos.pad_ = 0.0f;
    aabb.maxpos.x = mAABB.maxpos.x;
    aabb.maxpos.y = mAABB.maxpos.y;
    aabb.maxpos.z = mAABB.maxpos.z;
    aabb.maxpos.pad_ = 0.0f;
}

bool uGrassMarkPoint::getBoundary(MtSphere* sphere) {
    f32 t0 = mAABB.maxpos.x;
    f32 t1 = mAABB.maxpos.y;
    f32 t2 = mAABB.minpos.x;
    f32 t3 = mAABB.minpos.y;
    f32 t4 = mAABB.maxpos.z;
    f32 t5 = mAABB.minpos.z;
    sphere->pos.x = 0.5f * (t0 + t2);
    sphere->pos.y = 0.5f * (t1 + t3);
    sphere->pos.z = 0.5f * (t4 + t5);
    sphere->r = __builtin_sqrtf((((t0 - (0.5f * (t0 + t2))) * (t0 - (0.5f * (t0 + t2)))) + ((t1 - (0.5f * (t1 + t3))) * (t1 - (0.5f * (t1 + t3))))) + ((t4 - (0.5f * (t4 + t5))) * (t4 - (0.5f * (t4 + t5)))));
    return true;
}

void uGrassMarkPoint::move() {
    play();
}

void uGrassMarkPoint::moveAfter() {
    mWorldPos = mPoint;
    if (mpParent != nullptr && !mpParent->isEnable()) {
        mpParent = nullptr;
        kill();
    }
    if (mpParent != nullptr) {
        mWorldPos = mWorldPos.transform(mpParent->getWorldMatrix(mParentNo));
    }
    mAABB.minpos = mAABB.maxpos = mPoint;
    mAABB.minpos -= mAttenuation;
    mAABB.maxpos += mAttenuation;
}

void uGrassMarkPoint::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpParent != nullptr) {
        return;
    }
    mPoint.x = offset.x + mPoint.x;
    mPoint.y = offset.y + mPoint.y;
    mPoint.z = offset.z + mPoint.z;
}

void uGrassMarkLine::createProperty(MtPropertyList& s) {
    this->uGrassMark::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadPoint", &mHeadPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadAttenuation", &mHeadAttenuation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailPoint", &mTailPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailAttenuation", &mTailAttenuation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadParentNo", &mHeadParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTailParentNo", &mTailParentNo, 0u, 0u);
}

MtUI* uGrassMarkLine::createUI(MtProperty& prop) {
    return this->uGrassEffect::createUI(prop);
}

void uGrassMarkLine::getAABB(MtAABB& aabb) {
    aabb.minpos.x = mAABB.minpos.x;
    aabb.minpos.y = mAABB.minpos.y;
    aabb.minpos.z = mAABB.minpos.z;
    aabb.minpos.pad_ = 0.0f;
    aabb.maxpos.x = mAABB.maxpos.x;
    aabb.maxpos.y = mAABB.maxpos.y;
    aabb.maxpos.z = mAABB.maxpos.z;
    aabb.maxpos.pad_ = 0.0f;
}

bool uGrassMarkLine::getBoundary(MtSphere* sphere) {
    f32 t0 = mAABB.maxpos.x;
    f32 t1 = mAABB.maxpos.y;
    f32 t2 = mAABB.minpos.x;
    f32 t3 = mAABB.minpos.y;
    f32 t4 = mAABB.maxpos.z;
    f32 t5 = mAABB.minpos.z;
    sphere->pos.x = 0.5f * (t0 + t2);
    sphere->pos.y = 0.5f * (t1 + t3);
    sphere->pos.z = 0.5f * (t4 + t5);
    sphere->r = __builtin_sqrtf((((t0 - (0.5f * (t0 + t2))) * (t0 - (0.5f * (t0 + t2)))) + ((t1 - (0.5f * (t1 + t3))) * (t1 - (0.5f * (t1 + t3))))) + ((t4 - (0.5f * (t4 + t5))) * (t4 - (0.5f * (t4 + t5)))));
    return true;
}

void uGrassMarkLine::move() {
    play();
}

void uGrassMarkLine::moveAfter() {
    MtVector3 head = mHeadPoint;
    MtVector3 tail = mTailPoint;
    if (mpParent != nullptr && mpParent->getBeFlag() != 1 && mpParent->getBeFlag() != 2) {
        mpParent = nullptr;
        kill();
    }
    if (mpParent != nullptr) {
        head = head.transform(mpParent->getWorldMatrix(mHeadParentNo));
        tail = tail.transform(mpParent->getWorldMatrix(mTailParentNo));
    }
    mOrigin = tail;
    mAxis = head - tail;
    MtAABB tail_aabb(MtVector3(tail.x - mTailAttenuation, tail.y - mTailAttenuation, tail.z - mTailAttenuation), MtVector3(tail.x + mTailAttenuation, tail.y + mTailAttenuation, tail.z + mTailAttenuation));
    MtAABB head_aabb(MtVector3(head.x - mHeadAttenuation, head.y - mHeadAttenuation, head.z - mHeadAttenuation), MtVector3(head.x + mHeadAttenuation, head.y + mHeadAttenuation, head.z + mHeadAttenuation));
    mAABB.minpos = tail_aabb.minpos.minimize(head_aabb.minpos);
    mAABB.maxpos = tail_aabb.maxpos.maximize(head_aabb.maxpos);
}

void uGrassMarkLine::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpParent != nullptr) {
        return;
    }
    mHeadPoint.x = offset.x + mHeadPoint.x;
    mHeadPoint.y = offset.y + mHeadPoint.y;
    mHeadPoint.z = offset.z + mHeadPoint.z;
    mTailPoint.x = offset.x + mTailPoint.x;
    mTailPoint.y = offset.y + mTailPoint.y;
    mTailPoint.z = offset.z + mTailPoint.z;
}

const MtDTI& uGrassMark::getDTI() const {
    return uGrassMark::DTI;
}

MtVector4 uGrassMark::getInfo() {
    return MtVector4::Zero;
}

MtVector4 uGrassMark::getInfo2() {
    return MtVector4::Zero;
}

const MtDTI& uGrassMarkPoint::getDTI() const {
    return uGrassMarkPoint::DTI;
}

MtVector4 uGrassMarkPoint::getInfo() {
    MtVector4 result;
    f32 t0 = mAttenuation;
    result.x = mWorldPos.x;
    result.y = mWorldPos.y;
    result.z = mWorldPos.z;
    result.w = t0;
    return result;
}

const MtDTI& uGrassMarkLine::getDTI() const {
    return uGrassMarkLine::DTI;
}

MtVector4 uGrassMarkLine::getInfo() {
    MtVector4 result;
    f32 t0 = mTailAttenuation;
    result.x = mOrigin.x;
    result.y = mOrigin.y;
    result.z = mOrigin.z;
    result.w = t0;
    return result;
}

MtVector4 uGrassMarkLine::getInfo2() {
    MtVector4 result;
    f32 t0 = mHeadAttenuation;
    f32 t1 = mTailAttenuation;
    result.x = mAxis.x;
    result.y = mAxis.y;
    result.z = mAxis.z;
    result.w = t0 - t1;
    return result;
}

inline uGrassMark::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassMark::MyDTI uGrassMark::DTI("uGrassMark", &::uGrassEffect::DTI, 3984ul, 0u, 1u);

inline uGrassMarkPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassMarkPoint::MyDTI uGrassMarkPoint::DTI("uGrassMarkPoint", &::uGrassMark::DTI, 0xFF0ul, 0u, 0u);

inline uGrassMarkLine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassMarkLine::MyDTI uGrassMarkLine::DTI("uGrassMarkLine", &::uGrassMark::DTI, 4112ul, 0u, 0u);

inline uGrassMark::uGrassMark(f32 Mark, f32 Freeze, f32 ColorTeak, u32 Priority) : uGrassEffect(Priority) {
    // unproven
    mMark = Mark;
    mFreeze = Freeze;
    mColorTeak = ColorTeak;
    mpResource = nullptr;
    mSpeed = 1.0f;
    sGrass::getInstance()->addMark(this);
}

inline void* uGrassMarkLine::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uGrassMarkLine::DTI.::MtDTI::getID());
}

inline uGrassMarkLine::uGrassMarkLine(MtFloat3 Tail, MtFloat3 Head, f32 Attenuation) : uGrassMark(1.0f, 0.0f, 0.0f, 127), mHeadPoint(Head), mTailPoint(Tail), mHeadAttenuation(Attenuation), mTailAttenuation(Attenuation), mpParent(nullptr), mHeadParentNo(-1), mTailParentNo(-1) {
    mType = GMT_LINE;
}

inline void* uGrassMarkPoint::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uGrassMarkPoint::DTI.::MtDTI::getID());
}

