// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uModelEx.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawRasterizerState.h"
#include "nDrawResource.h"
#include "nDrawVertexBuffer.h"
#include "rModel.h"
#include "rModelMontage.h"
#include "rTexture.h"
#include "sScene.h"
#include "uBaseModel.h"
#include "uCoord.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uActorModel::Constraint::MyDTI::newInstance() const {
    return new (16u) uActorModel::Constraint;
}

void uActorModel::Constraint::adjust(uModel::Joint* pjnt, uModel* pmod) {
    uCoord* pcoord = pmod->mpParent;
    if (pcoord != nullptr) {
        pjnt->mWmat = pcoord->getWorldMatrix(mParentJntNo);
    }
}

void uActorModel::Constraint::setJointNo(u32 no) {
    if (mpModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 20)] != 0xFF) {
        mpModel->mJoint[mpModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 20)]].setConstraint(static_cast<uModel::Constraint*>(nullptr));
    }
    uModel* v0_0 = mpModel;
    const u8* v0_1 = mpModel->mJointTable;
    mJntNo = no;
    if (v0_1[static_cast<unsigned char>(no)] != 0xFF) {
        v0_0->mJoint[v0_1[static_cast<unsigned char>(no)]].setConstraint(static_cast<uModel::Constraint*>(this));
        return;
    }
}

void uActorModel::Constraint::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mParentJntNo", &mParentJntNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mJntNo", reinterpret_cast<MT_MFUNC>(&::uActorModel::Constraint::getJointNo), reinterpret_cast<MT_MFUNC>(&::uActorModel::Constraint::setJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b633a0 __attribute__((used)) = &uActorModel::Constraint::getJointNo;

MtUI* uActorModel::Constraint::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uActorModel::MyDTI::newInstance() const {
    return new (16u) uActorModel;
}

void uActorModel::usage() {
}

uActorModel::uActorModel() {
    for (u32 i = 0; i < 8; i++) {
        mMotion[i].setAttr(Motion::A_STOP | Motion::A_NULL_ANGLE_FIX | Motion::A_NULL_TRANS_FIX_SCALE);
    }
    for (u32 i = 0; i < 64; i++) {
        mConstraint[i].mpModel = this;
    }
    mpMontage = nullptr;
    mMontageNo = 0;
    mOffsetPos = MtVector3::Zero;
    mOffsetAngle = MtVector3::Zero;
}

uActorModel::~uActorModel() {
    if (mpMontage == nullptr) {
        return;
    }
    mpMontage->release();
    mpMontage = nullptr;
}

void uActorModel::move() {
    uModel::moveMotion();
    mPos += mOffsetPos;
    MtVector3 angle = getAngle();
    setAngle(angle + mOffsetAngle);
    updateLocalMatrix();
    updateWorldMatrix();
    mPos -= mOffsetPos;
    setAngle(angle);
    if (mpMontage != nullptr) {
        mpMontage->apply(this, mMontageNo);
    }
}

void uActorModel::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetPos", &mOffsetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetAngle", &mOffsetAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpMontage", "resource", static_cast<void*>(&mpMontage), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMontageNo", &mMontageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConstraint", static_cast<MtObject*>(&mConstraint[0]), 32u, 64u);
}

void uActorModel::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

MtUI* uActorModel::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

MtObject* uModelSky::MyDTI::newInstance() const {
    return new (16u) uModelSky;
}

uModelSky::~uModelSky() {
    if (mpBaseMap[0] != nullptr) {
        mpBaseMap[0]->cResource::release();
        mpBaseMap[0] = nullptr;
    }
    if (mpBaseMap[1] == nullptr) {
        return;
    }
    mpBaseMap[1]->cResource::release();
    mpBaseMap[1] = nullptr;
}

void uModelSky::draw(cDraw* pdraw) {
    SO_HANDLE fog = pdraw->getFunction(0xb37ad4dbu);
    pdraw->setFunction(0xb37ad4dbu, 0x4ea8b4ddu);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x214u, false);
    if (pct) {
        pct->setScalarF(0u, mFogMulRate);
        pct->setScalarF(0x1000u, mFogAddRate);
    }
    pdraw->endConstantBuffer(0x214u);
    uBaseModel::draw(pdraw);
    pdraw->setFunction(0xb37ad4dbu, fog);
}

