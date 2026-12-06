// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cPrim.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cPrimBuffer.h"
#include "cPrimObj.h"
#include "cPrimTagList.h"
#include "cPrimTexHandle.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawRasterizerState.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nPrim.h"
#include "rModel.h"
#include "sPrimitive.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cPrim::getDTI() const {
    return cPrim::DTI;
}

void* cPrim::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cPrim::DTI)->memAlloc(sz, align, cPrim::DTI.mID);
}

cPrim::cPrim() {
    DDON_STUB("cPrim::cPrim")
    /* stub */
}

cPrim::~cPrim() {
    if (mpPrimBuffer != nullptr) {
        delete mpPrimBuffer;
        mpPrimBuffer = nullptr;
    }
    if (mpPrimTagList == nullptr) {
        return;
    }
    delete mpPrimTagList;
    mpPrimTagList = nullptr;
}

MtUI* cPrim::createUI(MtProperty& prop) {
    return nullptr;
}

void cPrim::createProperty(MtPropertyList& prop_list) {
    mpPrimTagList->createProperty(prop_list);
    mpPrimBuffer->createProperty(prop_list);
}

s32 cPrim::push(bool use_vscr) {
    u32 t0 = mCurrentStack;
    if (t0 <= 5u) {
        mpPrimTagList->push();
        mStack[t0].p_draw = nullptr;
        mStack[t0].p_model = nullptr;
        mStack[t0].use_vscr = use_vscr;
        mCurrentStack = mCurrentStack + 1u;
        return 0;
    } else {
        return 9;
    }
}

s32 cPrim::pop() {
    if (mCurrentStack != 0) {
        mpPrimTagList->pop();
        mCurrentStack = mCurrentStack - 1u;
        return 0;
    } else {
        return 10;
    }
}

__attribute__((weak)) void cPrim::setCDraw(cDraw* p_draw) {
    DDON_STUB("cPrim::setCDraw")
    /* stub */
}

void cPrim::clear() {
    // Approximate from the ELF
    mpPrimBuffer->resetBuffer();
    mTexHandle.mCurrentIdx = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 752) = 0;
    mTexHandle.mpTexture = nullptr;
    mCurrentTexHandle = 0;
    mTexture.p_alpha = nullptr;
    mTexture.p_mask = nullptr;
    mTexture.p_normal = nullptr;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 208) = 0;
    mTexture.flags = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 204) = 0;
    mCurrentStack = 0;
    mMetaDataChanged = false;
    mpMetaData = nullptr;
    mMetaData.p_data[7] = nullptr;
    mMetaData.p_data[6] = nullptr;
    mMetaData.p_data[5] = nullptr;
    mMetaData.p_data[4] = nullptr;
    mMetaData.p_data[3] = nullptr;
    mMetaData.p_data[2] = nullptr;
    mMetaData.p_data[1] = nullptr;
    mMetaData.p_data[0] = nullptr;
}

__attribute__((weak)) void cPrim::sortTags(uintptr param) {
    DDON_STUB("cPrim::sortTags")
    /* stub */
}

__attribute__((weak)) s32 cPrim::drawLineStripG(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    DDON_STUB("cPrim::drawLineStripG")
    return {};
}

__attribute__((weak)) s32 cPrim::drawLineStripGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    DDON_STUB("cPrim::drawLineStripGT")
    return {};
}

__attribute__((weak)) s32 cPrim::drawPolyStripG(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    DDON_STUB("cPrim::drawPolyStripG")
    return {};
}

__attribute__((weak)) s32 cPrim::drawPolyStripFT(const nPrim::Vertex* p_array, const u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume, bool norm_tg) {
    DDON_STUB("cPrim::drawPolyStripFT")
    return {};
}

__attribute__((weak)) s32 cPrim::drawPolyStripGT(const nPrim::Vertex* p_array, const u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume, bool norm_tg) {
    DDON_STUB("cPrim::drawPolyStripGT")
    return {};
}

__attribute__((weak)) s32 cPrim::drawParticle(const MtVector3& pos, u32 volume, const nPrim::Rect& rect, const MtColor& color, u32 hdr_intensity, f32 scale, f32 aspect_ratio, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    DDON_STUB("cPrim::drawParticle")
    return {};
}

