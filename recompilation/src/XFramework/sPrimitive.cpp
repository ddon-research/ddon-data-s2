// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sPrimitive.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cBlendState.h"
#include "cDraw.h"
#include "cPrim.h"
#include "cPrimBufferManager.h"
#include "cPrimTagList.h"
#include "cPrimTagManager.h"
#include "cPrimTexHandleManager.h"
#include "cSystem.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nPrim.h"
#include "sMain.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sPrimitive::getDTI() const {
    return sPrimitive::DTI;
}

void* sPrimitive::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sPrimitive::DTI)->memAlloc(sz, align, sPrimitive::DTI.mID);
}

cPrim* sPrimitive::getCPrim(cDraw* p_draw, sPrimitive::ePrimType type, cUnit* p_unit) {
    cPrim* t0 = mpPrim[p_draw->mJobThreadIndex];
    t0->setCDraw(p_draw);
    t0->mDispLevel = (type == TYPE_SCREEN) ? 23u : 17u;
    t0->mSubPriority = static_cast<unsigned int>(reinterpret_cast<unsigned long>(p_unit) >> 8);
    return t0;
}

cPrim* sPrimitive::getCPrim(cDraw* p_draw, nDraw::PASS_TYPE pass, cUnit* p_unit) {
    cPrim* p_prim = mpPrim[p_draw->mJobThreadIndex];
    p_prim->setCDraw(p_draw);
    p_prim->mDispLevel = static_cast<u32>(pass & 31);
    p_prim->mSubPriority = static_cast<unsigned int>(reinterpret_cast<unsigned long>(p_unit) >> 8);
    return p_prim;
}

void sPrimitive::begin() {
    // Approximate from the ELF
    u32 job_num = (sMain::mpInstance)->mJobThreadNum;
    mpTagManager->assignTags(&mpPrim[0], job_num);
    u32 ui;
    if (job_num == 0) {
        ui = job_num;
    } else {
        u32 v0_3 = job_num;
        for (cPrim* * p0_10 = &mpPrim[0];;) {
            (*p0_10)->cPrim::clear();
            if ((v0_3 - 1u) != 0) {
                v0_3 += 0xFFFFFFFFu;
                p0_10 += 1;
            } else {
                break;
            }
        }
        ui = job_num;
    }
    for (;;) {
        if (ui >= mNumOfPrim) {
            break;
        } else {
            cPrimTagList* t0 = mpPrim[ui]->mpPrimTagList;
            t0->mTagSize = 0;
            t0->mpSorted = nullptr;
            t0->mpTags = nullptr;
            t0->clearTag();
            mpPrim[ui]->cPrim::clear();
            ui += 1u;
        }
    }
    mpTexHandleMgr->mUsedTex = 1;
    cPrimBufferManager* t1 = mpBufferMgr;
    t1->mpCurrentPtr = t1->mpBuffer;
    t1->mCurrentSize = 0;
}

void sPrimitive::end() {
}

s32 sPrimitive::beginBranch(cDraw* p_draw, cDraw* sub_draw, u32 nsub_draw, bool use_vscr) {
    if (nsub_draw == 0) {
        const u32 thread_idx = p_draw->getJobThreadIndex();
        s32 ret = 0;
        ret = mpPrim[thread_idx]->push(use_vscr);
        return ret;
    }
    bool ret = true;
    for (u32 ui = 0; ui < mNumOfPrim; ui++) {
        const s32 stat = mpPrim[ui]->push(use_vscr);
        ret &= stat == 0;
    }
    return ret ? 0 : 1;
}

__attribute__((weak)) s32 sPrimitive::endBranch(cDraw* p_draw, cDraw* sub_draw, u32 nsub_draw) {
    DDON_STUB("sPrimitive::endBranch")
    return {};
}