MtUI* uModelSky::createUI(MtProperty& prop) {
    return this->uBaseModel::createUI(prop);
}

void uModelSky::createProperty(MtPropertyList& s) {
    this->uBaseModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpBaseMap", "resource", static_cast<void*>(&mpBaseMap[0]), 32u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "mLerp", &mLerp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogMulRate", &mFogMulRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogAddRate", &mFogAddRate, 0u, 0u);
}

void uModelSky::updateWorldMatrix() {
    this->uBaseModel::updateWorldMatrix();
}

MtObject* uModelPlaneClip::MyDTI::newInstance() const {
    return new (16u) uModelPlaneClip;
}

uModelPlaneClip::~uModelPlaneClip() {
}

MtUI* uModelPlaneClip::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

MtVector3 uModelPlaneClip::getPlaneNormal() {
    MtPlane plane = mPlaneVector;
    return plane.getNormal();
}

void uModelPlaneClip::setPlaneNormal(MtVector3& v) {
    MtPlane plane = mPlaneVector;
    plane.normal = v.normalize();
    mPlaneVector = plane;
}

MtVector3 uModelPlaneClip::getPlaneOffset() {
    return mPlaneOffset;
}

void uModelPlaneClip::setPlaneOffset(MtVector3& v) {
    mPlaneOffset = v;
    MtPlane plane = mPlaneVector;
    plane.initialize(plane.getNormal(), getWorldPos() + mPlaneOffset);
    mPlaneVector = plane;
}

void uModelPlaneClip::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableClip", &mEnableClip, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mPlaneNormal", reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::getPlaneNormal), reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::setPlaneNormal), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mPlaneOffset", reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::getPlaneOffset), reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::setPlaneOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void uModelPlaneClip::move() {
    uModel::move();
    if (mEnableClip) {
        MtPlane plane = mPlaneVector;
        plane.initialize(plane.getNormal(), getWorldPos() + mPlaneOffset);
        mPlaneVector = plane;
    }
}

MtObject* uModelSymmetry::MyDTI::newInstance() const {
    return new (16u) uModelSymmetry;
}

void uModelSymmetry::usage() {
}

__attribute__((weak)) void uModelSymmetry::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    DDON_STUB("uModelSymmetry::drawModel")
    /* stub */
}

const MtDTI& uModelSymmetry::getDTI() const {
    return uModelSymmetry::DTI;
}

const MtDTI& uActorModel::Constraint::getDTI() const {
    return uActorModel::Constraint::DTI;
}

const MtDTI& uActorModel::getDTI() const {
    return uActorModel::DTI;
}

const MtDTI& uModelSky::getDTI() const {
    return uModelSky::DTI;
}

const MtDTI& uModelPlaneClip::getDTI() const {
    return uModelPlaneClip::DTI;
}

inline uActorModel::Constraint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uActorModel::Constraint::MyDTI uActorModel::Constraint::DTI("uActorModel::Constraint", &::MtObject::DTI, 24ul, 0u, 0u);

inline uActorModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uActorModel::MyDTI uActorModel::DTI("uActorModel", &::uModel::DTI, 9616ul, 0u, 0u);

inline uModelSky::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModelSky::MyDTI uModelSky::DTI("uModelSky", &::uBaseModel::DTI, 4560ul, 0u, 0u);

inline uModelPlaneClip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModelPlaneClip::MyDTI uModelPlaneClip::DTI("uModelPlaneClip", &::uModel::DTI, 8080ul, 0u, 0u);

inline uModelSymmetry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModelSymmetry::MyDTI uModelSymmetry::DTI("uModelSymmetry", &::uBaseModel::DTI, 4528ul, 0u, 0u);

inline void* uActorModel::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uActorModel::DTI)->memAlloc(sz, align, ::uActorModel::DTI.getID());
}

inline void* uModelPlaneClip::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uModelPlaneClip::DTI.::MtDTI::getID());
}

inline uModelPlaneClip::uModelPlaneClip() {
    mEnableClip = false;
    mPlaneOffset = MtVector3::Zero;
    mPlaneVector = MtPlane(MtVector3::AxisY, MtVector3::Zero);
}

