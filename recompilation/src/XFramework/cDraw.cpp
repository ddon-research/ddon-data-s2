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

inline cDraw::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDraw::MyDTI cDraw::DTI("cDraw", &::MtObject::DTI, 0x92E30ul, 0u, 0u);

MtObject* cDraw::MyDTI::newInstance() const {
    return new (16u) cDraw;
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

__attribute__((weak)) void cDraw::pushContext(bool allstates) {
    DDON_STUB("cDraw::pushContext")
    /* stub */
}

__attribute__((weak)) bool cDraw::setupDraw(const nDraw::TECHNIQUE* ptech, u32 tech_pass) {
    DDON_STUB("cDraw::setupDraw")
    return {};
}

__attribute__((weak)) void cDraw::popContext(bool allstates) {
    DDON_STUB("cDraw::popContext")
    /* stub */
}

void cDraw::beginCommandCache() {
    mES = mES | 256u;
    mCacheTag = mTagNum;
    mCachePt = 0;
    mContext.mstate.shader_faild = 0;
}

void cDraw::beginCommand(cDraw::TAG* tags, u32 max_tag) {
    mDefaultStates = sShader2::getInstance()->getDefaultStates();
    mpObjects = sShader2::getInstance()->getObjects();
    mObjectNum = sShader2::getInstance()->getObjectNum();
    mObjectInfos = sShader2::getInstance()->getObjectInfos();
    mpVBufferTop = static_cast<u8*>(sRender::getInstance()->getVertexBufferTop());
    mpIBufferTop = static_cast<u16*>(sRender::getInstance()->getIndexBufferTop());
    mStackPt = 0;
    mBranchNum = 0;
    memset(&mGStateUP, 0, sizeof(mGStateUP));
    mpBuffer = nullptr;
    mpBufferEnd = nullptr;
    mpVBuffer = nullptr;
    mpVBufferEnd = nullptr;
    mpIBuffer = nullptr;
    mpIBufferEnd = nullptr;
    mTags = nullptr;
    mTagNum = 0;
    mMaxTag = 0;
    mTempTags = nullptr;
    mJobThreadIndex = 0;
    mES = 0;
    mGStateUP.pvbuf[0] = sRender::getInstance()->getVertexBuffer();
    mGStateUP.pibuf = sRender::getInstance()->getIndexBuffer();
    mVertexStartUP = 0;
    mpGStateUP = nullptr;
    mTotalTagNum = 0;
    mTagSize = max_tag / 2;
    mMaxTag = mTagSize;
    mTags = tags;
    mTagNum = 0;
    mTempTags = &mTags[mTagSize];
    memset(&mContext, 0, offsetof(CONTEXT, states));
    memcpy(mContext.states, mDefaultStates, mObjectNum * sizeof(nDraw::SHADER_STATE));
    mContext.override_pass = nDraw::MAX_PASS;
    mContext.transparency = 1.0f;
    mContext.pass = nDraw::PASS_SOLID;
    mContext.priority = 0;
    mContext.view = nDraw::VIEW_0;
    mContext.techpass = 0;
    mContext.drawmode = nDraw::MODE_DEFAULT;
    mContext.drawmask_and = 0;
    mContext.drawmask_equal = 0;
    mContext.dstate.blendfactor = MtColor::White;
    mContext.dstate.stencilref = 0;
    mContext.dstate.clockwise = 0;
    mContext.dstate.scull = 0;
    mContext.dstate.dbtest = 0;
    mContext.dstate.pbstate = nullptr;
    mContext.dstate.pdstate = nullptr;
    mContext.dstate.prstate = nullptr;
    mContext.mstate.occ_no = 0;
    mContext.mstate.occ_autoupdate = 1;
    mContext.mstate.auto_zpass = 1;
    mContext.mstate.disable_gbuffer = 0;
    mContext.mstate.disable_stretch = 0;
    mContext.mstate.limit_detect = 0;
    mContext.mstate.shader_faild = 0;
    mContext.dstate.modified = 1;
    mContext.gstate.modified = 1;
    mContext.tstate.modified = 1;
    mContext.sstate.modified = 1;
    mContext.sstate.modifiedcrc = 1;
    mContext.limit_enable = false;
}

void cDraw::scatterCommand(cDraw* subdraw, u32 num) {
    u32 max_tag = mMaxTag / num;
    for (u32 i = 0; i < num; i++) {
        subdraw[i].mDefaultStates = sShader2::getInstance()->getDefaultStates();
        subdraw[i].mpObjects = sShader2::getInstance()->getObjects();
        subdraw[i].mObjectNum = sShader2::getInstance()->getObjectNum();
        subdraw[i].mObjectInfos = sShader2::getInstance()->getObjectInfos();
        subdraw[i].mpVBufferTop = static_cast<u8*>(sRender::getInstance()->getVertexBufferTop());
        subdraw[i].mpIBufferTop = static_cast<u16*>(sRender::getInstance()->getIndexBufferTop());
        subdraw[i].mStackPt = 0;
        subdraw[i].mBranchNum = 0;
        memset(&subdraw[i].mGStateUP, 0, sizeof(subdraw[i].mGStateUP));
        subdraw[i].mpBuffer = nullptr;
        subdraw[i].mpBufferEnd = nullptr;
        subdraw[i].mpVBuffer = nullptr;
        subdraw[i].mpVBufferEnd = nullptr;
        subdraw[i].mpIBuffer = nullptr;
        subdraw[i].mpIBufferEnd = nullptr;
        subdraw[i].mTags = nullptr;
        subdraw[i].mTagNum = 0;
        subdraw[i].mMaxTag = 0;
        subdraw[i].mTagSize = 0;
        subdraw[i].mTempTags = nullptr;
        subdraw[i].mJobThreadIndex = 0;
        subdraw[i].mES = 0;
        subdraw[i].mGStateUP.pvbuf[0] = sRender::getInstance()->getVertexBuffer();
        subdraw[i].mGStateUP.pibuf = sRender::getInstance()->getIndexBuffer();
        subdraw[i].mVertexStartUP = 0;
        subdraw[i].mpGStateUP = nullptr;
        subdraw[i].mTotalTagNum = 0;
        subdraw[i].mTags = mTempTags + max_tag * i;
        subdraw[i].mTagNum = 0;
        subdraw[i].mTagSize = max_tag;
        subdraw[i].mMaxTag = max_tag;
        subdraw[i].mJobThreadIndex = i;
        memcpy(&subdraw[i].mContext, &mContext, offsetof(CONTEXT, states) + sizeof(nDraw::SHADER_STATE) * mObjectNum);
    }
}

void cDraw::gatherCommand(cDraw* subdraw, u32 num) {
    for (u32 i = 0; i < num; i++) {
        u32 tag_num = subdraw[i].mTagNum;
        memcpy(&mTags[mTagNum], subdraw[i].mTags, tag_num * sizeof(TAG));
        mTagNum += tag_num;
        u32 branch_num = subdraw[i].mBranchNum;
        for (u32 j = 0; j < branch_num; j++) {
            CMD_BRANCH* pbranch = subdraw[i].mpBranches[j];
            TAG* pbtags = &mTags[mMaxTag - pbranch->tag_num];
            mMaxTag -= pbranch->tag_num;
            memcpy(pbtags, pbranch->tags, pbranch->tag_num * sizeof(TAG));
            pbranch->tags = pbtags;
            mpBranches[mBranchNum++] = pbranch;
        }
    }
}

__attribute__((weak)) void cDraw::beginScene(nDraw::Scene* pscene, nDraw::DRAW_MODE mode, MT_CTSTR name) {
    DDON_STUB("cDraw::beginScene")
    /* stub */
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

void cDraw::setViewport(const MtRect& viewport) {
    if (viewport != mContext.tstate.viewport.r[0]) {
        mContext.tstate.viewport.r[0] = viewport;
        mContext.tstate.viewport.count = 1;
        for (u32 i = 1; i < VIEWPORT::MAX_COUNT; i++) {
            mContext.tstate.viewport.r[i] = MtRect::Zero;
        }
        mContext.tstate.rviewport = viewport;
        mContext.tstate.rviewport.l /= 2;
        mContext.tstate.rviewport.t /= 2;
        mContext.tstate.rviewport.r /= 2;
        mContext.tstate.rviewport.b /= 2;
        mContext.tstate.modified = 1;
        if (mContext.tstate.target_width != 0 && mContext.tstate.target_height != 0) {
            MtSize sz(mContext.tstate.target_width, mContext.tstate.target_height);
            const MtRect vp = (mContext.tstate.rtflags & 0x20u) ? mContext.tstate.rviewport : mContext.tstate.viewport.r[0];
            nDraw::ConstantTable* pct = duplicateConstantBuffer(0x9446d170u);
            if (pct != nullptr) {
                f32 sx = static_cast<f32>(vp.r - vp.l) / static_cast<f32>(sz.w) * 0.5f;
                f32 sy = static_cast<f32>(vp.b - vp.t) / static_cast<f32>(sz.h) * 0.5f;
                f32 ox = (static_cast<f32>(vp.l) / static_cast<f32>(sz.w)) / sx;
                f32 oy = (static_cast<f32>(vp.t) / static_cast<f32>(sz.h)) / sy;
                pct->setVectorF(0x400u, MtFloat4(1.0f + ox, -(1.0f + oy), 0.0f, 0.0f));
                pct->setVectorF(0x2400u, MtFloat4(sx, -sy, 0.0f, 0.0f));
                pct->setVectorF(0x8400u, MtFloat4(1.0f / static_cast<f32>(viewport.r - viewport.l), 1.0f / static_cast<f32>(viewport.b - viewport.t), 0.0f, 0.0f));
            }
        }
    }
}

void cDraw::setDrawPass(nDraw::PASS_TYPE pass, bool force) {
    if (!force && mContext.pass == pass) {
        return;
    }
    mContext.pass = pass;
    if (mContext.pscene == nullptr) {
        return;
    }
    nDraw::RenderTargetView* ptargets[4];
    u32 target_num = 0;
    for (u32 i = 0; i < 4; ++i) {
        ptargets[i] = mContext.pscene->getRenderTargetView(pass, i);
        if (ptargets[i] == nullptr) {
            break;
        }
        ++target_num;
    }
    nDraw::DepthStencilView* pds = mContext.pscene->getDepthStencilView(pass);
    if (target_num == 0 && pds == nullptr) {
        return;
    }
    u32 rt_flags = 0;
    u32 offset;
    u32 attr = mContext.pscene->getAttributes();
    if ((attr & 0x10000) != 0 && (pass == nDraw::PASS_SOLID || pass == nDraw::PASS_ALPHA_MASK)) {
        rt_flags |= 0x40;
    }
    if ((attr & 2) != 0 && (pass == nDraw::PASS_SOLID || pass == nDraw::PASS_ALPHA_MASK)) {
        rt_flags |= 1;
    }
    if ((attr & 0x2000) != 0 && (attr & 0x4000) != 0 && (pass == nDraw::PASS_GBUFFER_TRANS || pass == nDraw::PASS_LIGHTING_TRANS)) {
        if (mContext.pscene->getDeferredLightingTransparentType() != nDraw::DL_TRANSPARENT_SIZE_FULL_LAYER_1) {
            rt_flags |= 0x20;
        }
    }
    if (mContext.pscene->isUseReduction() && pass == nDraw::PASS_EFFECT) {
        rt_flags |= 0x20;
    }
    if (target_num <= 1) {
        setRenderTarget(ptargets[0], pds, rt_flags, offset);
    } else {
        setRenderTargets(target_num, ptargets, pds, rt_flags, offset);
    }
}

__attribute__((weak)) void cDraw::clear(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil) {
    DDON_STUB("cDraw::clear")
    /* stub */
}

__attribute__((weak)) void cDraw::resolve(const MtRect& src, const MtPoint& dest, nDraw::Texture* ptarget, u32 resolve_flags, u32 subresource) {
    DDON_STUB("cDraw::resolve")
    /* stub */
}

__attribute__((weak)) void cDraw::setRenderTarget(nDraw::RenderTargetView* ptarget, nDraw::DepthStencilView* pds, u32 rtflags, u32 offset) {
    DDON_STUB("cDraw::setRenderTarget")
    /* stub */
}

void cDraw::endScene() {
    endBranch();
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

__attribute__((weak)) cDraw::TAG* cDraw::sortCommand(cDraw::TAG* tag, s32 n, cDraw::TAG* work) {
    DDON_STUB("cDraw::sortCommand")
    return nullptr;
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

__attribute__((weak)) u32 cDraw::endCommand() {
    DDON_STUB("cDraw::endCommand")
    return {};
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

void cDraw::duplicateCommandForBackFace() {
    if (mContext.pbf_ztstate == nullptr) {
        TARGET_STATE* pts = static_cast<TARGET_STATE*>(allocBuf(sizeof(TARGET_STATE)));
        memcpy(pts, &mContext.tstate, sizeof(TARGET_STATE));
        pts->num = 1;
        pts->ptargets[0] = mContext.pscene->getRenderTargetView(nDraw::PASS_BACKFACE_ZPASS, 0);
        pts->pdepthstencil = mContext.pscene->getDepthStencilView(nDraw::PASS_BACKFACE_ZPASS);
        mContext.pbf_ztstate = pts;
    }
    if (mContext.pbf_zdstate == nullptr) {
        DRAW_STATE* pds = static_cast<DRAW_STATE*>(allocBuf(sizeof(DRAW_STATE)));
        *pds = mContext.dstate;
        pds->pbstate = static_cast<nDraw::BlendState*>(mContext.states[408].pvalue);
        pds->clockwise = !pds->clockwise;
        mContext.pbf_zdstate = pds;
    }
    if (mContext.pbf_zsstate == nullptr) {
        u32 atest_ref = mContext.sstate.atest_ref;
        u32 atest_func = mContext.sstate.atest_func;
        u32 atc_enable = mContext.sstate.atc;
        f32 aref = atest_ref * (1.0f / 255.0f);
        f32 atcs = 1.1f / (1.0f - aref);
        if (atc_enable) {
            setFunction(0x84f11433u, 0x49cbc43du);
        } else {
            setFunction(0x84f11433u, ::nDraw::ALPHATEST_FUNCTION_TABLE[atest_func]);
        }
        const nDraw::ConstantTable* ptbl = getConstantBuffer(0xf90c0178u);
        if (reinterpret_cast<const f32*>(ptbl)[0] != aref || reinterpret_cast<const f32*>(ptbl)[1] != 0.0f || reinterpret_cast<const f32*>(ptbl)[2] != 0.0f || reinterpret_cast<const f32*>(ptbl)[3] != atcs) {
            nDraw::ConstantTable* pct = newConstantBuffer(0xf90c0178u);
            if (pct != nullptr) {
                reinterpret_cast<f32*>(pct)[0] = aref;
                reinterpret_cast<f32*>(pct)[1] = 0.0f;
                reinterpret_cast<f32*>(pct)[2] = 0.0f;
                reinterpret_cast<f32*>(pct)[3] = atcs;
                reinterpret_cast<f32*>(pct)[4] = mContext.transparency;
            }
        }
        u32 encode_targets = 13;
        if (mContext.pbf_ztstate->ptargets[0] != nullptr) {
            encode_targets = ((mContext.pbf_ztstate->ptargets[0]->getMiscFlags() >> 20) & 15) | ((mContext.pbf_ztstate->ptargets[0]->getMiscFlags() >> 8) & 0xf0000);
        }
        const nDraw::SHADER* pshader = sShader2::getInstance()->requestShader(mContext.technique, mContext.techpass == 255 ? 0 : mContext.techpass, mContext.states, mContext.layouts, encode_targets, (mES & ES_COMMAND_CACHE) ? 0 : mContext.dmytechnique);
        if (pshader == nullptr) {
            mContext.mstate.shader_faild = 1;
            return;
        }
        u32 n = pshader->resource_num;
        u32 sssize = sizeof(SHADER_STATE) - sizeof(void*) + n * sizeof(void*);
        SHADER_STATE* pss = static_cast<SHADER_STATE*>(allocBuf(sssize));
        memcpy(pss, &mContext.sstate, sizeof(u64));
        pss->atest_func = atest_func;
        pss->atest_ref = atest_ref;
        pss->atest_rop = 0;
        pss->pshader = pshader;
        const SO_HANDLE* handles = pshader->resources;
        for (u32 i = 0; i < n; i++) {
            pss->resources[i] = mContext.states[handles[i] & 0xfff].pvalue;
        }
        mContext.pbf_zsstate = pss;
    }
    u32 ts = mDrawTagPt;
    u32 te = mTagNum;
    for (u32 i = ts; i < te; i++) {
        TAG* ptag = &mTags[i];
        CMD* pcmd = ptag->pcmd;
        CMD_DRAW_BASE* pdcmd = nullptr;
        switch (pcmd->type) {
        case CMD::T_DRAW:
            pdcmd = static_cast<CMD_DRAW*>(allocBuf(sizeof(CMD_DRAW)));
            memcpy(pdcmd, pcmd, sizeof(CMD_DRAW));
            break;
        case CMD::T_DRAW_INDEXED:
            pdcmd = static_cast<CMD_DRAW_INDEXED*>(allocBuf(sizeof(CMD_DRAW_INDEXED)));
            memcpy(pdcmd, pcmd, sizeof(CMD_DRAW_INDEXED));
            break;
        case CMD::T_DRAW_INSTANCED:
            pdcmd = static_cast<CMD_DRAW_INSTANCED*>(allocBuf(sizeof(CMD_DRAW_INSTANCED)));
            memcpy(pdcmd, pcmd, sizeof(CMD_DRAW_INSTANCED));
            break;
        case CMD::T_DRAW_INDEXED_INSTANCED:
            pdcmd = static_cast<CMD_DRAW_INDEXED_INSTANCED*>(allocBuf(sizeof(CMD_DRAW_INDEXED_INSTANCED)));
            memcpy(pdcmd, pcmd, sizeof(CMD_DRAW_INDEXED_INSTANCED));
            break;
        default:
            continue;
        }
        pdcmd->psstate = mContext.pbf_zsstate;
        pdcmd->ptstate = mContext.pbf_ztstate;
        pdcmd->pdstate = mContext.pbf_zdstate;
        TAG* pdtag = &mTags[mTagNum++];
        pdtag->pass = mContext.pass;
        pdtag->pri = mContext.priority + mContext.pri_ofs;
        pdtag->pcmd = pdcmd;
        pdtag->pass = nDraw::PASS_BACKFACE_ZPASS;
        pdtag->pri = ptag->pri;
    }
}

void cDraw::resolve(nDraw::Texture* ptarget, u32 resolve_flags, u32 subresource) {
    u32 t1;
    const u8* t2 = reinterpret_cast<const u8*>(ptarget);
    // workaround
    memcpy(&t1, &t2[0x2a], sizeof(t1));
    MtRect r(0, 0, static_cast<u16>(t1), (t1 >> 16) & 0x3fff);
    resolve(r, MtPoint(0, 0), ptarget, resolve_flags, subresource);
}

void* cDraw::drawUP(u32 vertex_count, u32 stride) {
    if (mES & (ES_DRAW_CANCEL | ES_MATERIAL_CANCEL)) {
        return nullptr;
    }
    u32 size = vertex_count * stride;
    if (mpVBuffer + size > mpVBufferEnd) {
        u32 asize = (size + 0x7fffu) & ~0x7fffu;
        mpVBuffer = static_cast<u8*>(sRender::mpInstance->allocVertexBuffer(asize));
        if (mpVBuffer != nullptr) {
            mpVBufferEnd = mpVBuffer + asize;
        } else {
            mpVBufferEnd = nullptr;
        }
        mGStateUP.stride[0] = 0;
    }
    u8* pvbuf = mpVBuffer;
    mpVBuffer += size;
    if (pvbuf == nullptr) {
        return nullptr;
    }
    if (mGStateUP.stride[0] != stride) {
        mGStateUP.stride[0] = stride;
        mGStateUP.offset[0] = static_cast<u32>(pvbuf - mpVBufferTop);
        u8* pbuf = mpBuffer;
        if (pbuf + sizeof(GEOM_STATE) + 8u > mpBufferEnd) {
            mpBuffer = pbuf = static_cast<u8*>(sRender::mpInstance->allocDrawBuffer(4096u));
            mpBufferEnd = pbuf ? pbuf + 4096u : pbuf;
        }
        mpBuffer = pbuf + ((sizeof(GEOM_STATE) + 15u) & ~15u);
        GEOM_STATE* pgs = reinterpret_cast<GEOM_STATE*>(pbuf);
        *pgs = mGStateUP;
        mpGStateUP = pgs;
        mVertexStartUP = 0;
    }
    u8* pcmdbuf = mpBuffer;
    if (pcmdbuf + sizeof(CMD_DRAW) > mpBufferEnd) {
        mpBuffer = pcmdbuf = static_cast<u8*>(sRender::mpInstance->allocDrawBuffer(4096u));
        mpBufferEnd = pcmdbuf ? pcmdbuf + 4096u : pcmdbuf;
    }
    mpBuffer = pcmdbuf + sizeof(CMD_DRAW);
    CMD_DRAW* pcmd = reinterpret_cast<CMD_DRAW*>(pcmdbuf);
    pcmd->type = CMD::T_DRAW;
    pcmd->statept = mStateCuePt;
    pcmd->cache_no = mCachePt++;
    pcmd->pdstate = mContext.pdstate;
    pcmd->psstate = mContext.psstate;
    pcmd->pgstate = mpGStateUP;
    pcmd->ptstate = mContext.ptstate;
    pcmd->vertex_count = vertex_count;
    pcmd->vertex_start = mVertexStartUP;
    mVertexStartUP += vertex_count;
    TAG* ptag = &mTags[mTagNum++];
    ptag->pass = mContext.pass;
    ptag->pri = mContext.priority + mContext.pri_ofs;
    ptag->pcmd = pcmd;
    return pvbuf;
}

__attribute__((weak)) void cDraw::clearOutside(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil) {
    DDON_STUB("cDraw::clearOutside")
    /* stub */
}

void* cDraw::drawIndexedUP(u32 index_base, u32 vertex_count, u32 index_count, u32 stride, u16* * ppibuf) {
    if (mES & (ES_DRAW_CANCEL | ES_MATERIAL_CANCEL)) {
        return nullptr;
    }
    u32 bufsize = vertex_count * stride;
    if (mpVBuffer + bufsize > mpVBufferEnd) {
        u32 asize = (bufsize + 0x7fffu) & ~0x7fffu;
        mpVBuffer = static_cast<u8*>(sRender::getInstance()->allocVertexBuffer(asize));
        if (mpVBuffer != nullptr) {
            mpVBufferEnd = mpVBuffer + asize;
        } else {
            mpVBufferEnd = nullptr;
        }
        mGStateUP.stride[0] = 0;
    }
    u8* pvbuf = mpVBuffer;
    mpVBuffer += bufsize;
    if (pvbuf == nullptr) {
        *ppibuf = nullptr;
        return nullptr;
    }
    if (mpIBuffer + index_count > mpIBufferEnd) {
        u32 asize = (index_count + 0xfffu) & ~0xfffu;
        mpIBuffer = static_cast<u16*>(sRender::getInstance()->allocIndexBuffer(asize));
        mpIBufferEnd = mpIBuffer ? mpIBuffer + asize : nullptr;
    }
    u16* pibuf = mpIBuffer;
    mpIBuffer += index_count;
    if (pibuf == nullptr) {
        *ppibuf = nullptr;
        return nullptr;
    }
    *ppibuf = pibuf;
    if (mGStateUP.stride[0] != stride) {
        mGStateUP.stride[0] = stride;
        mGStateUP.offset[0] = static_cast<u32>(pvbuf - mpVBufferTop);
        size_t asize = (sizeof(GEOM_STATE) + 15) & ~static_cast<size_t>(15);
        if (mpBuffer + asize > mpBufferEnd) {
            mpBuffer = static_cast<u8*>(sRender::getInstance()->allocDrawBuffer(4096u));
            mpBufferEnd = mpBuffer ? mpBuffer + 4096u : nullptr;
        }
        GEOM_STATE* pgs = reinterpret_cast<GEOM_STATE*>(mpBuffer);
        mpBuffer += asize;
        *pgs = mGStateUP;
        mpGStateUP = pgs;
        mVertexStartUP = 0;
    }
    size_t csize = (sizeof(CMD_DRAW_INDEXED) + 15) & ~static_cast<size_t>(15);
    if (mpBuffer + csize > mpBufferEnd) {
        mpBuffer = static_cast<u8*>(sRender::getInstance()->allocDrawBuffer(4096u));
        mpBufferEnd = mpBuffer ? mpBuffer + 4096u : nullptr;
    }
    CMD_DRAW_INDEXED* pcmd = reinterpret_cast<CMD_DRAW_INDEXED*>(mpBuffer);
    mpBuffer += csize;
    pcmd->type = CMD::T_DRAW_INDEXED;
    pcmd->cache_no = mCachePt++;
    pcmd->statept = mStateCuePt;
    pcmd->pdstate = mContext.pdstate;
    pcmd->psstate = mContext.psstate;
    pcmd->pgstate = mpGStateUP;
    pcmd->ptstate = mContext.ptstate;
    pcmd->index_count = index_count;
    pcmd->index_start = static_cast<u32>(pibuf - mpIBufferTop);
    pcmd->index_offset = mVertexStartUP + index_base;
    mVertexStartUP += vertex_count;
    TAG* ptag = &mTags[mTagNum++];
    ptag->pass = mContext.pass;
    ptag->pri = mContext.priority + mContext.pri_ofs;
    ptag->pcmd = pcmd;
    return pvbuf;
}

__attribute__((weak)) void cDraw::setRenderTargets(u32 num, nDraw::RenderTargetView* * ptargets, nDraw::DepthStencilView* pds, u32 rtflags, u32 offset) {
    DDON_STUB("cDraw::setRenderTargets")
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

const MtVector4* cDraw::getViewFrustum() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[370].ivalue & ~static_cast<uintptr>(15));
    return reinterpret_cast<const MtVector4*>(pct);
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

bool cDraw::cullingSphere(const MtSphere& a) {
    return sOccluder::mpInstance->isUseOccluder() && sOccluder::mpInstance->isInvisible(a, mContext.mstate.occ_no);
}

bool cDraw::cullingOBB(const MtOBB& obb) {
    return sOccluder::getInstance()->isUseOccluder() && sOccluder::getInstance()->isInvisible(obb, mContext.mstate.occ_no);
}

bool cDraw::cullingAABB(const MtAABB& a) {
    return sOccluder::getInstance()->isUseOccluder() && sOccluder::getInstance()->isInvisible(a, mContext.mstate.occ_no);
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

const MtMatrix& cDraw::getViewProjMat() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtMatrix*>(pct);
}

const MtFloat3& cDraw::getCameraPos() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtFloat3*>(&pct->mBuffer[16]);
}

const MtFloat3& cDraw::getCameraDir() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const MtFloat3*>(&pct->mBuffer[20]);
}

f32 cDraw::getCameraTargetDist() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const f32*>(&pct->mBuffer[23]);
}

f32 cDraw::getCameraNearClip() {
    const nDraw::ConstantTable* pct = reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[367].ivalue & ~static_cast<uintptr>(15));
    return *reinterpret_cast<const f32*>(&pct->mBuffer[19]);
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

void cDraw::setTransparency(f32 v) {
    if (mContext.transparency != v) {
        mContext.transparency = v;
        nDraw::ConstantTable* pct = duplicateConstantBuffer(0xf90c0178u);
        reinterpret_cast<f32*>(pct->mBuffer)[4] = v;
    }
}

const MtDTI& cDraw::getDTI() const {
    return cDraw::DTI;
}

__attribute__((weak)) void cDraw::drawIndexed(u32 index_count, u32 start_index_location, u32 index_base) {
    DDON_STUB("cDraw::drawIndexed")
    /* stub */
}

__attribute__((weak)) void cDraw::draw(u32 vertex_count, u32 start_vertex_location) {
    DDON_STUB("cDraw::draw")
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

