// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "cDraw.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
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

void cDraw::beginBranch(nDraw::DRAW_MODE drawmode, MT_CTSTR name) {
    BRANCH_STATE* pbs = &mBranchStack[mStackPt];
    pbs->name = name;
    pbs->tag_pt = mTagNum;
    memcpy(&mContextStack[mStackPt], &mContext, offsetof(CONTEXT, states) + mObjectNum * sizeof(nDraw::SHADER_STATE));
    mStackPt++;
    mContext.drawmode = drawmode;
    mContext.pzdepthstencil = nullptr;
    mContext.pztarget = nullptr;
    mContext.pscene = nullptr;
}

void cDraw::endBranch() {
    mStackPt--;
    memcpy(&mContext, &mContextStack[mStackPt], offsetof(CONTEXT, states) + mObjectNum * sizeof(nDraw::SHADER_STATE));
    
    BRANCH_STATE* pbs = &mBranchStack[mStackPt];
    u32 tag_num = mTagNum - pbs->tag_pt;
    mMaxTag -= tag_num;
    TAG* pbtags = &mTags[mMaxTag];
    memcpy(pbtags, &mTags[pbs->tag_pt], tag_num * sizeof(TAG));
    mTagNum = pbs->tag_pt;
    
    u8* t1 = mpBuffer;
    if (t1 + sizeof(CMD_BRANCH) > mpBufferEnd) {
        mpBuffer = t1 = static_cast<u8*>(sRender::mpInstance->sRender::allocDrawBuffer(4096u));
        mpBufferEnd = t1 ? t1 + 4096u : t1;
    }
    mpBuffer = t1 + sizeof(CMD_BRANCH);
    CMD_BRANCH* pcmd = reinterpret_cast<CMD_BRANCH*>(t1);
    pcmd->type = CMD::T_BRANCH;
    pcmd->name = pbs->name;
    pcmd->tags = pbtags;
    pcmd->tag_num = tag_num;
    pcmd->statept = mStateCuePt;
    pcmd->cache_no = mCachePt++;
    
    TAG* t2 = &mTags[mTagNum++];
    t2->pass = mContext.pass;
    t2->pri = mContext.priority + mContext.pri_ofs;
    t2->pcmd = pcmd;
    mpBranches[mBranchNum++] = pcmd;
}