void sPrimitive::initPrimitiveSys(u32 vb_size, u32 tag_size) {
    if (mState != 1) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mpTexHandleMgr = new (16u) cPrimTexHandleManager(1025u);
        mNumOfPrim = 6;
        mpBufferMgr = new (16u) cPrimBufferManager(vb_size);
        mpTagManager = new (16u) cPrimTagManager(tag_size);
        if (mNumOfPrim != 0) {
            for (unsigned int i0_3 = 0;;) {
                if ((mpPrim[i0_3] = new (16u) cPrim) == nullptr) {
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                            return;
                        }
                    }
                    return;
                } else {
                    if ((i0_3 + 1u) < mNumOfPrim) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    } else {
        return;
    }
    clearTag();
    mState = 1;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sPrimitive::termPrimitiveSys() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mpPrim[0] != nullptr) {
        delete mpPrim[0];
        mpPrim[0] = nullptr;
    }
    if (mpPrim[1] != nullptr) {
        delete mpPrim[1];
        mpPrim[1] = nullptr;
    }
    if (mpPrim[2] != nullptr) {
        delete mpPrim[2];
        mpPrim[2] = nullptr;
    }
    if (mpPrim[3] != nullptr) {
        delete mpPrim[3];
        mpPrim[3] = nullptr;
    }
    if (mpPrim[4] != nullptr) {
        delete mpPrim[4];
        mpPrim[4] = nullptr;
    }
    if (mpPrim[5] != nullptr) {
        delete mpPrim[5];
        mpPrim[5] = nullptr;
    }
    if (mpTexHandleMgr != nullptr) {
        delete mpTexHandleMgr;
        mpTexHandleMgr = nullptr;
    }
    if (mpBufferMgr != nullptr) {
        delete mpBufferMgr;
        mpBufferMgr = nullptr;
    }
    if (mpTagManager != nullptr) {
        delete mpTagManager;
        mpTagManager = nullptr;
    }
    mState = 2;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

void sPrimitive::createProperty(MtPropertyList& prop_list) {
    this->cSystem::createProperty(prop_list);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mOcclusionVTF", &mOcclusionVTF, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDrawPrimitive", &mDrawPrimitive, 2u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDepthDiv", &mDepthDiv, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mIntensityScale", &mIntensityScale, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mSceneClampType", &mSceneClampType, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mSceneClampRange", &mSceneClampRange, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPrimModelLtNum", &mPrimModelLtNum, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPrimAlphaClip", &mPrimAlphaClip, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDepthCmpLimit", &mDepthCmpLimit, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPrimStencilFunc", reinterpret_cast<s32*>(&mPrimStencilFunc), 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mPrimStencilRef", &mPrimStencilRef, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mScreenPassLayer", &mScreenPassLayer, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mVolumeScale", &mVolumeScale, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mVolumeEnable", &mVolumeEnable, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mParallaxScale", &mParallaxScale, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mParallaxMinLoop", &mParallaxMinLoop, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mParallaxMaxLoop", &mParallaxMaxLoop, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mParallaxFadeStart", &mParallaxFadeStart, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mParallaxFadeEnd", &mParallaxFadeEnd, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mParallaxEnable", &mParallaxEnable, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearStart", &mNearStart, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearEnd", &mNearEnd, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarStart", &mFarStart, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarEnd", &mFarEnd, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mRefractZThreshold", &mRefractZThreshold, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mRefractZBlur", &mRefractZBlur, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mReductionDist", &mReductionDist, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mAutoReduction", &mAutoReduction, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mScreenLayout", &mScreenLayout, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mVirtualScrW", &mVirtualScrW, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mVirtualScrH", &mVirtualScrH, 0u, 0u);
}

MtUI* sPrimitive::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

u32 sPrimitive::reserveTex(nPrim::Texture* * p_tex, u32* idx, u32 num_tex) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        cPrimTexHandleManager* t0 = mpTexHandleMgr;
        u32 t1 = t0->mTextureMax;
        u32 t2 = t0->mUsedTex;
        if (t2 < t1) {
            *p_tex = &t0->mpTexture[t2];
            *idx = t2;
            t0->mUsedTex = num_tex + t0->mUsedTex;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return (t1 < (num_tex + t2)) ? (t1 - t2) : num_tex;
        } else {
            *p_tex = nullptr;
            *idx = 0;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return 0;
        }
    } else {
        cPrimTexHandleManager* t0 = mpTexHandleMgr;
        u32 t1 = t0->mTextureMax;
        u32 t2 = t0->mUsedTex;
        if (t2 < t1) {
            *p_tex = &t0->mpTexture[t2];
            *idx = t2;
            t0->mUsedTex = num_tex + t0->mUsedTex;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return (t1 < (num_tex + t2)) ? (t1 - t2) : num_tex;
        } else {
            *p_tex = nullptr;
            *idx = 0;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return 0;
        }
    }
}