__attribute__((weak)) s32 cPrim::drawParticleEx(const MtVector3& pos, const MtPoint& center_pos, u32 volume, const nPrim::Rect& rect, const MtColor& color, u32 hdr_intensity, f32 scale, f32 aspect_ratio, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    DDON_STUB("cPrim::drawParticleEx")
    return {};
}

__attribute__((weak)) s32 cPrim::drawParticleNT(const MtVector3& pos, u32 volume, const nPrim::Rect& rect, const MtFloat2& size, const MtColor& color, u32 hdr_intensity, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    DDON_STUB("cPrim::drawParticleNT")
    return {};
}

__attribute__((weak)) s32 cPrim::drawParticleExNT(const MtVector3& pos, const MtFloat2& center_pos, u32 volume, const nPrim::Rect& rect, const MtFloat2& size, const MtColor& color, u32 hdr_intensity, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    DDON_STUB("cPrim::drawParticleExNT")
    return {};
}

__attribute__((weak)) s32 cPrim::drawPolyLineGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Rect& rect, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    DDON_STUB("cPrim::drawPolyLineGT")
    return {};
}

__attribute__((weak)) s32 cPrim::draw2DPolyLineGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Rect& rect, const nPrim::Material& material, s32 zofs, s32 depth) {
    DDON_STUB("cPrim::draw2DPolyLineGT")
    return {};
}

__attribute__((weak)) s32 cPrim::drawPolyLineGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume, f32 texofs) {
    DDON_STUB("cPrim::drawPolyLineGT")
    return {};
}

__attribute__((weak)) s32 cPrim::draw2DSpriteEx(f32 x, f32 y, f32 z, const MtPoint& center_pos, const nPrim::Rect& rect, const MtColor& color, f32 scale, const nPrim::Material& material, u32 rot, s32 depth, u32 hdr_intensity) {
    DDON_STUB("cPrim::draw2DSpriteEx")
    return {};
}

__attribute__((weak)) s32 cPrim::drawLensFlare(f32 x, f32 y, f32 z, const MtPoint& center_pos, const nPrim::Rect& rect, const MtColor& color, f32 scale, const nPrim::Material& material, u32 rot, s32 depth, u32 hdr_intensity, u32 occ) {
    DDON_STUB("cPrim::drawLensFlare")
    return {};
}

__attribute__((weak)) s32 cPrim::draw2DStretchSpriteEx(const nPrim::FRect& dest, f32 z, const MtPoint& center_pos, const nPrim::Rect& rect, const MtColor& color, const nPrim::Material& material, u32 rot, s32 depth, u32 hdr_intensity) {
    DDON_STUB("cPrim::draw2DStretchSpriteEx")
    return {};
}

__attribute__((weak)) s32 cPrim::draw2DLineStripG(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 depth) {
    DDON_STUB("cPrim::draw2DLineStripG")
    return {};
}

__attribute__((weak)) s32 cPrim::draw2DLineStripGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 depth) {
    DDON_STUB("cPrim::draw2DLineStripGT")
    return {};
}

__attribute__((weak)) s32 cPrim::draw2DPolyStripFT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 depth) {
    DDON_STUB("cPrim::draw2DPolyStripFT")
    return {};
}

__attribute__((weak)) s32 cPrim::setModel(cDraw* p_draw, rModel* p_model, const MtSphere& boundary, u32 light_group, u32 shadow_group, s32 priority_bias, const cPrim::SmoothEdge& smooth_edge) {
    DDON_STUB("cPrim::setModel")
    return {};
}

__attribute__((weak)) s32 cPrim::drawModel(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset, u32 shadow_group) {
    DDON_STUB("cPrim::drawModel")
    return {};
}

__attribute__((weak)) s32 cPrim::begin2DModel(cDraw* p_draw, rModel* p_model, const MtSphere& boundary, const u32 light_group, const cPrim::PrimCamera& cam, u32 depth) {
    DDON_STUB("cPrim::begin2DModel")
    return {};
}