void cDraw::beginMaterial(nDraw::Material* pm) {
    u32 count = pm->setDrawState(this, static_cast<nDraw::PASS_TYPE>(mContext.override_pass));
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

void cDraw::setViewports(u32 count, const MtRect* viewports) {
    if (count == 0) {
        return;
    }
    if (viewports[0].operator!=(mContext.tstate.viewport.r[0]) || viewports[1].operator!=(mContext.tstate.viewport.r[1])
        || viewports[2].operator!=(mContext.tstate.viewport.r[2]) || viewports[3].operator!=(mContext.tstate.viewport.r[3])) {
        for (u32 i = 0; i < count; i++) {
            mContext.tstate.viewport.r[i] = viewports[i];
        }
        mContext.tstate.viewport.count = count;
        mContext.tstate.modified = 1;
    }
}

void cDraw::setTransparency(f32 v) {
    if (mContext.transparency != v) {
        mContext.transparency = v;
        nDraw::ConstantTable* pct = duplicateConstantBuffer(0xf90c0178u);
        reinterpret_cast<f32*>(pct->mBuffer)[4] = v;
    }
}

__attribute__((weak)) void cDraw::clear(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil) {
    DDON_STUB("cDraw::clear")
    /* stub */
}

__attribute__((weak)) void cDraw::clearOutside(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil) {
    DDON_STUB("cDraw::clearOutside")
    /* stub */
}

void cDraw::resolve(nDraw::Texture* ptarget, u32 resolve_flags, u32 subresource) {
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

void cDraw::beginQuery(nDraw::Query* pquery) {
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

void cDraw::endQuery(nDraw::Query* pquery) {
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
    pq->mode = CMD_QUERY::MODE_END;
    pq->pquery = pquery;
    
    TAG* t2 = &mTags[mTagNum++];
    t2->pass = mContext.pass;
    t2->pri = mContext.priority + mContext.pri_ofs;
    t2->pcmd = pq;
}

u32 cDraw::beginDraw() {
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

s32 cDraw::intersectAABB(const MtAABB& a) {
    const MtVector3 c = a.getCenter();
    const MtVector3 d = a.getExtent();
    const MtVector4 m(c, 1.0f);
    const MtVector4* frustum = getViewFrustum();
    s32 ret = 0;
    for (u32 i = 0; i < 6; i++) {
        const f32 NP = frustum[i].abs().innerProduct(d);
        const f32 MP = frustum[i].innerProduct(m);
        if (MP + NP < 0.0f) {
            return -1;
        }
        if (MP - NP > 0.0f) {
            ret |= 1 << i;
        }
    }
    return ret;
}

s32 cDraw::intersectAABB(const MtAABB& a, s32 cullmask) {
    const MtVector3 c = a.getCenter();
    const MtVector3 d = a.getExtent();
    const MtVector4 m(c, 1.0f);
    const MtVector4* frustum = getViewFrustum();
    s32 ret = cullmask;
    for (u32 i = 0; i < 6; i++) {
        if (cullmask & (1 << i)) {
            continue;
        }
        const f32 NP = frustum[i].abs().innerProduct(d);
        const f32 MP = frustum[i].innerProduct(m);
        if (MP + NP < 0.0f) {
            return -1;
        }
        if (MP - NP > 0.0f) {
            ret |= 1 << i;
        }
    }
    return ret;
}

s32 cDraw::intersectOBB(const MtOBB& obb) {
    const MtMatrix inv_mat = obb.coord.transpose();
    const MtVector3 d = obb.extent;
    const MtVector4* frustum = getViewFrustum();
    u32 ret = 0;
    for (u32 i = 0; i < 6; i++) {
        const MtVector4 plane = frustum[i].transform(inv_mat) * MtVector3(frustum[i]).length();
        const f32 NP = plane.abs().innerProduct(d);
        const f32 MP = plane.innerProduct(MtVector4::Identity);
        if (MP + NP < 0.0f) {
            return -1;
        }
        if (MP - NP > 0.0f) {
            ret |= 1 << i;
        }
    }
    return ret;
}

s32 cDraw::intersectOBB(const MtOBB& obb, s32 cullmask) {
    const MtMatrix inv_mat = obb.coord.transpose();
    const MtVector3 d = obb.extent;
    const MtVector4* frustum = getViewFrustum();
    s32 ret = cullmask;
    for (u32 i = 0; i < 6; i++) {
        if (cullmask & (1 << i)) {
            continue;
        }
        const MtVector4 plane = frustum[i].transform(inv_mat) * MtVector3(frustum[i]).length();
        const f32 NP = plane.abs().innerProduct(d);
        const f32 MP = plane.innerProduct(MtVector4::Identity);
        if (MP + NP < 0.0f) {
            return -1;
        }
        if (MP - NP > 0.0f) {
            ret |= 1 << i;
        }
    }
    return ret;
}

s32 cDraw::intersectSphere(const MtSphere& a) {
    s32 ret = 0;
    const MtVector4* frustum = getViewFrustum();
    MtVector4 v(a.pos, 1.0f);
    for (u32 i = 0; i < 6; i++) {
        f32 dist = v.x * frustum[i].x + v.y * frustum[i].y + v.z * frustum[i].z + v.w * frustum[i].w;
        if (dist < -a.r) {
            return -1;
        }
        if (dist >= a.r) {
            ret |= 1 << i;
        }
    }
    return ret;
}

s32 cDraw::intersectSphere(const MtSphere& a, s32 cullmask) {
    s32 ret = cullmask;
    const MtVector4* frustum = getViewFrustum();
    MtVector4 v(a.pos, 1.0f);
    for (u32 i = 0; i < 6; i++) {
        if ((cullmask & (1 << i)) == 0) {
            f32 dist = v.x * frustum[i].x + v.y * frustum[i].y + v.z * frustum[i].z + v.w * frustum[i].w;
            if (dist < -a.r) {
                return -1;
            }
            if (dist >= a.r) {
                ret |= 1 << i;
            }
        }
    }
    return ret;
}

bool cDraw::cullingAABB(const MtAABB& a) {
    return sOccluder::getInstance()->isUseOccluder() && sOccluder::getInstance()->isInvisible(a, mContext.mstate.occ_no);
}

bool cDraw::cullingOBB(const MtOBB& obb) {
    return sOccluder::getInstance()->isUseOccluder() && sOccluder::getInstance()->isInvisible(obb, mContext.mstate.occ_no);
}

bool cDraw::cullingSphere(const MtSphere& a) {
    return sOccluder::mpInstance->isUseOccluder() && sOccluder::mpInstance->isInvisible(a, mContext.mstate.occ_no);
}

void cDraw::setupOcclusion(const MtMatrix& view_projection, const MtMatrix& view_projection_inverse) {
    if ((mContext.drawmode & (sOccluder::mpInstance)->mDrawMode) != 0) {
        mContext.mstate.occ_no = (sOccluder::mpInstance)->sOccluder::update(view_projection, view_projection_inverse);
    } else {
        mContext.mstate.occ_no = 0;
    }
}

__attribute__((weak)) void cDraw::setupScene(const MtMatrix& view, const MtMatrix& projection, const MtRect& viewport, f32 target_dist) {
    DDON_STUB("cDraw::setupScene")
    /* stub */
}

const MtMatrix& cDraw::getViewProjMat() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtMatrix*>(pct);
}

const MtMatrix& cDraw::getViewProjInveseMat() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtMatrix*>(&pct->mBuffer[92]);
}

const MtMatrix& cDraw::getViewMat() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtMatrix*>(&pct->mBuffer[28]);
}

const MtMatrix& cDraw::getProjMat() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtMatrix*>(&pct->mBuffer[60]);
}