u32 sPrimitive::reserveBuffer(void* * ptr, u32 size) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        cPrimBufferManager* t0 = mpBufferMgr;
        *ptr = nullptr;
        if (t0->mpBuffer != nullptr) {
            u32 t1 = t0->mCurrentSize;
            u32 t2 = t0->mTotalSize;
            *ptr = t0->mpCurrentPtr;
            t0->mpCurrentPtr = static_cast<void*>(static_cast<char*>(t0->mpCurrentPtr) + ((t2 < (size + t1)) ? (t2 - t1) : size));
            t0->mCurrentSize = t1 + ((t2 < (size + t1)) ? (t2 - t1) : size);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return (t2 < (size + t1)) ? (t2 - t1) : size;
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return 0;
        }
    } else {
        cPrimBufferManager* t0 = mpBufferMgr;
        *ptr = nullptr;
        if (t0->mpBuffer != nullptr) {
            u32 t1 = t0->mCurrentSize;
            u32 t2 = t0->mTotalSize;
            *ptr = t0->mpCurrentPtr;
            t0->mpCurrentPtr = static_cast<void*>(static_cast<char*>(t0->mpCurrentPtr) + ((t2 < (size + t1)) ? (t2 - t1) : size));
            t0->mCurrentSize = t1 + ((t2 < (size + t1)) ? (t2 - t1) : size);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return (t2 < (size + t1)) ? (t2 - t1) : size;
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return 0;
        }
    }
}

__attribute__((weak)) void sPrimitive::drawJob(cDraw* p_draw, sPrimitive::DrawInfo* p_info) {
    DDON_STUB("sPrimitive::drawJob")
    /* stub */
}

__attribute__((weak)) u32 sPrimitive::changeMaterial(cDraw* p_draw, const nPrim::Material& new_mat, nPrim::MetaDataHeader* old_header, nPrim::MetaDataHeader* new_header) {
    DDON_STUB("sPrimitive::changeMaterial")
    return {};
}

u32 sPrimitive::drawPrimitive(cDraw* p_draw, cPrimTagList::IndexTag* p_tag, u32 num, u32 v_num, u32 i_num) {
    if (num == 0 || i_num == 0 || v_num == 0) {
        return 0;
    }
    if (!mDrawPrimitive) {
        return 0;
    }
    cPrimTagList::IndexTag* top_tag = p_tag;
    nDraw::PRIMITIVE_TOPOLOGY prim_type = nDraw::PT_LINESTRIP;
    u32 ret = 0;
    switch (top_tag->prim_addr->material.type) {
    case nPrim::Material::TYPE_LINE:
    case nPrim::Material::TYPE_LINE_S:
    case nPrim::Material::TYPE_POLYLINE_S:
    case nPrim::Material::TYPE_SPRITE:
    case nPrim::Material::TYPE_2D_POINT:
    case nPrim::Material::TYPE_2D_LINE:
    case nPrim::Material::TYPE_2D_LINE_S:
    case nPrim::Material::TYPE_2D_POLYLINE_S:
    case nPrim::Material::TYPE_MODEL:
        prim_type = nDraw::PT_LINESTRIP;
        break;
    case nPrim::Material::TYPE_POLYLINE:
    case nPrim::Material::TYPE_POLYGON:
    case nPrim::Material::TYPE_PARTICLE:
    case nPrim::Material::TYPE_2D_POLYLINE:
    case nPrim::Material::TYPE_2D_POLYGON:
    case nPrim::Material::TYPE_2D_PARTICLE:
    case nPrim::Material::TYPE_2D_SPRITE:
    case nPrim::Material::TYPE_CLOUD_BILLBOARD:
    case nPrim::Material::TYPE_CLOUD:
        prim_type = nDraw::PT_TRIANGLESTRIP;
        break;
    default:
        break;
    }
    p_draw->setPrimitiveTopology(prim_type);
    p_draw->beginDraw();
    u16* iv = nullptr;
    nPrim::VertexFormat* vv = static_cast<nPrim::VertexFormat*>(p_draw->drawIndexedUP(0, v_num, i_num, sizeof(nPrim::VertexFormat), &iv));
    if (vv != nullptr && iv != nullptr) {
        u32 index = 0;
        for (u32 ui = 0; ui < num; ui++) {
            cPrimTagList::PrimTag* curr_tag = p_tag[ui].prim_addr;
            nPrim::VertexFormat* c_vv = static_cast<nPrim::VertexFormat*>(curr_tag->v_addr);
                        for (u32 uj = 0; uj < curr_tag->vtx_cnt; uj++) {
                iv[uj] = index++;
            }
                        iv[curr_tag->vtx_cnt] = 0xffff;
            iv += curr_tag->vtx_cnt + 1;
            memcpy(vv, c_vv, curr_tag->vtx_cnt * sizeof(nPrim::VertexFormat));
            vv += curr_tag->vtx_cnt;
        }
        ret = num;
    }
    p_draw->endDraw();
    return ret;
}

