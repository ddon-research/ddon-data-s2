// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uISC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "rISC.h"
#include "rModel.h"
#include "sRender.h"
#include "sScene.h"
#include "uBaseModel.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uISC::usage() {
}

const MtDTI& uISC::getDTI() const {
    return uISC::DTI;
}

uISC::~uISC() {
    if (mpTexDepthNorm != nullptr) {
        mpTexDepthNorm->release();
        mpTexDepthNorm = nullptr;
    }
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpResISC == nullptr) {
        return;
    }
    mpResISC->release();
    mpResISC = nullptr;
}

void uISC::setup() {
    this->cUnit::setup();
    mpTexDepthNorm = new (16u) nDraw::Texture(32u, 32u, 1u, 1u, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 0u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
    mpDepthStencil = new (16u) nDraw::Texture(32u, 32u, 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
}

__attribute__((weak)) void uISC::move() {
    DDON_STUB("uISC::move")
    /* stub */
}

void uISC::moveAfter() {
}

void uISC::sync() {
}

__attribute__((weak)) void uISC::draw(cDraw* pdraw) {
    DDON_STUB("uISC::draw")
    /* stub */
}

MtUI* uISC::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uISC::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpCamTargetUnit", reinterpret_cast<MT_MFUNC>(&::uISC::getCamTargetUnit), reinterpret_cast<MT_MFUNC>(&::uISC::setCamTargetUnit), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpDrawTargetUnit[0]", reinterpret_cast<MT_MFUNC>(&::uISC::getDrawTargetUnit0), reinterpret_cast<MT_MFUNC>(&::uISC::setDrawTargetUnit0), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpDrawTargetUnit[1]", reinterpret_cast<MT_MFUNC>(&::uISC::getDrawTargetUnit1), reinterpret_cast<MT_MFUNC>(&::uISC::setDrawTargetUnit1), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpDrawTargetUnit[2]", reinterpret_cast<MT_MFUNC>(&::uISC::getDrawTargetUnit2), reinterpret_cast<MT_MFUNC>(&::uISC::setDrawTargetUnit2), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpDrawTargetUnit[3]", reinterpret_cast<MT_MFUNC>(&::uISC::getDrawTargetUnit3), reinterpret_cast<MT_MFUNC>(&::uISC::setDrawTargetUnit3), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpDrawTargetUnit[4]", reinterpret_cast<MT_MFUNC>(&::uISC::getDrawTargetUnit4), reinterpret_cast<MT_MFUNC>(&::uISC::setDrawTargetUnit4), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpResISC", "resource", reinterpret_cast<MT_MFUNC>(&::uISC::getResource), reinterpret_cast<MT_MFUNC>(&::uISC::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Save ISC Resource", static_cast<MT_MFUNC32>(&::uISC::saveResource), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsc", static_cast<MtObject*>(&mIsc), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexDepthNorm", reinterpret_cast<MtObject* *>(&mpTexDepthNorm), 3u, 0u);
    this->cUnit::createProperty(s);
}

static auto ddon_emit_0x01b62170 __attribute__((used)) = &uISC::getCamTargetUnit;

static auto ddon_emit_0x01b62180 __attribute__((used)) = &uISC::setCamTargetUnit;

static auto ddon_emit_0x01b62190 __attribute__((used)) = &uISC::getDrawTargetUnit0;

static auto ddon_emit_0x01b621a0 __attribute__((used)) = &uISC::setDrawTargetUnit0;

static auto ddon_emit_0x01b621b0 __attribute__((used)) = &uISC::getDrawTargetUnit1;

static auto ddon_emit_0x01b621c0 __attribute__((used)) = &uISC::setDrawTargetUnit1;

static auto ddon_emit_0x01b621d0 __attribute__((used)) = &uISC::getDrawTargetUnit2;

static auto ddon_emit_0x01b621e0 __attribute__((used)) = &uISC::setDrawTargetUnit2;

