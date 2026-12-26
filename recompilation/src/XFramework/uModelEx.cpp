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

void uActorModel::usage() {
}

const MtDTI& uActorModel::getDTI() const {
    return uActorModel::DTI;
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

void uActorModel::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetPos", &mOffsetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetAngle", &mOffsetAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpMontage", "resource", static_cast<void*>(&mpMontage), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMontageNo", &mMontageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConstraint", static_cast<MtObject*>(&mConstraint[0]), 32u, 64u);
}

MtUI* uActorModel::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

void uActorModel::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

__attribute__((weak)) void uActorModel::move() {
    DDON_STUB("uActorModel::move")
    /* stub */
}

MtObject* uActorModel::MyDTI::newInstance() const {
    return new (16u) uActorModel;
}

const MtDTI& uActorModel::Constraint::getDTI() const {
    return uActorModel::Constraint::DTI;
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

static auto ddon_emit_0x01b633a0 __attribute__((used)) = &uActorModel::Constraint::getJointNo;

void uActorModel::Constraint::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mParentJntNo", &mParentJntNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mJntNo", reinterpret_cast<MT_MFUNC>(&::uActorModel::Constraint::getJointNo), reinterpret_cast<MT_MFUNC>(&::uActorModel::Constraint::setJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uActorModel::Constraint::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uActorModel::Constraint::MyDTI::newInstance() const {
    return new (16u) uActorModel::Constraint;
}

const MtDTI& uModelPlaneClip::getDTI() const {
    return uModelPlaneClip::DTI;
}

uModelPlaneClip::~uModelPlaneClip() {
}

MtUI* uModelPlaneClip::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

void uModelPlaneClip::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableClip", &mEnableClip, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mPlaneNormal", reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::getPlaneNormal), reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::setPlaneNormal), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mPlaneOffset", reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::getPlaneOffset), reinterpret_cast<MT_MFUNC>(&::uModelPlaneClip::setPlaneOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void uModelPlaneClip::move() {
    DDON_STUB("uModelPlaneClip::move")
    /* stub */
}

__attribute__((weak)) MtVector3 uModelPlaneClip::getPlaneNormal() {
    DDON_STUB("uModelPlaneClip::getPlaneNormal")
    __builtin_unreachable();
}

__attribute__((weak)) void uModelPlaneClip::setPlaneNormal(MtVector3& v) {
    DDON_STUB("uModelPlaneClip::setPlaneNormal")
    /* stub */
}

MtVector3 uModelPlaneClip::getPlaneOffset() {
    return mPlaneOffset;
}

__attribute__((weak)) void uModelPlaneClip::setPlaneOffset(MtVector3& v) {
    DDON_STUB("uModelPlaneClip::setPlaneOffset")
    /* stub */
}

__attribute__((weak)) MtObject* uModelPlaneClip::MyDTI::newInstance() const {
    DDON_STUB("uModelPlaneClip::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uModelSky::getDTI() const {
    return uModelSky::DTI;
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

__attribute__((weak)) void uModelSky::draw(cDraw* pdraw) {
    DDON_STUB("uModelSky::draw")
    /* stub */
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

MtObject* uModelSky::MyDTI::newInstance() const {
    return new (16u) uModelSky;
}

void uModelSymmetry::usage() {
}

const MtDTI& uModelSymmetry::getDTI() const {
    return uModelSymmetry::DTI;
}

__attribute__((weak)) void uModelSymmetry::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    DDON_STUB("uModelSymmetry::drawModel")
    /* stub */
}

MtObject* uModelSymmetry::MyDTI::newInstance() const {
    return new (16u) uModelSymmetry;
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