void sPrimitive::setDrawState(cDraw* p_draw, const nPrim::Material& material) {
    const bool stencil_test = material.attribute & nPrim::Material::ATTR_STEST;
    const u32 stencil_func = mPrimStencilFunc;
    const u8 stencil_ref = mPrimStencilRef;
    if (material.attribute & nPrim::Material::ATTR_NOZTEST) {
        if (material.attribute & nPrim::Material::ATTR_ZWRITE) {
            if (stencil_test) {
                static const SO_HANDLE ds_state[2] = {0x0B4DB2A8, 0x0523E2A9};
                p_draw->setDepthStencilState(ds_state[stencil_func], stencil_ref);
            } else {
                p_draw->setDepthStencilState(444, 0);
            }
        } else {
            if (stencil_test) {
                static const SO_HANDLE ds_state[2] = {0x589A02A4, 0x55FB72A5};
                p_draw->setDepthStencilState(ds_state[stencil_func], stencil_ref);
            } else {
                p_draw->setDepthStencilState(440, 0);
            }
        }
    } else {
        if (material.attribute & nPrim::Material::ATTR_ZWRITE) {
            if (stencil_test) {
                static const SO_HANDLE ds_state[2] = {0x948B02AA, 0x583122AB};
                p_draw->setDepthStencilState(ds_state[stencil_func], stencil_ref);
            } else {
                p_draw->setDepthStencilState(441, 0);
            }
        } else {
            if (stencil_test) {
                static const SO_HANDLE ds_state[2] = {0x874E62A6, 0x566EF2A7};
                p_draw->setDepthStencilState(ds_state[stencil_func], stencil_ref);
            } else {
                p_draw->setDepthStencilState(443, 0);
            }
        }
    }
    if (material.attribute & nPrim::Material::ATTR_CULLING) {
        p_draw->setRasterizerState(450);
    } else {
        p_draw->setRasterizerState(465);
    }
}

void sPrimitive::setBlendState(cDraw* p_draw, const nPrim::Material& material, u32 fog) {
    cBlendState::eDefaultBState bs;
    if (p_draw->mContext.drawmode & 2) {
        bs = static_cast<cBlendState::eDefaultBState>(material.bs_idx + cBlendState::BLEND_RGB);
    } else {
        if (material.attribute & nPrim::Material::ATTR_NOALPHAWRITE) {
            bs = static_cast<cBlendState::eDefaultBState>(material.bs_idx + cBlendState::BLEND_RGB);
        } else {
            bs = static_cast<cBlendState::eDefaultBState>(material.bs_idx);
        }
    }
    if (bs == cBlendState::BLEND_ADD_DCA_ONE || bs == cBlendState::BLEND_ADD_DCA_ISA) {
        p_draw->setFunction(0x7D5, 0xA9BE97D6);
    } else {
        p_draw->setFunction(0x7D5, 0x7D5);
    }
    p_draw->setBlendState(mBlendState.getBlendStateHandle(bs), MtColor::White);
}

__attribute__((weak)) void sPrimitive::setMetaData(cDraw* p_draw, const nPrim::Material& material, nPrim::MetaDataHeader* old_header, nPrim::MetaDataHeader* new_header) {
    DDON_STUB("sPrimitive::setMetaData")
    /* stub */
}