static auto ddon_emit_0x01b621f0 __attribute__((used)) = &uISC::getDrawTargetUnit3;

static auto ddon_emit_0x01b62200 __attribute__((used)) = &uISC::setDrawTargetUnit3;

static auto ddon_emit_0x01b62210 __attribute__((used)) = &uISC::getDrawTargetUnit4;

static auto ddon_emit_0x01b62220 __attribute__((used)) = &uISC::setDrawTargetUnit4;

__attribute__((weak)) void uISC::setTargetPrimState(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, u32 unitLoop) {
    DDON_STUB("uISC::setTargetPrimState")
    /* stub */
}

__attribute__((weak)) void uISC::setTargetCommonState(cDraw* pdraw, u32 unitLoop) {
    DDON_STUB("uISC::setTargetCommonState")
    /* stub */
}

__attribute__((weak)) void uISC::setResource(rISC* p) {
    DDON_STUB("uISC::setResource")
    /* stub */
}

rISC* uISC::getResource() {
    return mpResISC;
}

void uISC::saveResource(u32 mode) {
}

u32 uISC::getUnitNum() {
    return 5;
}

bool uISC::isEnableCamTargetUnit() {
    if (mpCamTargetUnit != nullptr) {
        return (mpCamTargetUnit->mBeFlag - 1u) <= 1u;
    } else {
        return false;
    }
}

bool uISC::isEnableDrawTargetUnit(u32 i) {
    if (mpDrawTargetUnit[i] != nullptr) {
        return (mpDrawTargetUnit[i]->::cUnit::mBeFlag - 1u) <= 1u;
    } else {
        return false;
    }
}

const MtMatrix& uISC::getCamTargetJointMatrix(s32 jointIndex) const {
    if (jointIndex != -1) {
        return mpCamTargetUnit->mJoint[static_cast<unsigned int>(jointIndex)].mWmat;
    } else {
        return mpCamTargetUnit->mWmat;
    }
}

const MtMatrix* uISC::getCamTargetJointInverseMatrix() const {
    return mpCamTargetUnit->mpModel->mImat;
}

f32 uISC::getCamTargetQuantPosScale() const {
    return mpCamTargetUnit->mpModel->mQuantPosScale;
}

const MtVector3& uISC::getCamTargetQuantPosOffset() const {
    return mpCamTargetUnit->mpModel->mQuantPosOffset;
}

const MtMatrix& uISC::getDrawTargetWorldNullMatrix(u32 i) const {
    return mpDrawTargetUnit[i]->::uCoord::mWmat;
}

u32 uISC::getDrawTargetJointNum(u32 i) const {
    return mpDrawTargetUnit[i]->mpModel->mJointNum;
}

const rModel::PRIMITIVE_INFO* uISC::getDrawTargetPrimitives(u32 i) const {
    return mpDrawTargetUnit[i]->mpModel->mPrimitiveInfo;
}

u32 uISC::getDrawTargetPrimitiveNum(u32 i) const {
    return mpDrawTargetUnit[i]->mpModel->mPrimitiveNum;
}

nDraw::VertexBuffer* uISC::getDrawTargetVertexBuffer(u32 i) const {
    return mpDrawTargetUnit[i]->mpModel->mpVertexBuffer;
}

nDraw::IndexBuffer* uISC::getDrawTargetIndexBuffer(u32 i) const {
    return mpDrawTargetUnit[i]->mpModel->mpIndexBuffer;
}

inline uISC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uISC::MyDTI uISC::DTI("uISC", &::cUnit::DTI, 560ul, 0u, 0u);

MtObject* uISC::MyDTI::newInstance() const {
    return new (16u) uISC;
}

const MtDTI& uISC::ISC::getDTI() const {
    return uISC::ISC::DTI;
}

