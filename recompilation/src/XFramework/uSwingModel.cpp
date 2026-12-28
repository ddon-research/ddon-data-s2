// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSwingModel.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cSwing.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawResource.h"
#include "nDrawVertexBuffer.h"
#include "rModel.h"
#include "rSwingModel.h"
#include "sScene.h"
#include "uBaseModel.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uSwingModel::MyDTI::newInstance() const {
    return new (16u) uSwingModel;
}

void uSwingModel::usage() {
}

void uSwingModel::createProperty(MtPropertyList& s) {
    this->uBaseModel::createProperty(s);
    mSwing.cSwingModel::createProperty(s);
}

MtUI* uSwingModel::createUI(MtProperty& prop) {
    return this->uBaseModel::createUI(prop);
}

void uSwingModel::setDepthBiasTexture(rTexture* p_texture) {
    mSwing.setDepthBiasTexture(p_texture);
}

void uSwingModel::setDepthBias(f32 bias) {
    mSwing.setDepthBias(bias);
}

void uSwingModel::draw(cDraw* pdraw) {
    uBaseModel::draw(pdraw);
    pdraw->setTexture(0x3a6u, nullptr);
    pdraw->setInputLayout(0u, 1u);
    pdraw->setInputLayout(0u, 2u);
    pdraw->setInputLayout(0u, 3u);
    pdraw->setVertexBuffer(1u, nullptr, 0u, 0u);
    pdraw->setVertexBuffer(2u, nullptr, 0u, 0u);
    pdraw->setVertexBuffer(3u, nullptr, 0u, 0u);
}

void uSwingModel::setCommonState(cDraw* pdraw) {
    uBaseModel::setCommonState(pdraw);
    
    const MtVector4& t1 = reinterpret_cast<const MtVector4&>(mBoundingSphere);
    MtAABB aabb;
    aabb.minpos = MtVector3(t1.x - t1.w, t1.y - t1.w, t1.z - t1.w);
    aabb.maxpos = MtVector3(t1.w + t1.x, t1.w + t1.y, t1.w + t1.z);
    mSwing.setup(pdraw, aabb);
    
    // workaround
    auto* t2 = reinterpret_cast<u8*>(pdraw);
    auto& t3 = reinterpret_cast<cDraw::CONTEXT*>(t2 + 0x108)->states[0x5fe];
    auto& t4 = *reinterpret_cast<const nDraw::SHADER_STATE**>(t2 + 0x20);
    const SO_HANDLE t5 = 0x5fe;
    
    if (*reinterpret_cast<const u64*>(&t3) != *reinterpret_cast<const u64*>(&t4[t5])) {
        if (*reinterpret_cast<const u32*>(t2 + 0x8c) & cDraw::ES_MATERIAL_MULTIPASS) {
            auto& t6 = *reinterpret_cast<u32*>(t2 + 0x9c);
            auto& t7 = reinterpret_cast<cDraw::STATE_CUE*>(t2 + 0x62e28)[t6];
            t7.index = t5;
            t7.layout = 0;
    
            t7.state = t3;
            ++t6;
        }
        __builtin_memcpy(&t3, &t4[t5], sizeof(u64));
        __builtin_memcpy(reinterpret_cast<u8*>(&t3) + sizeof(u64), &t5, sizeof(t5));
        auto& t8 = reinterpret_cast<cDraw::CONTEXT*>(t2 + 0x108)->sstate;
        t8.modified = 1;
        t8.modifiedcrc = 1;
    }
    
    if (mSwing.getSwing()) {
        mCacheMode = CACHE_NONE;
    }
}

__attribute__((weak)) void uSwingModel::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    DDON_STUB("uSwingModel::drawModel")
    /* stub */
}

void uSwingModel::resetShaderFunction(cDraw* pDraw) {
    pDraw->setFunction(0x61cu, 0x61cu);
    pDraw->setFunction(0x4a3u, 0x4a3u);
    pDraw->setFunction(0x600u, 0x600u);
    pDraw->setFunction(0x601u, 0x601u);
    pDraw->setFunction(0x5fcu, 0x5fcu);
    pDraw->setTexture(0x3a6u, nullptr);
}

MtObject* uSwingJointModel::MyDTI::newInstance() const {
    return new (16u) uSwingJointModel;
}

void uSwingJointModel::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    mSwing.cSwingModel::createProperty(s);
}

MtUI* uSwingJointModel::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

void uSwingJointModel::draw(cDraw* pdraw) {
    uModel::draw(pdraw);
    pdraw->setTexture(0x3a6u, nullptr);
    pdraw->setInputLayout(0u, 1u);
    pdraw->setInputLayout(0u, 2u);
    pdraw->setInputLayout(0u, 3u);
    pdraw->setVertexBuffer(1u, nullptr, 0u, 0u);
    pdraw->setVertexBuffer(2u, nullptr, 0u, 0u);
    pdraw->setVertexBuffer(3u, nullptr, 0u, 0u);
}

void uSwingJointModel::setCommonState(cDraw* pdraw) {
    uModel::setCommonState(pdraw);
    
    MtAABB aabb;
    aabb.minpos = MtVector3(mBoundingSphere.pos.x - mBoundingSphere.r,
                            mBoundingSphere.pos.y - mBoundingSphere.r,
                            mBoundingSphere.pos.z - mBoundingSphere.r);
    aabb.maxpos = MtVector3(mBoundingSphere.r + mBoundingSphere.pos.x,
                            mBoundingSphere.r + mBoundingSphere.pos.y,
                            mBoundingSphere.r + mBoundingSphere.pos.z);
    mSwing.setup(pdraw, aabb);
    
    pdraw->setFunction(0x5feu, 0x980385ffu);
    
    f32 decomp_scale = mpModel->getQuantPosScale();
    MtVector3 decomp_offset = mpModel->getQuantPosOffset();
    f32 comp_scale = 1.0f / decomp_scale;
    MtVector3 comp_offset = decomp_offset * (-comp_scale);
    
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x23eu, false);
    if (pct != nullptr) {
        pct->setScalarF(0x0u, comp_scale);
        pct->setVectorF(0x1800u, comp_offset);
        pct->setScalarF(0x4000u, decomp_scale);
        pct->setVectorF(0x5800u, decomp_offset);
        pdraw->endConstantBuffer(0x23eu);
    }
}

__attribute__((weak)) void uSwingJointModel::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    DDON_STUB("uSwingJointModel::drawModel")
    /* stub */
}

void uSwingJointModel::resetShaderFunction(cDraw* pDraw) {
    pDraw->setFunction(0x61cu, 0x61cu);
    pDraw->setFunction(0x4a3u, 0x4a3u);
    pDraw->setFunction(0x600u, 0x600u);
    pDraw->setFunction(0x601u, 0x601u);
    pDraw->setFunction(0x5fcu, 0x5fcu);
    pDraw->setTexture(0x3a6u, nullptr);
}

const MtDTI& uSwingModel::getDTI() const {
    return uSwingModel::DTI;
}

f32 uSwingModel::getLodDist(f32 vdist, const MtVector3& cpos) {
    return vdist;
}

const MtDTI& uSwingJointModel::getDTI() const {
    return uSwingJointModel::DTI;
}

inline uSwingModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSwingModel::MyDTI uSwingModel::DTI("uSwingModel", &::uBaseModel::DTI, 4592ul, 0u, 0u);

inline uSwingJointModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSwingJointModel::MyDTI uSwingJointModel::DTI("uSwingJointModel", &::uModel::DTI, 8096ul, 0u, 0u);

