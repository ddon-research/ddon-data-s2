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

const MtDTI& uSwingJointModel::getDTI() const {
    return uSwingJointModel::DTI;
}

void uSwingJointModel::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    mSwing.cSwingModel::createProperty(s);
}

MtUI* uSwingJointModel::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

__attribute__((weak)) void uSwingJointModel::draw(cDraw* pdraw) {
    DDON_STUB("uSwingJointModel::draw")
    /* stub */
}

__attribute__((weak)) void uSwingJointModel::resetShaderFunction(cDraw* pDraw) {
    DDON_STUB("uSwingJointModel::resetShaderFunction")
    /* stub */
}

__attribute__((weak)) void uSwingJointModel::setCommonState(cDraw* pdraw) {
    DDON_STUB("uSwingJointModel::setCommonState")
    /* stub */
}

__attribute__((weak)) void uSwingJointModel::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    DDON_STUB("uSwingJointModel::drawModel")
    /* stub */
}

MtObject* uSwingJointModel::MyDTI::newInstance() const {
    return new (16u) uSwingJointModel;
}

void uSwingModel::usage() {
}

const MtDTI& uSwingModel::getDTI() const {
    return uSwingModel::DTI;
}

void uSwingModel::createProperty(MtPropertyList& s) {
    this->uBaseModel::createProperty(s);
    mSwing.cSwingModel::createProperty(s);
}

MtUI* uSwingModel::createUI(MtProperty& prop) {
    return this->uBaseModel::createUI(prop);
}

__attribute__((weak)) void uSwingModel::draw(cDraw* pdraw) {
    DDON_STUB("uSwingModel::draw")
    /* stub */
}

void uSwingModel::setDepthBiasTexture(rTexture* p_texture) {
    mSwing.setDepthBiasTexture(p_texture);
}

void uSwingModel::setDepthBias(f32 bias) {
    mSwing.setDepthBias(bias);
}

void uSwingModel::resetShaderFunction(cDraw* pDraw) {
    pDraw->setFunction(0x61cu, 0x61cu);
    pDraw->setFunction(0x4a3u, 0x4a3u);
    pDraw->setFunction(0x600u, 0x600u);
    pDraw->setFunction(0x601u, 0x601u);
    pDraw->setFunction(0x5fcu, 0x5fcu);
    pDraw->setTexture(0x3a6u, nullptr);
}

f32 uSwingModel::getLodDist(f32 vdist, const MtVector3& cpos) {
    return vdist;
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

MtObject* uSwingModel::MyDTI::newInstance() const {
    return new (16u) uSwingModel;
}

inline uSwingModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSwingModel::MyDTI uSwingModel::DTI("uSwingModel", &::uBaseModel::DTI, 4592ul, 0u, 0u);

inline uSwingJointModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSwingJointModel::MyDTI uSwingJointModel::DTI("uSwingJointModel", &::uModel::DTI, 8096ul, 0u, 0u);