void sPrimitive::clearTag() {
    mpPrim[0]->cPrim::clear();
    mpPrim[1]->cPrim::clear();
    mpPrim[2]->cPrim::clear();
    mpPrim[3]->cPrim::clear();
    mpPrim[4]->cPrim::clear();
    mpPrim[5]->cPrim::clear();
}

__attribute__((weak)) u32 sPrimitive::drawTags(cDraw* p_draw, u32 disp_lv, const nPrim::Material& mat, cPrimTagList::IndexTag* p_tag, u32 num, u32 vnum, u32 inum, u32 base_priority, nPrim::MetaDataHeader* old_header, nPrim::MetaDataHeader* curr_header, bool reduction, u32 r_dist) {
    DDON_STUB("sPrimitive::drawTags")
    return {};
}

__attribute__((weak)) u32 sPrimitive::setPrimitiveExtFunc(cDraw* p_draw, const nPrim::Material& mat) {
    DDON_STUB("sPrimitive::setPrimitiveExtFunc")
    return {};
}

__attribute__((weak)) u32 sPrimitive::setPrimitiveFogFunc(cDraw* p_draw, const nPrim::Material& mat, u32 ex) {
    DDON_STUB("sPrimitive::setPrimitiveFogFunc")
    return {};
}

__attribute__((weak)) u32 sPrimitive::setPrimitiveTexFunc(cDraw* p_draw, const nPrim::Material& mat, u32 ex) {
    DDON_STUB("sPrimitive::setPrimitiveTexFunc")
    return {};
}

sPrimitive::sPrimitive(u32 vb_size, u32 tag_size) : mState(0), mScreenLayout(0), mVirtualScrW(1280), mVirtualScrH(720), mNumOfPrim(0), mpTexHandleMgr(nullptr), mpBufferMgr(nullptr), mpTagManager(nullptr), mpDistortionTex(nullptr), mReductionDist(100), mNearStart(0.0f), mNearEnd(0.0f), mFarStart(0.0f), mFarEnd(0.0f), mVolumeScale(0.0f), mIntensityScale(1.0f), mParallaxFadeStart(800.0f), mParallaxFadeEnd(1000.0f), mParallaxMinLoop(4), mParallaxMaxLoop(64), mPrimModelLtNum(8), mPrimAlphaClip(0.001f), mDepthCmpLimit(1.0f), mPrimStencilFunc(STENCIL_FUNC_EQ), mPrimStencilRef(0), mUseMTDraw(true), mParallaxEnable(true), mVolumeEnable(true), mAutoReduction(false), mDrawPrimitive(true), mDepthDiv(4), mRefractZBlur(1.0f), mRefractZThreshold(0.0f), mScreenPassLayer(0), mSceneClampRange(0.05f), mSceneClampType(1) {
    mOcclusionVTF = true;
    mNearStart = 256.0f;
    mNearEnd = 512.0f;
    mFarStart = 1024.0f;
    mFarEnd = 2048.0f;
    mVolumeScale = 10.0f;
    mParallaxScale = 1.0f;
    for (u32 ui = 0; ui < 6; ui++) {
        mpPrim[ui] = nullptr;
    }
    memset(mDivTag, 0, sizeof(mDivTag));
    initPrimitiveSys(vb_size, tag_size);
}

sPrimitive::~sPrimitive() {
    lock();
    for (u32 ui = 0; ui < 6; ui++) {
        if (mpPrim[ui] != nullptr) {
            delete mpPrim[ui];
            mpPrim[ui] = nullptr;
        }
    }
    if (mpTexHandleMgr != nullptr) {
        delete mpTexHandleMgr;
        mpTexHandleMgr = nullptr;
    }
    if (mpBufferMgr != nullptr) {
        delete mpBufferMgr;
        mpBufferMgr = nullptr;
    }
    if (mpTagManager != nullptr) {
        delete mpTagManager;
        mpTagManager = nullptr;
    }
    mState = STATE_TERMINATED;
    unlock();
}

inline sPrimitive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sPrimitive::MyDTI sPrimitive::DTI("sPrimitive", &::cSystem::DTI, 528ul, 0u, 0u);

sPrimitive* sPrimitive::mpInstance;

MtObject* sPrimitive::MyDTI::newInstance() const {
    return new (16u) sPrimitive;
}