__attribute__((weak)) s32 cPrim::end2DModel(cDraw* p_draw) {
    p_draw->setupScene(mSave2DView, mSave2DProj, mSave2DViewport, 100);
    
    // workaround
    cDraw::TARGET_STATE& t1 = *reinterpret_cast<cDraw::TARGET_STATE*>(reinterpret_cast<u8*>(p_draw) + 0x108);
    if (mSave2DViewport.r != t1.scissor.r ||
        mSave2DViewport.t != t1.scissor.t ||
        mSave2DViewport.l != t1.scissor.l ||
        mSave2DViewport.b != t1.scissor.b) {
        t1.scissor = mSave2DViewport;
        t1.rscissor = mSave2DViewport;
        t1.rscissor.l /= 2;
        t1.rscissor.t /= 2;
        t1.rscissor.r /= 2;
        t1.rscissor.b /= 2;
        t1.modified = 1;
    }
    return 0;
}

__attribute__((weak)) s32 cPrim::draw2DModel(cDraw* p_draw, const MtRect& rect, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset, bool clear_z) {
    DDON_STUB("cPrim::draw2DModel")
    return {};
}

__attribute__((weak)) s32 cPrim::drawCloudBillboard(const MtVector3& gen_pos, const MtVector3& local_pos, f32 size, f32 asp, f32 alpha, const nPrim::Rect& rect, const nPrim::Material& material, s32 depth) {
    DDON_STUB("cPrim::drawCloudBillboard")
    return {};
}

__attribute__((weak)) s32 cPrim::drawCloudParticle(const MtVector3& gen_pos, const MtVector3& pos0, const MtVector3& pos1, const MtVector3& pos2, const MtVector3& pos3, f32 alpha, const nPrim::Rect& rect, const nPrim::Material& material, s32 depth) {
    DDON_STUB("cPrim::drawCloudParticle")
    return {};
}

__attribute__((weak)) s32 cPrim::writeToBuffer(void* p_vb, u32 vb_size, const nPrim::Material& material, u32 prim_type, s32 order, u32 vtx_cnt, u32 idx_cnt) {
    DDON_STUB("cPrim::writeToBuffer")
    return {};
}

__attribute__((weak)) void cPrim::setModelCmn(cDraw* p_draw, rModel* p_model, const MtSphere& boundary, const u32 light_group) {
    DDON_STUB("cPrim::setModelCmn")
    /* stub */
}

__attribute__((weak)) void cPrim::drawModelCmn(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset) {
    DDON_STUB("cPrim::drawModelCmn")
    /* stub */
}

__attribute__((weak)) void cPrim::drawModelShadowCast(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, u32 shadow_group) {
    DDON_STUB("cPrim::drawModelShadowCast")
    /* stub */
}

__attribute__((weak)) s32 cPrim::draw2DModelCmn(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset, u32 depth, bool clear_z) {
    DDON_STUB("cPrim::draw2DModelCmn")
    return {};
}

__attribute__((weak)) void cPrim::applyTexCoordAttr(nPrim::VertexFormat* vv, const nPrim::Material& mat, const nPrim::Rect& rect) const {
    DDON_STUB("cPrim::applyTexCoordAttr")
    /* stub */
}

__attribute__((weak)) void cPrim::applyNormPolylineTexCoord(nPrim::VertexFormat* vtx, const nPrim::Material& mat, const nPrim::Vertex* i_vtx, u32 num, f32 texofs) const {
    DDON_STUB("cPrim::applyNormPolylineTexCoord")
    /* stub */
}

__attribute__((weak)) void cPrim::mergeTag(cPrimTagList::IndexTag* in_data, cPrimTagList::IndexTag* temp, s32 lt, s32 md, s32 rt) {
    DDON_STUB("cPrim::mergeTag")
    /* stub */
}

inline cPrim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrim::MyDTI cPrim::DTI("cPrim", &::cPrimObj::DTI, 784ul, 0u, 0u);

__attribute__((weak)) MtObject* cPrim::MyDTI::newInstance() const {
    DDON_STUB("cPrim::MyDTI::newInstance")
    return nullptr;
}

