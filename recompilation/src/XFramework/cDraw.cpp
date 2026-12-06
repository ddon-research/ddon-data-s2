// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "cDraw.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nDraw.h"
#include "nDrawBlendState.h"
#include "nDrawConstantTable.h"
#include "nDrawDepthStencilState.h"
#include "nDrawMaterial.h"
#include "nDrawQuery.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawShader.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "sMain.h"
#include "sOccluder.h"
#include "sRender.h"
#include "sScene.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nDraw {
extern const SO_HANDLE GLOBAL_CBUFFER_TABLE[6] = {
    3107172719,
    1834312050,
    2487669104,
    1121288563,
    3283497335,
    4178317688,
};
}

namespace nDraw {
extern const SO_HANDLE ALPHATEST_FUNCTION_TABLE[8] = {
    2951476277,
    154842168,
    1150649402,
    282342457,
    3502453814,
    1842766907,
    237450295,
    2230391859,
};
}

const MtDTI& cDraw::getDTI() const {
    return cDraw::DTI;
}

cDraw::cDraw() {
    DDON_STUB("cDraw::cDraw")
    /* stub */
}

void cDraw::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTagNum", &mTagNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxTag", &mMaxTag, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBranchNum", &mBranchNum, 1u, 0u);
}

MtUI* cDraw::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cDraw::scatterCommand(cDraw* subdraw, u32 num) {
    DDON_STUB("cDraw::scatterCommand")
    /* stub */
}