void uISC::ISC::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "IscID", &IscID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Use Back (IscID+1)", &enableBack, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "joint", &joint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "cam", &cam, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AllOn", reinterpret_cast<MT_MFUNC32>(&::uISC::ISC::setClusterDispAll), 0u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "AllOff", reinterpret_cast<MT_MFUNC32>(&::uISC::ISC::setClusterDispAll), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ClustersDisp", reinterpret_cast<MT_MFUNC>(&::uISC::ISC::isClusterDisp), reinterpret_cast<MT_MFUNC>(&::uISC::ISC::setClusterDisp), 160u, reinterpret_cast<MT_MFUNC>(&::uISC::ISC::getClusterNum), reinterpret_cast<MT_MFUNC>(&::uISC::ISC::setClusterNum));
}

MtUI* uISC::ISC::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool uISC::ISC::isClusterDisp(u32 no) const {
    return ((mClusterDisp[no >> 5] >> (no & 31u)) & 1u) != 0;
}

void uISC::ISC::setClusterDisp(bool disp, u32 no) {
    mClusterDisp[no >> 5] = static_cast<unsigned int>(static_cast<unsigned long>(mClusterDisp[no >> 5] & (static_cast<unsigned int>(1ul << (no & 31u)) ^ 0xFFFFFFFFu)) | (static_cast<unsigned long>(disp) << static_cast<unsigned long>(no & 31u)));
}

void uISC::ISC::setClusterDispAll(bool disp) {
    // Approximate from the ELF
    if (disp) {
        mClusterDisp[14] = 0xFFFFFFFF;
        mClusterDisp[15] = 0xFFFFFFFF;
        mClusterDisp[12] = 0xFFFFFFFF;
        mClusterDisp[13] = 0xFFFFFFFF;
        mClusterDisp[10] = 0xFFFFFFFF;
        mClusterDisp[11] = 0xFFFFFFFF;
        mClusterDisp[8] = 0xFFFFFFFF;
        mClusterDisp[9] = 0xFFFFFFFF;
        mClusterDisp[6] = 0xFFFFFFFF;
        mClusterDisp[7] = 0xFFFFFFFF;
        mClusterDisp[4] = 0xFFFFFFFF;
        mClusterDisp[5] = 0xFFFFFFFF;
        mClusterDisp[2] = 0xFFFFFFFF;
        mClusterDisp[3] = 0xFFFFFFFF;
        mClusterDisp[0] = 0xFFFFFFFF;
        mClusterDisp[1] = 0xFFFFFFFF;
    } else {
        mClusterDisp[14] = 0;
        mClusterDisp[15] = 0;
        mClusterDisp[12] = 0;
        mClusterDisp[13] = 0;
        mClusterDisp[10] = 0;
        mClusterDisp[11] = 0;
        mClusterDisp[8] = 0;
        mClusterDisp[9] = 0;
        mClusterDisp[6] = 0;
        mClusterDisp[7] = 0;
        mClusterDisp[4] = 0;
        mClusterDisp[5] = 0;
        mClusterDisp[2] = 0;
        mClusterDisp[3] = 0;
        mClusterDisp[0] = 0;
        mClusterDisp[1] = 0;
    }
}

static auto ddon_emit_0x01b62a80 __attribute__((used)) = &uISC::ISC::getClusterNum;

void uISC::ISC::setClusterNum(u32) {
}

inline uISC::ISC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uISC::ISC::MyDTI uISC::ISC::DTI("uISC::ISC", &::MtObject::DTI, 240ul, 0u, 0u);

__attribute__((weak)) MtObject* uISC::ISC::MyDTI::newInstance() const {
    DDON_STUB("uISC::ISC::MyDTI::newInstance")
    return nullptr;
}

inline void* uISC::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uISC::DTI)->memAlloc(sz, align, uISC::DTI.getID());
}

inline uISC::uISC() {
    // unproven
    setDrawMode(1);
    mpResISC = nullptr;
    mpTexDepthNorm = nullptr;
    mpDepthStencil = nullptr;
    mpCamTargetUnit = nullptr;
    for (u32 i = 0; i < 5; i++) {
        mpDrawTargetUnit[i] = nullptr;
    }
}