const MtMatrix& cDraw::getViewInverseMat() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtMatrix*>(&pct->mBuffer[44]);
}

const MtMatrix& cDraw::getProjInverseMat() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtMatrix*>(&pct->mBuffer[76]);
}

const MtFloat3& cDraw::getCameraPos() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtFloat3*>(&pct->mBuffer[16]);
}

const MtFloat3& cDraw::getCameraDir() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtFloat3*>(&pct->mBuffer[20]);
}

f32 cDraw::getCameraNearClip() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const f32*>(&pct->mBuffer[19]);
}

f32 cDraw::getCameraTargetDist() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const f32*>(&pct->mBuffer[23]);
}

const MtVector4* cDraw::getViewFrustum() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[370].ivalue & ~static_cast<uintptr>(15));
    return reinterpret_cast<const MtVector4*>(pct);
}

MtVector4 cDraw::getSVPosition(const MtVector3& world_pos) {
    MtVector4 v = world_pos.transform(getViewProjMat());
    if (v.w < 1.1920929e-07f) {
        v.w = 1.1920929e-07f;
    }
    f32 iw = 1.0f / v.w;
    MtVector4 d;
    d.x = v.x * iw;
    d.y = v.y * iw;
    d.z = v.z * iw;
    d.w = v.w;
        d.x = (d.x + 1.0f) * getViewport().w() * 0.5f;
    d.y = (1.0f - d.y) * getViewport().h() * 0.5f;
    return d;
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
    size = (size + 4095) & ~static_cast<size_t>(4095);
    mpBuffer = static_cast<u8*>(sRender::mpInstance->allocDrawBuffer(size));
    if (mpBuffer != nullptr) {
        mpBufferEnd = mpBuffer + size;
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

void cDraw::margeJob(cDraw::MARGE_WORK* pwk) {
    TAG* ptag[8];
    u32 tagnum[8];
    u32 tagpt[8];
    const u32 snum = pwk->sort_num;
    u32 num = 0;
    for (u32 i = 0; i < snum; i++) {
        ptag[i] = pwk->sorts[i].dtags;
        tagnum[i] = pwk->sorts[i].tag_num;
        tagpt[i] = 0;
        num += tagnum[i];
    }
    TAG* pdst = pwk->dtags;
    for (u32 i = 0; i < num; i++) {
        u32 k = 0;
        u32 cmdmin = 0xffffffff;
        for (u32 j = 0; j < snum; j++) {
            if (tagpt[j] < tagnum[j]) {
                const u32 cmdpri = ptag[j][tagpt[j]].cmdpri;
                if (cmdmin > cmdpri) {
                    cmdmin = cmdpri;
                    k = j;
                }
            }
        }
        *pdst++ = ptag[k][tagpt[k]++];
    }
}

inline cDraw::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDraw::MyDTI cDraw::DTI("cDraw", &::MtObject::DTI, 0x92E30ul, 0u, 0u);

MtObject* cDraw::MyDTI::newInstance() const {
    return new (16u) cDraw;
}