void cDraw::gatherCommand(cDraw* subdraw, u32 num) {
    // Approximate from the ELF
    if (num != 0) {
        u32 i = 0;
        cDraw* p0_3 = subdraw;
        CMD_BRANCH* * p1_10;
        u32 v1_12;
        for (;;) {
            u32 t0 = subdraw[i].mTagNum;
            memcpy(static_cast<void*>(&mTags[mTagNum]), static_cast<const void*>(subdraw[i].mTags), static_cast<size_t>(t0) * 16);
            mTagNum = t0 + mTagNum;
            if (subdraw[i].mBranchNum != 0) {
                p1_10 = &p0_3->mpBranches[0];
                v1_12 = subdraw[i].mBranchNum;
                for (;;) {
                    CMD_BRANCH* t1 = *p1_10;
                    u32 t2 = mMaxTag;
                    u32 t3 = t1->tag_num;
                    TAG* t4 = mTags;
                    mMaxTag = t2 - t3;
                    memcpy(static_cast<void*>(&t4[t2 - t3]), static_cast<const void*>(t1->tags), static_cast<size_t>(t3) * 16);
                    t1->tags = &t4[t2 - t3];
                    u32 t5 = mBranchNum;
                    mBranchNum = t5 + 1u;
                    mpBranches[t5] = t1;
                    if ((v1_12 - 1u) != 0) {
                        p1_10 += 1;
                        v1_12 += 0xFFFFFFFFu;
                    } else {
                        break;
                    }
                }
            }
            if (num != (i + 1u)) {
                i = i + 1u;
                p0_3 += 1;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cDraw::beginScene(nDraw::Scene* pscene, nDraw::DRAW_MODE mode, MT_CTSTR name) {
    DDON_STUB("cDraw::beginScene")
    /* stub */
}

void cDraw::endScene() {
    endBranch();
}

__attribute__((weak)) void cDraw::beginBranch(nDraw::DRAW_MODE drawmode, MT_CTSTR name) {
    DDON_STUB("cDraw::beginBranch")
    /* stub */
}

__attribute__((weak)) void cDraw::endBranch() {
    DDON_STUB("cDraw::endBranch")
    /* stub */
}

void cDraw::beginMaterial(nDraw::Material* pm) {
    // Approximate from the ELF
    u32 count = pm->setDrawState(this, static_cast<nDraw::PASS_TYPE>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 580)) & 31u));
    if (count != 0) {
        if (count > 1u) {
            mES = mES | 128u;
        } else {
            mES = mES | 32u;
        }
    } else {
        mES = mES | 64u;
    }
    mMaterialTagPt = mTagNum;
    mpMaterial = pm;
    mMaterialPass = count;
    mStateCuePt = 0;
}

__attribute__((weak)) void cDraw::endMaterial() {
    DDON_STUB("cDraw::endMaterial")
    /* stub */
}

void cDraw::beginCommandCache() {
    mES = mES | 256u;
    mCacheTag = mTagNum;
    mCachePt = 0;
    mContext.mstate.shader_faild = 0;
}

__attribute__((weak)) void cDraw::pushContext(bool allstates) {
    DDON_STUB("cDraw::pushContext")
    /* stub */
}

__attribute__((weak)) void cDraw::popContext(bool allstates) {
    DDON_STUB("cDraw::popContext")
    /* stub */
}

__attribute__((weak)) void cDraw::setDrawPass(nDraw::PASS_TYPE pass, bool force) {
    DDON_STUB("cDraw::setDrawPass")
    /* stub */
}

__attribute__((weak)) void cDraw::setRenderTarget(nDraw::RenderTargetView* ptarget, nDraw::DepthStencilView* pds, u32 rtflags, u32 offset) {
    DDON_STUB("cDraw::setRenderTarget")
    /* stub */
}

__attribute__((weak)) void cDraw::setRenderTargets(u32 num, nDraw::RenderTargetView* * ptargets, nDraw::DepthStencilView* pds, u32 rtflags, u32 offset) {
    DDON_STUB("cDraw::setRenderTargets")
    /* stub */
}

__attribute__((weak)) void cDraw::setViewport(const MtRect& viewport) {
    DDON_STUB("cDraw::setViewport")
    /* stub */
}

__attribute__((weak)) void cDraw::setViewports(u32 count, const MtRect* viewports) {
    DDON_STUB("cDraw::setViewports")
    /* stub */
}

__attribute__((weak)) void cDraw::setTransparency(f32 v) {
    DDON_STUB("cDraw::setTransparency")
    /* stub */
}

__attribute__((weak)) void cDraw::clear(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil) {
    DDON_STUB("cDraw::clear")
    /* stub */
}

__attribute__((weak)) void cDraw::clearOutside(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil) {
    DDON_STUB("cDraw::clearOutside")
    /* stub */
}

__attribute__((weak)) void cDraw::resolve(nDraw::Texture* ptarget, u32 resolve_flags, u32 subresource) {
    u32 t1;
    const u8* t2 = reinterpret_cast<const u8*>(ptarget);
    // workaround
    memcpy(&t1, &t2[0x2a], sizeof(t1));
    MtRect r(0, 0, static_cast<u16>(t1), (t1 >> 16) & 0x3fff);
    resolve(r, MtPoint(0, 0), ptarget, resolve_flags, subresource);
}

__attribute__((weak)) void cDraw::resolve(const MtRect& src, const MtPoint& dest, nDraw::Texture* ptarget, u32 resolve_flags, u32 subresource) {
    DDON_STUB("cDraw::resolve")
    /* stub */
}

__attribute__((weak)) void cDraw::beginQuery(nDraw::Query* pquery) {
    reinterpret_cast<nDraw::Resource*>(pquery)->mRefFrame =
        nDraw::Resource::mRenderFrame + nDraw::Resource::mProtectFrame;
    
    u8* t1 = mpBuffer;
    if (t1 + sizeof(CMD_QUERY) > mpBufferEnd) {
        mpBuffer = t1 = static_cast<u8*>(sRender::mpInstance->sRender::allocDrawBuffer(4096u));
        mpBufferEnd = t1 ? t1 + 4096u : t1;
    }
    mpBuffer = t1 + sizeof(CMD_QUERY);
    CMD_QUERY* pq = reinterpret_cast<CMD_QUERY*>(t1);
    pq->type = CMD::T_QUERY;
    pq->mode = CMD_QUERY::MODE_BEGIN;
    pq->pquery = pquery;
    
    TAG* t2 = &mTags[mTagNum++];
    t2->pass = mContext.pass;
    t2->pri = mContext.priority + mContext.pri_ofs;
    t2->pcmd = pq;
}

__attribute__((weak)) void cDraw::endQuery(nDraw::Query* pquery) {
    DDON_STUB("cDraw::endQuery")
    /* stub */
}

__attribute__((weak)) u32 cDraw::beginDraw() {
    if ((mES & ES_MATERIAL_CANCEL) == 0) {
        const nDraw::TECHNIQUE* ptech = static_cast<const nDraw::TECHNIQUE*>(mDefaultStates[mContext.technique & 0xfff].pvalue);
        if (setupDraw(ptech, (mContext.techpass == 0xff) ? 0u : mContext.techpass)) {
            mES |= ES_DRAW;
        } else {
            mES |= ES_DRAW_CANCEL;
        }
        mDrawTagPt = mTagNum;
    }
    return 0;
}

__attribute__((weak)) void cDraw::endDraw() {
    DDON_STUB("cDraw::endDraw")
    /* stub */
}

__attribute__((weak)) void cDraw::draw(u32 vertex_count, u32 start_vertex_location) {
    DDON_STUB("cDraw::draw")
    /* stub */
}

__attribute__((weak)) void cDraw::drawIndexed(u32 index_count, u32 start_index_location, u32 index_base) {
    DDON_STUB("cDraw::drawIndexed")
    /* stub */
}

__attribute__((weak)) void cDraw::drawInstanced(u32 vertex_count_per_instance, u32 instance_count, u32 start_vertex_location, u32 instance_start_location) {
    DDON_STUB("cDraw::drawInstanced")
    /* stub */
}

__attribute__((weak)) void cDraw::drawIndexedInstanced(u32 index_count_per_instance, u32 instance_count, u32 start_index_location, u32 index_base, u32 instance_start_location) {
    DDON_STUB("cDraw::drawIndexedInstanced")
    /* stub */
}

__attribute__((weak)) void* cDraw::drawUP(u32 vertex_count, u32 stride) {
    DDON_STUB("cDraw::drawUP")
    return nullptr;
}

__attribute__((weak)) void* cDraw::drawIndexedUP(u32 index_base, u32 vertex_count, u32 index_count, u32 stride, u16* * ppibuf) {
    DDON_STUB("cDraw::drawIndexedUP")
    return nullptr;
}

__attribute__((weak)) s32 cDraw::intersectAABB(const MtAABB& a) {
    DDON_STUB("cDraw::intersectAABB")
    return {};
}

__attribute__((weak)) s32 cDraw::intersectAABB(const MtAABB& a, s32 cullmask) {
    DDON_STUB("cDraw::intersectAABB")
    return {};
}

__attribute__((weak)) s32 cDraw::intersectOBB(const MtOBB& obb) {
    DDON_STUB("cDraw::intersectOBB")
    return {};
}

__attribute__((weak)) s32 cDraw::intersectOBB(const MtOBB& obb, s32 cullmask) {
    DDON_STUB("cDraw::intersectOBB")
    return {};
}

__attribute__((weak)) s32 cDraw::intersectSphere(const MtSphere& a) {
    DDON_STUB("cDraw::intersectSphere")
    return {};
}

__attribute__((weak)) s32 cDraw::intersectSphere(const MtSphere& a, s32 cullmask) {
    DDON_STUB("cDraw::intersectSphere")
    return {};
}

__attribute__((weak)) bool cDraw::cullingAABB(const MtAABB& a) {
    DDON_STUB("cDraw::cullingAABB")
    return {};
}

__attribute__((weak)) bool cDraw::cullingOBB(const MtOBB& obb) {
    DDON_STUB("cDraw::cullingOBB")
    return {};
}

__attribute__((weak)) bool cDraw::cullingSphere(const MtSphere& a) {
    DDON_STUB("cDraw::cullingSphere")
    return {};
}

__attribute__((weak)) void cDraw::setupOcclusion(const MtMatrix& view_projection, const MtMatrix& view_projection_inverse) {
    DDON_STUB("cDraw::setupOcclusion")
    /* stub */
}

__attribute__((weak)) void cDraw::setupScene(const MtMatrix& view, const MtMatrix& projection, const MtRect& viewport, f32 target_dist) {
    DDON_STUB("cDraw::setupScene")
    /* stub */
}

__attribute__((weak)) const MtMatrix& cDraw::getViewProjMat() {
    DDON_STUB("cDraw::getViewProjMat")
    __builtin_unreachable();
}

__attribute__((weak)) const MtMatrix& cDraw::getViewProjInveseMat() {
    DDON_STUB("cDraw::getViewProjInveseMat")
    __builtin_unreachable();
}

__attribute__((weak)) const MtMatrix& cDraw::getViewMat() {
    DDON_STUB("cDraw::getViewMat")
    __builtin_unreachable();
}

__attribute__((weak)) const MtMatrix& cDraw::getProjMat() {
    DDON_STUB("cDraw::getProjMat")
    __builtin_unreachable();
}

__attribute__((weak)) const MtMatrix& cDraw::getViewInverseMat() {
    DDON_STUB("cDraw::getViewInverseMat")
    __builtin_unreachable();
}

__attribute__((weak)) const MtMatrix& cDraw::getProjInverseMat() {
    DDON_STUB("cDraw::getProjInverseMat")
    __builtin_unreachable();
}

__attribute__((weak)) const MtFloat3& cDraw::getCameraPos() {
    DDON_STUB("cDraw::getCameraPos")
    __builtin_unreachable();
}

__attribute__((weak)) const MtFloat3& cDraw::getCameraDir() {
    DDON_STUB("cDraw::getCameraDir")
    __builtin_unreachable();
}

__attribute__((weak)) f32 cDraw::getCameraNearClip() {
    DDON_STUB("cDraw::getCameraNearClip")
    return {};
}

__attribute__((weak)) f32 cDraw::getCameraTargetDist() {
    DDON_STUB("cDraw::getCameraTargetDist")
    return {};
}

__attribute__((weak)) const MtVector4* cDraw::getViewFrustum() {
    DDON_STUB("cDraw::getViewFrustum")
    return nullptr;
}

__attribute__((weak)) MtVector4 cDraw::getSVPosition(const MtVector3& world_pos) {
    DDON_STUB("cDraw::getSVPosition")
    __builtin_unreachable();
}

__attribute__((weak)) void cDraw::duplicateCommandForBackFace() {
    DDON_STUB("cDraw::duplicateCommandForBackFace")
    /* stub */
}

__attribute__((weak)) void cDraw::beginCommand(cDraw::TAG* tags, u32 max_tag) {
    DDON_STUB("cDraw::beginCommand")
    /* stub */
}

__attribute__((weak)) u32 cDraw::endCommand() {
    DDON_STUB("cDraw::endCommand")
    return {};
}

__attribute__((weak)) bool cDraw::setupDraw(const nDraw::TECHNIQUE* ptech, u32 tech_pass) {
    DDON_STUB("cDraw::setupDraw")
    return {};
}

__attribute__((weak)) cDraw::TAG* cDraw::sortCommand(cDraw::TAG* tag, s32 n, cDraw::TAG* work) {
    DDON_STUB("cDraw::sortCommand")
    return nullptr;
}

void cDraw::nextBuffer(size_t size) {
    // Approximate from the ELF
    void* t0 = (sRender::mpInstance)->sRender::allocDrawBuffer(static_cast<u32>((size + 4095ul) & 0xFFFFF000ul));
    if ((mpBuffer = static_cast<u8*>(t0)) != nullptr) {
        mpBufferEnd = &mpBuffer[(size + 4095ul) & 0xFFFFFFFFFFFFF000ul];
    } else {
        mpBufferEnd = nullptr;
    }
}

void cDraw::sortJob(cDraw::SORT_WORK* pwk) {
    TAG* pres = sortCommand(pwk->tags, static_cast<s32>(pwk->tag_num), pwk->dtags);
    if (pwk->dtags == pres) {
        return;
    }
    memcpy(static_cast<void*>(pwk->dtags), static_cast<const void*>(pres), static_cast<size_t>(pwk->tag_num) * 16);
}

__attribute__((weak)) void cDraw::margeJob(cDraw::MARGE_WORK* pwk) {
    DDON_STUB("cDraw::margeJob")
    /* stub */
}

inline cDraw::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDraw::MyDTI cDraw::DTI("cDraw", &::MtObject::DTI, 0x92E30ul, 0u, 0u);

__attribute__((weak)) MtObject* cDraw::MyDTI::newInstance() const {
    DDON_STUB("cDraw::MyDTI::newInstance")
    return nullptr;
}

