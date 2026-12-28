// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <algorithm>
#include <content_export.h>
#include <jpeg_enc.h>
#include <kernel.h>
#include <libsysmodule.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sRender.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPerformance.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "../MT/MtThread.h"
#include "../MT/MtType.h"
#include "cDraw.h"
#include "cSystem.h"
#include "../generated/shared/drawcommandbuffer.h"
#include "../generated/shared/lwgfxcontext.h"
#include "nDraw.h"
#include "nDrawBlendState.h"
#include "nDrawBuffer.h"
#include "nDrawConstantTable.h"
#include "nDrawDepthStencilState.h"
#include "nDrawIndexBuffer.h"
#include "nDrawRasterizerState.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "nPrim.h"
#include "../PS4ENV/src/nShaderObject.h"
#include "nSyncPoint.h"
#include "../generated/shared/regs.h"
#include "sApp.h"
#include "sCamera.h"
#include "sMain.h"
#include "sScene.h"
#include "sShader2.h"
#include "sToolBase.h"
#include "sUnit.h"
#include "../generated/shared/video_out.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
s32 dataPresenFunc(void* * data, size_t* datasize, void* userdata);
using _Sizet = long unsigned int;
using size_t = _Sizet;
void* jpg_encoder_allocate(size_t size, void* user_data);
void jpg_encoder_deallocate(void* ptr, void* user_data);

inline sRender::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sRender::MyDTI sRender::DTI("sRender", &::cSystem::DTI, 0x112CCF0ul, 0u, 0u);

sRender* sRender::mpInstance;

s32 sRender::mSSTrigger;

__attribute__((weak)) MtObject* sRender::MyDTI::newInstance() const {
    DDON_STUB("sRender::MyDTI::newInstance")
    return nullptr;
}

void sRender::init(u32 rendermode_flags, u32 ringbufsize) {
    mFeatureLevel = nDraw::FEATURE_LV_PS4;
    if (mRenderModeFlags & (RM_D4 | RM_D5 | RM_HDPLUS)) {
        if (mRenderModeFlags & RM_D5) {
            mScreenSize.h = 1080;
            mScreenSize.w = 1920;
        } else if (mRenderModeFlags & RM_HDPLUS) {
            mScreenSize.h = 900;
            mScreenSize.w = 1600;
        } else if (mRenderModeFlags & RM_D4) {
            mScreenSize = MtSize(1280, 720);
        } else {
            mScreenSize = MtSize(1920, 1080);
        }
        mAspectType = ASPECT_16_9;
    }
    mpDeviceContext = nullptr;
    mpBackBuffer = nullptr;
    for (u32 i = 0; i < 2; i++) {
        for (u32 j = 0; j < 5; j++) {
            mRenderContext[i][j].dcbBuffer = MtMemory::mpAllocatorType[5]->memAlloc(16777216, 4);
            mRenderContext[i][j].resourceBuffer = MtMemory::mpAllocatorType[6]->memAlloc(33554432, 4);
            mRenderContext[i][j].globalResourceTable = MtMemory::mpAllocatorType[6]->memAlloc(0xC0, 4);
            void* dcbBuffer = mRenderContext[i][j].dcbBuffer;
            void* resourceBuffer = mRenderContext[i][j].resourceBuffer;
            void* globalResourceTable = mRenderContext[i][j].globalResourceTable;
            const s32 dcbBufferSizeInBytes = 16777216;
            const s32 resourceBufferSizeInBytes = 33554432;
            mRenderContext[i][j].context.init(dcbBuffer, dcbBufferSizeInBytes, resourceBuffer, resourceBufferSizeInBytes, globalResourceTable, 0);
        }
    }
    initVideoOut();
    mpDrawSyncLabel = static_cast<u32*>(MtMemory::mpAllocatorType[6]->memAlloc(4, 8));
    *mpDrawSyncLabel = 0xFFFFFFFFu;
    mSyncFrame = 0xFFFFFFFFu;
    mpTimestampStart = MtMemory::mpAllocatorType[6]->memAlloc(8, 8);
    mpTimestampEnd = MtMemory::mpAllocatorType[6]->memAlloc(8, 8);
    mIsSubmit = false;
    mIsDisableSubmit = false;
    mpEsGsRingBuffer = MtMemory::mpAllocatorType[6]->memAlloc(0x400000, 4);
    mpGsVsRingBuffer = MtMemory::mpAllocatorType[6]->memAlloc(0x400000, 4);
    mSkinningBorder = 0;
    mSkinningBorderEx = 0;
    mParallelRendering = !(rendermode_flags & RM_ENTRY_SERIAL);
    createCaps();
    createDisplayModeInfo();
    nDraw::SCENE_DESC desc = createSceneDesc();
    mpPrimaryScene = new (16u) nDraw::Scene(desc);
    mBackBufferSize = mScreenSize;
    mPresentRect = MtRect(mBackBufferSize);
    mpFrameCacheBuffer = new (16u) nDraw::Texture(mScreenSize.w, mScreenSize.h, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mClipControl.init();
    mClipControl.setClipSpace(sce::Gnm::kClipControlClipSpaceDX);
}

__attribute__((weak)) s32 sRender::initVideoOut() {
    DDON_STUB("sRender::initVideoOut")
    return {};
}

void sRender::createDisplayModeInfo() {
    MtSize sz[3] = { MtSize(1280, 720), MtSize(1600, 900), MtSize(1920, 1080) };
    mDisplayModeNum = 0;
    for (u32 i = 0; i < 3; i++) {
        DISPLAYMODE_INFO* pdm = &mDisplayModeInfo[mDisplayModeNum++];
        pdm->w = sz[i].w;
        pdm->h = sz[i].h;
        pdm->refreshrate = 59.97f;
        sprintf(pdm->hz, "%.2fHz", pdm->refreshrate);
        sprintf(pdm->name, "%dx%d", pdm->w, pdm->h);
    }
    u32 resolution_num = 0;
    u32 refreshrate_num = 0;
    for (u32 i = 0; i < mDisplayModeNum; i++) {
        const DISPLAYMODE_INFO* pdm = &mDisplayModeInfo[i];
        bool rexist = false;
        for (u32 j = 0; j < resolution_num; j++) {
            if (strcmp(mResolutionList[j].name, pdm->name) == 0) {
                rexist = true;
                break;
            }
        }
        bool fexist = false;
        for (u32 j = 0; j < refreshrate_num; j++) {
            if (strcmp(mRefreshRateList[j].name, pdm->hz) == 0) {
                fexist = true;
                break;
            }
        }
        if (!rexist && resolution_num < 256) {
            MT_ENUM* pe = &mResolutionList[resolution_num];
            pe->name = pdm->name;
            pe->value = resolution_num;
            resolution_num++;
        }
        if (!fexist && refreshrate_num < 32) {
            MT_ENUM* pe = &mRefreshRateList[refreshrate_num];
            pe->name = pdm->hz;
            pe->value = refreshrate_num;
            refreshrate_num++;
        }
    }
    mResolutionList[resolution_num].name = nullptr;
    mRefreshRateList[refreshrate_num].name = nullptr;
}

u32 sRender::serializeTagsRecursive(u32 cur_index, cDraw::TAG* pdst, u32 dst_num, const cDraw::TAG* psrc, u32 src_num) {
    u32 serialize_num = 0;
    for (u32 i = 0; i < src_num; i++) {
        if (psrc->pcmd->type == cDraw::CMD::T_BRANCH) {
            cDraw::CMD_BRANCH* pcmd_branch = static_cast<cDraw::CMD_BRANCH*>(psrc->pcmd);
            u32 num = serializeTagsRecursive(cur_index, pdst, dst_num, pcmd_branch->tags, pcmd_branch->tag_num);
            cur_index += num;
            serialize_num += num;
        } else {
            pdst[cur_index] = *psrc;
            cur_index++;
            serialize_num++;
        }
        psrc++;
    }
    return serialize_num;
}

sRender::sRender(u32 rendermode_flags, u32 cmdbufsize, u32 ringbufsize, u32 tempvertexbufsize, u32 tempindexbufsize, nDraw::HDR_TYPE hdrtype, nDraw::ANTIALIAS_TYPE aatype, u32 scene_flags) {
    DDON_STUB("sRender::sRender")
    /* stub */
}

void* sRender::rendering(void* pArg) {
    for (;;) {
        sceKernelWaitSema((sRender::mpInstance)->mRenderEvent, 1, static_cast<SceKernelUseconds*>(nullptr));
        sceKernelCancelSema((sRender::mpInstance)->mRenderEvent, -1, static_cast<int*>(nullptr));
        if ((sRender::mpInstance)->mExit) {
            break;
        } else {
            (sRender::mpInstance)->sRender::beginRendering();
            (sRender::mpInstance)->sRender::execute2(0u);
            (sRender::mpInstance)->sRender::endRendering();
            sceKernelSignalSema((sRender::mpInstance)->mSyncEvent, 1);
        }
    }
    return nullptr;
}

void* sRender::renderingSub(void* pArg) {
    ParallelExecuteContext* pcontext = static_cast<ParallelExecuteContext*>(pArg);
    const u64 wakeup_bit = 1ul << (pcontext->mNo * 2);
    const u64 sleep_bit = 1ul << (pcontext->mNo * 2 + 1);
    for (;;) {
        sceKernelWaitEventFlag(sRender::getInstance()->mParallelExecuteEventFlag, wakeup_bit, SCE_KERNEL_EVF_WAITMODE_AND | SCE_KERNEL_EVF_WAITMODE_CLEAR_PAT, nullptr, nullptr);
        if (sRender::getInstance()->mExit) {
            break;
        }
        sRender::getInstance()->execute2(pcontext->mNo);
        sceKernelSetEventFlag(sRender::getInstance()->mParallelExecuteEventFlag, sleep_bit);
    }
    return nullptr;
}

static auto ddon_emit_0x01ba6a50 __attribute__((used)) = &sRender::getHDRType;

void sRender::setHDRType(nDraw::HDR_TYPE type) {
    if (mHDRType == type) {
        return;
    }
    mHDRType = type;
    mDeviceReset = mDeviceReset | 64u;
}

nDraw::ANTIALIAS_TYPE sRender::getAntiAliasType() const {
    return mAntiAliasType;
}

void sRender::setAntiAliasType(nDraw::ANTIALIAS_TYPE type) {
    if (mAntiAliasType == type) {
        return;
    }
    mAntiAliasType = type;
    mDeviceReset = mDeviceReset | 128u;
}

static auto ddon_emit_0x01ba6a60 __attribute__((used)) = &sRender::getAntiAliasAltType;

static auto ddon_emit_0x01ba6a70 __attribute__((used)) = &sRender::setAntiAliasAltType;

s32 sRender::getResolution() {
    MT_CHAR ss[128];
    sprintf(ss, "%dx%d", mBackBufferSize.w, mBackBufferSize.h);
    for (s32 i = 0; mResolutionList[i].name != nullptr; i++) {
        if (strcmp(mResolutionList[i].name, ss) == 0) {
            return i;
        }
    }
    return -1;
}

void sRender::setResolution(s32 v) {
    if (static_cast<u32>(v) > 256u) {
        return;
    }
    MT_ENUM e = mResolutionList[v];
    const DISPLAYMODE_INFO* ptarget = nullptr;
    for (u32 i = 0; i < mDisplayModeNum; i++) {
        const DISPLAYMODE_INFO* pinfo = &mDisplayModeInfo[i];
        if (strcmp(pinfo->name, e.name) == 0) {
            ptarget = pinfo;
        }
    }
    if (ptarget == nullptr) {
        return;
    }
    if (mBackBufferSize.w == static_cast<s32>(ptarget->w) && mBackBufferSize.h == static_cast<s32>(ptarget->h)) {
        return;
    }
    mBackBufferSize.w = ptarget->w;
    mBackBufferSize.h = ptarget->h;
    mScreenSize = mBackBufferSize;
    mDeviceReset = 4;
}

static auto ddon_emit_0x01ba6a80 __attribute__((used)) = &sRender::getAspectType;

void sRender::setAspectType(u32 v) {
    if (mAspectType == v) {
        return;
    }
    mAspectType = v;
}

static auto ddon_emit_0x01ba6a90 __attribute__((used)) = &sRender::getDeferredLightingLightType;

void sRender::setDeferredLightingLightType(nDraw::DEFERRED_LIGHTING_LIGHT_TYPE type) {
    if (mDeferredLightingLightType == type) {
        return;
    }
    mDeferredLightingLightType = type;
    mDeviceReset = mDeviceReset | 64u;
}

static auto ddon_emit_0x01ba6aa0 __attribute__((used)) = &sRender::getDeferredLightingHDRType;

void sRender::setDeferredLightingHDRType(nDraw::DEFERRED_LIGHTING_HDR_TYPE type) {
    if (mDeferredLightingHDRType == type) {
        return;
    }
    mDeferredLightingHDRType = type;
    mDeviceReset = mDeviceReset | 64u;
}

sRender::~sRender() {
    wait();
    mRenderTime = *static_cast<s64*>(mpTimestampEnd) - *static_cast<s64*>(mpTimestampStart);
    mExit = true;
    sceKernelCancelSema(mSyncEvent, -1, nullptr);
    sceKernelSignalSema(mRenderEvent, 1);
    sceKernelCancelEventFlag(mParallelExecuteEventFlag, 0, nullptr);
    s32 ret = scePthreadJoin(mThreadHandle, nullptr);
    for (u32 i = 0; i < PARALLEL_EXECUTE_MAX_NUM; i++) {
        if (mParallelExecuteContext[i].mNo != 0) {
            s32 ret = scePthreadJoin(mParallelExecuteContext[i].mThreadHandle, nullptr);
        }
    }
    sceKernelDeleteSema(mRenderEvent);
    sceKernelDeleteSema(mSyncEvent);
    sceKernelDeleteEventFlag(mParallelExecuteEventFlag);
    destroyPhotoExport();
    if (mpScreenShotTexture != nullptr) {
        mpScreenShotTexture->release();
        mpScreenShotTexture = nullptr;
    }
    if (mJpgBuffer != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(mJpgBuffer);
        mJpgBuffer = nullptr;
        mJpgBufferSize = 0;
    }
    for (u32 i = 0; i < 3; i++) {
        if (mpTempVertexBuf[i] != nullptr) {
            mpTempVertexBuf[i]->release();
            mpTempVertexBuf[i] = nullptr;
        }
        if (mpTempIndexBuf[i] != nullptr) {
            mpTempIndexBuf[i]->release();
            mpTempIndexBuf[i] = nullptr;
        }
    }
    if (mpPrimaryScene != nullptr) {
        mpPrimaryScene->release();
        mpPrimaryScene = nullptr;
    }
    if (mpFrameCacheBuffer != nullptr) {
        mpFrameCacheBuffer->release();
        mpFrameCacheBuffer = nullptr;
    }
    if (mpBackBuffer != nullptr) {
        mpBackBuffer->release();
        mpBackBuffer = nullptr;
    }
    for (u32 i = 0; i < mProtectResourceNum; i++) {
        bool bIsDisplayBuffer = false;
        for (u32 j = 0; j < DISPLAY_BUFFER_NUM; j++) {
            if (mpProtectResources[i] == mpDisplayBuffers[j]) {
                mpDisplayBuffers[j] = nullptr;
                bIsDisplayBuffer = true;
            }
        }
        delete mpProtectResources[i];
        mpProtectResources[i] = nullptr;
    }
    mProtectResourceNum = 0;
    for (u32 i = 0; i < 3; i++) {
        MtMemory::mpAllocatorType[5]->memFree(mpDrawBuffer[i]);
    }
    MtMemory::mpAllocatorType[6]->memFree(mpTimestampStart);
    MtMemory::mpAllocatorType[6]->memFree(mpTimestampEnd);
    MtMemory::mpAllocatorType[6]->memFree(mpDrawSyncLabel);
    termVideoOut();
    for (u32 i = 0; i < mProtectResourceNum; i++) {
        delete mpProtectResources[i];
        mpProtectResources[i] = nullptr;
    }
    mProtectResourceNum = 0;
    MtMemory::mpAllocatorType[6]->memFree(mpEsGsRingBuffer);
    MtMemory::mpAllocatorType[6]->memFree(mpGsVsRingBuffer);
    for (u32 i = 0; i < CONTEXT_NUM; i++) {
        for (u32 j = 0; j < PARALLEL_EXECUTE_MAX_NUM; j++) {
            MtMemory::mpAllocatorType[5]->memFree(mRenderContext[i][j].dcbBuffer);
            MtMemory::mpAllocatorType[6]->memFree(mRenderContext[i][j].resourceBuffer);
            MtMemory::mpAllocatorType[6]->memFree(mRenderContext[i][j].globalResourceTable);
        }
    }
    mpInstance = nullptr;
}

void sRender::destroyPhotoExport() {
    if (mpExportThread != nullptr) {
        for (PhotoExportThread* v0_4 = mpExportThread;;) {
            if (v0_4->getStatus() == MtThread::TERMINATED) {
                break;
            } else {
                sceKernelUsleep(1000u);
                v0_4 = mpExportThread;
            }
        }
        if (mpExportThread != nullptr) {
            delete mpExportThread;
            mpExportThread = nullptr;
        }
    }
    sceContentExportTerm();
    sceSysmoduleUnloadModule(static_cast<uint16_t>(139));
    sceSysmoduleUnloadModule(static_cast<uint16_t>(166));
}

void sRender::resetDevice() {
    mIsDeviceReset = mDeviceReset;
    if (mIsDeviceReset) {
        mUpdateGamma = true;
        sync();
        if (mIsSubmit) {
            // workaround
            [](volatile u32* label, u32 frame) {
                volatile s32 count = 0;
                while (*label != frame) {
                    count++;
                }
            }(mpDrawSyncLabel, mSyncFrame);
        }
        if (mpPrimaryScene != nullptr) {
            mpPrimaryScene->release();
            mpPrimaryScene = nullptr;
        }
        reset();
        if (mDeviceReset & DEVICERESET_RESIZE) {
            extern s32 videoOutClose(s32) __asm__("sceVideoOutClose");
            videoOutClose(mVideoOutHandle);
            if (mpDisplayBuffers[0] != nullptr) {
                mpDisplayBuffers[0]->release();
                mpDisplayBuffers[0] = nullptr;
            }
            if (mpDisplayBuffers[1] != nullptr) {
                mpDisplayBuffers[1]->release();
                mpDisplayBuffers[1] = nullptr;
            }
            if (mpDisplayBuffers[2] != nullptr) {
                mpDisplayBuffers[2]->release();
                mpDisplayBuffers[2] = nullptr;
            }
            initVideoOut();
        }
        nDraw::SCENE_DESC desc;
        desc.width = mScreenSize.w;
        desc.height = mScreenSize.h;
        desc.hdr_type = mHDRType;
        desc.aa_type = mAntiAliasType;
        desc.scene_attr = mSceneAttribute | 0x40;
        desc.clear_color = MtColor(0xff404040);
        desc.dl_light = mDeferredLightingLightType;
        desc.dl_hdr = mDeferredLightingHDRType;
        desc.dl_transparent = mDeferredLightingTransparentType;
        mpPrimaryScene = new (16u) nDraw::Scene(desc);
        sUnit::getInstance()->forceFlushDrawCommandCache();
        mDeviceReset = 0;
        if (sCamera::getInstance() != nullptr) {
            if (mScreenSize.w != 0 && mScreenSize.h != 0) {
                sCamera::getInstance()->setScreenRect(MtRect(0, 0, mScreenSize.w, mScreenSize.h));
            }
        }
        MtSize bsz = mBackBufferSize;
        s32 ox = (bsz.w - mScreenSize.w) / 2;
        s32 oy = (bsz.h - mScreenSize.h) / 2;
        mPresentRect.l = ox;
        mPresentRect.t = oy;
        mPresentRect.r = ox + mScreenSize.w;
        mPresentRect.b = oy + mScreenSize.h;
    }
}

void sRender::sync() {
    if (!mRendering) {
        return;
    }
    if (!mParallelRenderingActive[mWbFlag ^ 1u]) {
        sRender::getInstance()->beginRendering();
        sRender::getInstance()->execute2(0);
        sRender::getInstance()->endRendering();
    }
    if (mParallelRenderingActive[mWbFlag ^ 1u]) {
        sceKernelWaitSema(mSyncEvent, 1, nullptr);
    }
    wait();
    mRenderTime = *static_cast<s64*>(mpTimestampEnd) - *static_cast<s64*>(mpTimestampStart);
    mRendering = false;
}

void sRender::wait() {
    if (mIsSubmit) {
        volatile u32* address = mpDrawSyncLabel;
        u32 value = mSyncFrame;
        volatile u32 count = 0;
        while (*address != value) {
            count++;
        }
    }
}

void sRender::setFullScreenMode(bool fullscreen, const MtSize& base_sz, bool force) {
}

__attribute__((weak)) void sRender::beginRendering() {
    DDON_STUB("sRender::beginRendering")
    /* stub */
}

void sRender::execute2(u32 parallelNo) {
    sRender::RENDER_STATE rs;
    initRenderState(rs, parallelNo);
    nDraw::HDeviceContext pd = rs.pdevice;
    cDraw::TAG* ptag;
    while ((ptag = nextTag(rs)) != nullptr) {
        __builtin_prefetch(ptag, 0, 3);
        __builtin_prefetch(ptag[2].pcmd, 0, 3);
        __builtin_prefetch(ptag[2].pcmd, 0, 3);
        cDraw::CMD* pcmd = ptag->pcmd;
        switch (pcmd->type) {
        case cDraw::CMD::T_DRAW_INDEXED: {
            cDraw::CMD_DRAW_INDEXED* pdraw = static_cast<cDraw::CMD_DRAW_INDEXED*>(pcmd);
            setShaderStateOptimizeZero(rs, pdraw->psstate);
            setTargetState(rs, pdraw->ptstate);
            setDrawState(rs, pdraw->pdstate);
            setGeomState(rs, pdraw->pgstate, 0);
            if (pdraw->index_offset != rs.index_offset) {
                pd->setIndexOffset(pdraw->index_offset);
                rs.index_offset = pdraw->index_offset;
            }
            pd->drawIndexOffset(pdraw->index_start, pdraw->index_count);
            break;
        }
        case cDraw::CMD::T_DRAW: {
            cDraw::CMD_DRAW* pdraw = static_cast<cDraw::CMD_DRAW*>(pcmd);
            setShaderStateOptimizeZero(rs, pdraw->psstate);
            setTargetState(rs, pdraw->ptstate);
            setDrawState(rs, pdraw->pdstate);
            setGeomState(rs, pdraw->pgstate, 0);
            if (pdraw->vertex_start != rs.index_offset) {
                pd->setIndexOffset(pdraw->vertex_start);
                rs.index_offset = pdraw->vertex_start;
            }
            pd->drawIndexAuto(pdraw->vertex_count);
            break;
        }
        case cDraw::CMD::T_DRAW_INDEXED_INSTANCED: {
            cDraw::CMD_DRAW_INDEXED_INSTANCED* pdraw = static_cast<cDraw::CMD_DRAW_INDEXED_INSTANCED*>(pcmd);
            setShaderStateOptimizeZero(rs, pdraw->psstate);
            setTargetState(rs, pdraw->ptstate);
            setDrawState(rs, pdraw->pdstate);
            setGeomState(rs, pdraw->pgstate, pdraw->instance_start);
            pd->setNumInstances(pdraw->instance_count);
            if (pdraw->index_offset != rs.index_offset) {
                pd->setIndexOffset(pdraw->index_offset);
                rs.index_offset = pdraw->index_offset;
            }
            pd->drawIndexOffset(pdraw->index_start, pdraw->index_count);
            pd->setNumInstances(1);
            break;
        }
        case cDraw::CMD::T_DRAW_INSTANCED: {
            cDraw::CMD_DRAW_INSTANCED* pdraw = static_cast<cDraw::CMD_DRAW_INSTANCED*>(pcmd);
            setShaderStateOptimizeZero(rs, pdraw->psstate);
            setTargetState(rs, pdraw->ptstate);
            setDrawState(rs, pdraw->pdstate);
            setGeomState(rs, pdraw->pgstate, pdraw->instance_start);
            pd->setNumInstances(pdraw->instance_count);
            if (pdraw->vertex_start != rs.index_offset) {
                pd->setIndexOffset(pdraw->vertex_start);
                rs.index_offset = pdraw->vertex_start;
            }
            pd->drawIndexAuto(pdraw->vertex_count);
            pd->setNumInstances(1);
            break;
        }
        case cDraw::CMD::T_CLEAR: {
            cDraw::CMD_CLEAR* pclear = static_cast<cDraw::CMD_CLEAR*>(pcmd);
            cDraw::CMD_DRAW* pdraw = pclear->pdraw;
            setShaderStateOptimizeZero(rs, pdraw->psstate);
            setTargetState(rs, pdraw->ptstate);
            setDrawState(rs, pdraw->pdstate);
            setGeomState(rs, pdraw->pgstate, 0);
            if (pclear->flags & 0x30) {
                sce::Gnm::DbRenderControl dbRenderControl;
                dbRenderControl.init();
                if (pclear->flags & 0x10) {
                    dbRenderControl.setDepthClearEnable(true);
                }
                if (pclear->flags & 0x20) {
                    dbRenderControl.setStencilClearEnable(true);
                }
                pd->setDbRenderControl(dbRenderControl);
            }
            if (pclear->flags & 0x10) {
                pd->setDepthClearValue(pclear->depth);
            }
            if (pclear->flags & 0x20) {
                pd->setStencilClearValue(pclear->stencil);
            }
            if (pdraw->vertex_start != rs.index_offset) {
                pd->setIndexOffset(pdraw->vertex_start);
                rs.index_offset = pdraw->vertex_start;
            }
            pd->drawIndexAuto(pdraw->vertex_count);
            if (pclear->flags & 0x30) {
                sce::Gnm::DbRenderControl dbRenderControl;
                dbRenderControl.init();
                pd->setDbRenderControl(dbRenderControl);
            }
            break;
        }
        case cDraw::CMD::T_RESOLVE: {
            cDraw::CMD_RESOLVE* prv = static_cast<cDraw::CMD_RESOLVE*>(pcmd);
            cDraw::CMD_DRAW* pdraw = prv->pdraw;
            cDraw::TAG* pnext_tag = getNextTag(rs);
            if (pnext_tag != nullptr && pnext_tag->pcmd->type == cDraw::CMD::T_RESOLVE) {
                const cDraw::CMD_RESOLVE* prv2 = static_cast<const cDraw::CMD_RESOLVE*>(pnext_tag->pcmd);
                if (prv->dest == prv2->dest && prv->flags == prv2->flags && prv2->src == prv->src && prv->ptarget == prv2->ptarget) {
                    nextTag(rs);
                }
            }
            setShaderStateOptimizeZero(rs, pdraw->psstate);
            setTargetState(rs, pdraw->ptstate);
            setDrawState(rs, pdraw->pdstate);
            setGeomState(rs, pdraw->pgstate, 0);
            if (pdraw->vertex_start != rs.index_offset) {
                pd->setIndexOffset(pdraw->vertex_start);
                rs.index_offset = pdraw->vertex_start;
            }
            pd->drawIndexAuto(pdraw->vertex_count);
            break;
        }
        case cDraw::CMD::T_BRANCH: {
            cDraw::CMD_BRANCH* pbranch = static_cast<cDraw::CMD_BRANCH*>(pcmd);
            setBranch(rs, pbranch);
            break;
        }
        default:
            break;
        }
    }
}

void sRender::endRendering() {
    nDraw::HDeviceContext pd;
    if (mParallelRenderingActive[mWbFlag ^ 1u]) {
        pd = &mParallelExecuteContext[mParallelExecuteNumActive[mWbFlag ^ 1u] - 1].mpRenderContext->context;
        u64 wait_bit = 0;
        for (u32 i = 1; i < mParallelExecuteNumActive[mWbFlag ^ 1u]; i++) {
            u64 end_bit = 1;
            end_bit <<= i * 2 + 1;
            wait_bit |= end_bit;
        }
        s32 ret = sceKernelWaitEventFlag(mParallelExecuteEventFlag, wait_bit, SCE_KERNEL_EVF_WAITMODE_AND | SCE_KERNEL_EVF_WAITMODE_CLEAR_ALL, nullptr, nullptr);
    } else {
        pd = &mParallelExecuteContext[0].mpRenderContext->context;
    }
    pd->m_dcb.writeAtEndOfPipe(sce::Gnm::kEopFlushCbDbCaches, sce::Gnm::kEventWriteDestMemory, mpTimestampEnd, sce::Gnm::kEventWriteSourceGpuCoreClockCounter, 0, sce::Gnm::kCacheActionNone, sce::Gnm::kCachePolicyLru);
    pd->writeAtEndOfPipeWithInterrupt(sce::Gnm::kEopFlushCbDbCaches, sce::Gnm::kEventWriteDestMemory, mpDrawSyncLabel, sce::Gnm::kEventWriteSource32BitsImmediate, mFrameCount, sce::Gnm::kCacheActionNone, sce::Gnm::kCachePolicyLru);
}

__attribute__((weak)) void sRender::begin() {
    DDON_STUB("sRender::begin")
    /* stub */
}

__attribute__((weak)) void sRender::end() {
    DDON_STUB("sRender::end")
    /* stub */
}

void sRender::endProtect() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    unsigned int v5_3;
    if (mProtectResourceNum == 0) {
        v5_3 = 0;
    } else {
        u32 v0_0 = mProtectResourceNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mpProtectResources[i0_3]->mRefFrame >= (nDraw::Resource::mRenderFrame)) {
                v1_0 = v0_0;
            } else {
                if (mpProtectResources[i0_3] != nullptr) {
                    delete mpProtectResources[i0_3];
                }
                mpProtectResources[i0_3] = nullptr;
                v1_0 = mProtectResourceNum;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 == 0) {
            v5_3 = 0;
        } else {
            u32 v3_0 = v1_0;
            unsigned int i3_1 = 0;
            unsigned int i3_3 = 0;
            u32 v4_0;
            unsigned int v4_2;
            for (;;) {
                if (mpProtectResources[i3_1] == nullptr) {
                    v4_0 = v3_0;
                    v4_2 = i3_3;
                } else {
                    mpProtectResources[i3_3] = mpProtectResources[i3_1];
                    v4_0 = mProtectResourceNum;
                    v4_2 = i3_3 + 1u;
                }
                if ((i3_1 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_1 += 1u;
                    i3_3 = v4_2;
                } else {
                    v5_3 = v4_2;
                    break;
                }
            }
        }
    }
    mProtectResourceNum = v5_3;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sRender::finishScreenShot() {
    if (mSSTrigger != 0 && mpScreenShotTexture != nullptr) {
        switch (mSSState) {
        case SS_EXECUTE:
            mSSState = SS_RESOLVE;
            break;
        case SS_RESOLVE: {
            SceJpegEncCreateParam param = { sizeof(param), SCE_JPEG_ENC_ATTRIBUTE_NONE };
            s32 encoder_req_size = sceJpegEncQueryMemorySize(&param);
            void* encoder_memory = MtMemory::mpAllocatorType[MtMemoryAllocator::TEMPORARY]->memAlloc(encoder_req_size, 16);
            mJpgBuffer = MtMemory::mpAllocatorType[MtMemoryAllocator::TEMPORARY]->memAlloc(0x100000, 16);
            SceJpegEncHandle handle;
            sceJpegEncCreate(&param, encoder_memory, encoder_req_size, &handle);
            SceJpegEncEncodeParam encode_parameter;
            nDraw::MAPPED_TEXTURE lr = mpScreenShotTexture->map(0, nDraw::MAP_READ, nullptr);
            encode_parameter.imageMemAddr = lr.pdata;
            encode_parameter.jpegMemAddr = mJpgBuffer;
            encode_parameter.imageMemSize = mpScreenShotTexture->getBufferSize();
            encode_parameter.jpegMemSize = 0x100000;
            encode_parameter.imageWidth = mpScreenShotTexture->getWidth();
            encode_parameter.imageHeight = mpScreenShotTexture->getHeight();
            encode_parameter.imagePitch = lr.pitch;
            encode_parameter.pixelFormat = SCE_JPEG_ENC_PIXEL_FORMAT_B8G8R8A8;
            encode_parameter.encodeMode = SCE_JPEG_ENC_ENCODE_MODE_NORMAL;
            encode_parameter.colorSpace = SCE_JPEG_ENC_COLOR_SPACE_YCC;
            encode_parameter.samplingType = SCE_JPEG_ENC_SAMPLING_TYPE_422;
            encode_parameter.compressionRatio = 50;
            encode_parameter.restartInterval = 0;
            SceJpegEncOutputInfo output_info;
            sceJpegEncEncode(handle, &encode_parameter, &output_info);
            mpScreenShotTexture->unmap(0);
            if (output_info.processedHeight == mpScreenShotTexture->getHeight()) {
                mSSState = SS_SUCCESS;
                mSSResult = SCREENSHOT_OK;
                mJpgBufferSize = output_info.dataSize;
            } else {
                mSSState = SS_NONE;
                mSSResult = SCREENSHOT_FAILED;
            }
            sceJpegEncDelete(handle);
            MtMemory::mpAllocatorType[MtMemoryAllocator::TEMPORARY]->memFree(encoder_memory);
            if (mpScreenShotTexture != nullptr) {
                mpScreenShotTexture->release();
                mpScreenShotTexture = nullptr;
            }
            sceAtomicDecrement32(&mSSTrigger);
            break;
        }
        default:
            break;
        }
    }
}

void sRender::createMenu(MtPropertyList& s) {
}

void sRender::reset() {
    if (mRendering) {
        end();
    }
    for (u32 i = 0; i < 2; i++) {
        mpDrawTags[i] = nullptr;
        mDrawTagNum[i] = 0;
    }
    mDrawTotalTagNum = 0;
    for (u32 i = 0; i < 5; i++) {
        mParallelExecuteContext[i].mTagNum = 0;
        mParallelExecuteContext[i].mpTag = nullptr;
    }
    lock();
    for (u32 i = 0; i < mProtectResourceNum; i++) {
        if (mpProtectResources[i] != nullptr) {
            delete mpProtectResources[i];
        }
        mpProtectResources[i] = nullptr;
    }
    mProtectResourceNum = 0;
    unlock();
    endProtect();
    endProtect();
    mIsSubmit = false;
    mIsDisableSubmit = true;
}

void sRender::setup() {
}

f32 sRender::getRenderFps() {
    if (mRenderTime != 0) {
        return static_cast<float>(1.0 / (1.25e-9 * static_cast<double>(mRenderTime)));
    } else {
        return 0.01f;
    }
}

void sRender::initRenderState(sRender::RENDER_STATE& rs, u32 parallelNo) {
        memset(static_cast<void*>(&rs), 0, sizeof(rs));
    
        rs.pdevice = &mParallelExecuteContext[parallelNo].mpRenderContext->context;
        rs.cs[0].ptag = mParallelExecuteContext[parallelNo].mpTag;
        rs.cs[0].ptag_end = rs.cs[0].ptag + mParallelExecuteContext[parallelNo].mTagNum;
    
        const bool is_first = parallelNo == 0;
        if (is_first) {
            rs.pdevice->m_dcb.setPrimitiveResetIndexEnable(true);
            rs.pdevice->m_dcb.setPrimitiveResetIndex(0xffffu);
            rs.pdevice->m_dcb.setClipControl(mClipControl);
        }
    
        rs.index_offset = 0;
        rs.pdevice->m_dcb.setIndexOffset(0);
    
        rs.index_offset = 0;
        rs.wait_addr_pt = 0;
        rs.wait_addr[3] = 0;
        rs.wait_addr[2] = 0;
        rs.wait_addr[1] = 0;
        rs.wait_addr[0] = 0;
        rs.pdevice->m_dcb.setIndexOffset(0);
}

__attribute__((weak)) void sRender::setTargetState(sRender::RENDER_STATE& rs, cDraw::TARGET_STATE* pts) {
    DDON_STUB("sRender::setTargetState")
    /* stub */
}

void sRender::setViewports(sRender::RENDER_STATE& rs, u32 num, const MtRect* prects) {
    nDraw::HDeviceContext pd = rs.pdevice;
    const f32 zscale = 1.0f;
    const f32 zoffset = 0.0f;
    s32 left = prects[0].l;
    s32 right = prects[0].r;
    s32 top = prects[0].t;
    s32 bottom = prects[0].b;
    s32 width = right - left;
    s32 height = bottom - top;
    f32 scale[3] = { width * 0.5f, height * -0.5f, zscale };
    f32 offset[3] = { left + width * 0.5f, top + height * 0.5f, zoffset };
    pd->setViewport(0, 0.0f, 1.0f, scale, offset);
    for (u32 i = 1; i < num; i++) {
        s32 l = prects[i].l;
        s32 r = prects[i].r;
        s32 t = prects[i].t;
        s32 b = prects[i].b;
        s32 w = r - l;
        s32 h = b - t;
        f32 scl[3] = { w * 0.5f, h * -0.5f, zscale };
        f32 ofs[3] = { l + w * 0.5f, t + h * 0.5f, zoffset };
        pd->setViewport(i, 0.0f, 1.0f, scl, ofs);
    }
    sce::Gnm::ViewportTransformControl vpc;
    vpc.init();
    vpc.setPassThroughEnable(false);
    pd->setViewportTransformControl(vpc);
    s32 hwOffsetX = static_cast<s32>(floorf(offset[0] / 16.0f + 0.5f));
    s32 hwOffsetY = static_cast<s32>(floorf(offset[1] / 16.0f + 0.5f));
    hwOffsetX = (hwOffsetX + 3) & ~3;
    hwOffsetY = (hwOffsetY + 3) & ~3;
    pd->setHardwareScreenOffset(hwOffsetX, hwOffsetY);
    f32 hwMin = -32768.0f;
    f32 hwMax = 32767.9961f;
    f32 gbMaxX = std::min(hwMax - fabsf(scale[0]) - offset[0] + hwOffsetX * 16, -fabsf(scale[0]) + offset[0] - hwOffsetX * 16 - hwMin);
    f32 gbMaxY = std::min(hwMax - fabsf(scale[1]) - offset[1] + hwOffsetY * 16, -fabsf(scale[1]) + offset[1] - hwOffsetY * 16 - hwMin);
    f32 gbHorizontalClipAdjust = gbMaxX / fabsf(scale[0]);
    f32 gbVerticalClipAdjust = gbMaxY / fabsf(scale[1]);
    pd->setGuardBands(gbHorizontalClipAdjust, gbVerticalClipAdjust, 1.0f, 1.0f);
}

void sRender::setDrawState(sRender::RENDER_STATE& rs, cDraw::DRAW_STATE* pds) {
    if (rs.pdstate == pds) {
        return;
    }
    nDraw::HDeviceContext pd = rs.pdevice;
    if (rs.pblend != pds->pbstate) {
        if (rs.pdstate == nullptr || rs.pblend == nullptr) {
            const nDraw::BlendState::BLEND_STATES* ps = pds->pbstate->getHandle();
            pd->setBlendControl(0, ps->blendControl);
            pd->setRenderTargetMask(ps->renderTargetMask);
            pd->setAlphaToMaskControl(ps->alphaToMaskControl);
            const MtColorF colorf(pds->blendfactor);
            pd->setBlendColor(colorf.r, colorf.g, colorf.b, colorf.a);
        } else {
            if (rs.pblend->getCRC() != pds->pbstate->getCRC()) {
                const nDraw::BlendState::BLEND_STATES* ps = pds->pbstate->getHandle();
                pd->setBlendControl(0, ps->blendControl);
                pd->setRenderTargetMask(ps->renderTargetMask);
                pd->setAlphaToMaskControl(ps->alphaToMaskControl);
            }
            if (pds->blendfactor != rs.pdstate->blendfactor) {
                const MtColorF colorf(pds->blendfactor);
                pd->setBlendColor(colorf.r, colorf.g, colorf.b, colorf.a);
            }
        }
        rs.pblend = pds->pbstate;
    }
    if (rs.pdepthstencil != pds->pdstate || (rs.pdstate != nullptr && rs.pdstate->stencilref != pds->stencilref)) {
        if (rs.pdstate == nullptr || rs.pdepthstencil == nullptr) {
            const nDraw::DepthStencilState::DEPTHSTENCIL_STATES* ps = pds->pdstate->getHandle();
            pd->setDepthStencilControl(ps->dsControl);
            sce::Gnm::StencilControl sc = ps->sControl;
            sc.m_testVal = pds->stencilref;
            sc.m_opVal = pds->stencilref;
            pd->setStencil(sc);
            pd->setStencilOpControl(ps->sOpControl);
        } else if (rs.pdepthstencil->getCRC() != pds->pdstate->getCRC() || rs.pdstate->stencilref != pds->stencilref) {
            const nDraw::DepthStencilState::DEPTHSTENCIL_STATES* ps = pds->pdstate->getHandle();
            pd->setDepthStencilControl(ps->dsControl);
            sce::Gnm::StencilControl sc = ps->sControl;
            sc.m_testVal = pds->stencilref;
            sc.m_opVal = pds->stencilref;
            pd->setStencil(sc);
            pd->setStencilOpControl(ps->sOpControl);
        }
        rs.pdepthstencil = pds->pdstate;
    }
    if (rs.prasterizer != pds->prstate || (rs.pdstate != nullptr && rs.pdstate->clockwise != pds->clockwise)) {
        if (rs.pdstate == nullptr || rs.prasterizer == nullptr) {
            const nDraw::RasterizerState::RASTERIZER_STATES* ps = pds->prstate->getHandle(pds->clockwise);
            pd->setPrimitiveSetup(ps->primSetup);
            pd->setScanModeControl(ps->msaa, ps->scissor);
            pd->setPolygonOffsetZFormat(sce::Gnm::kZFormat32Float);
            pd->setPolygonOffsetFront(ps->poFrontScale, ps->poFrontOffset);
            pd->setPolygonOffsetBack(ps->poBackScale, ps->poBackOffset);
            pd->setPolygonOffsetClamp(ps->poClamp);
        } else if (rs.pdstate->clockwise != pds->clockwise || rs.prasterizer->getCRC() != pds->prstate->getCRC()) {
            const nDraw::RasterizerState::RASTERIZER_STATES* ps = pds->prstate->getHandle(pds->clockwise);
            pd->setPrimitiveSetup(ps->primSetup);
            pd->setScanModeControl(ps->msaa, ps->scissor);
            pd->setPolygonOffsetZFormat(sce::Gnm::kZFormat32Float);
            pd->setPolygonOffsetFront(ps->poFrontScale, ps->poFrontOffset);
            pd->setPolygonOffsetBack(ps->poBackScale, ps->poBackOffset);
            pd->setPolygonOffsetClamp(ps->poClamp);
        }
        rs.prasterizer = pds->prstate;
    }
    rs.pdstate = pds;
}

void sRender::setGeomState(sRender::RENDER_STATE& rs, cDraw::GEOM_STATE* pgs, u32 start) {
    nDraw::HDeviceContext pd = rs.pdevice;
    nDraw::HIndexBuffer pibuf = pgs->pibuf != nullptr ? pgs->pibuf->getBufferPointer() : nullptr;
    if (rs.pibuf != pibuf) {
        rs.pibuf = pibuf;
        if (pibuf != nullptr) {
            u32 ibufSize = pgs->pibuf->getBufferSize();
            pd->setIndexBuffer(pibuf);
            pd->setIndexCount(ibufSize / sizeof(u16));
            pd->setIndexSize(sce::Gnm::kIndexSize16);
        }
    }
    nDraw::HVertexBuffer pvbuf = pgs->pvbuf[0] != nullptr ? pgs->pvbuf[0]->getBufferPointer() : nullptr;
    rs.pvbuf[0] = pvbuf;
    sce::Gnm::Buffer vertexBuffer[16];
    memset(vertexBuffer, 0, sizeof(vertexBuffer));
    nDraw::HInputLayout playout = rs.playout;
    if (playout != nullptr) {
        nDraw::VertexBuffer* vbTbl[4];
        u32 elementCount[4];
        for (u32 i = 0; i < 4; i++) {
            vbTbl[i] = pgs->pvbuf[i];
            if (pgs->pvbuf[i] != nullptr) {
                elementCount[i] = (pgs->pvbuf[i]->getBufferSize() - pgs->offset[i]) / pgs->stride[i];
            } else {
                elementCount[i] = 0;
            }
        }
        for (u32 i = 0; i < playout->num; i++) {
            u32 slot = playout->layouts[i].slot;
            u32 instance_ofs = playout->layouts[i].instance ? start * pgs->stride[slot] : 0;
            void* ptr = static_cast<u8*>(vbTbl[slot]->getBufferPointer()) + pgs->offset[slot] + playout->layouts[i].offset + instance_ofs;
            vertexBuffer[i].initAsVertexBuffer(ptr, playout->layouts[i].format, pgs->stride[slot], elementCount[slot]);
        }
        if (rs.psstate->pshader->pvs->getEsCode() != nullptr) {
            pd->setVertexBuffers(sce::Gnm::kShaderStageEs, 0, playout->num, vertexBuffer);
        } else {
            pd->setVertexBuffers(sce::Gnm::kShaderStageVs, 0, playout->num, vertexBuffer);
        }
    }
    rs.pgstate = pgs;
}

bool sRender::findWaitAddr(sRender::RENDER_STATE& rs, u32 addr) {
    bool ret = false;
    for (u32 i = 0; i < 4; i++) {
        if (rs.wait_addr[i] == addr) {
            ret = true;
            break;
        }
    }
    return ret;
}

void sRender::addWaitAddr(sRender::RENDER_STATE& rs, u32 addr) {
    rs.wait_addr[rs.wait_addr_pt] = addr;
    rs.wait_addr_pt = (rs.wait_addr_pt + 1u) & 3u;
}

f32 sRender::getAdjustAspectRate() {
    return 1.0f;
}

void* sRender::allocDrawBuffer(u32 size) {
    s32 pt = sceAtomicAdd32(&mDrawBufferPt, size);
    if (size + pt >= mDrawBufferSize) {
        return nullptr;
    }
    return &mpDrawBuffer[mFrameCount % 3][pt];
}

void* sRender::allocVertexBuffer(u32 size) {
    s32 pt = sceAtomicAdd32(&mTempVertexBufPt, size);
    if (size + pt >= mTempVertexBufSize) {
        return nullptr;
    }
    return &mpTempVertexBufTop[pt];
}

void* sRender::allocIndexBuffer(u32 size) {
    s32 pt = sceAtomicAdd32(&mTempIndexBufPt, size);
    if (size + pt >= mTempIndexBufSize) {
        return nullptr;
    }
    return &mpTempIndexBufTop[pt];
}

void sRender::addProtectResource(nDraw::Resource* pres) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 t0 = mProtectResourceNum;
        mProtectResourceNum = t0 + 1u;
        mpProtectResources[t0] = pres;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        u32 t0 = mProtectResourceNum;
        mProtectResourceNum = t0 + 1u;
        mpProtectResources[t0] = pres;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

nDraw::Texture* sRender::addScratchTexture(MT_CTSTR pool, MT_CTSTR name, nDraw::Texture* ptex, u32* poffset) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 t0 = mScratchTextureNum;
        mScratchTextureNum = t0 + 1u;
        mpScratchTextures[t0].ptex = ptex;
        ptex->registerScratchTexture();
        mpScratchTextures[t0].pool = pool;
        mpScratchTextures[t0].name = name;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (poffset != nullptr) {
            *poffset = 0;
        }
        return nullptr;
    } else {
        u32 t0 = mScratchTextureNum;
        mScratchTextureNum = t0 + 1u;
        mpScratchTextures[t0].ptex = ptex;
        ptex->registerScratchTexture();
        mpScratchTextures[t0].pool = pool;
        mpScratchTextures[t0].name = name;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (poffset != nullptr) {
            *poffset = 0;
        }
        return nullptr;
    }
}

bool sRender::isCommandBuffer(void* ptr) {
    if (ptr >= mpDrawBuffer[0] && ptr < mpDrawBuffer[0] + mDrawBufferSize) {
        return true;
    }
    if (ptr >= mpDrawBuffer[1] && ptr < mpDrawBuffer[1] + mDrawBufferSize) {
        return true;
    }
    if (ptr >= mpDrawBuffer[2] && ptr < mpDrawBuffer[2] + mDrawBufferSize) {
        return true;
    }
    return false;
}

void sRender::removeScratchTexture(nDraw::Texture* ptex) {
    lock();
    u32 n = mScratchTextureNum;
    for (u32 i = 0; i < n; i++) {
        SCRATCH_INFO* pinfo = &mpScratchTextures[i];
        if (pinfo->ptex == ptex) {
            ptex->unregisterScratchTexture();
            for (u32 j = i; j < n - 1; j++) {
                mpScratchTextures[j] = mpScratchTextures[j + 1];
            }
            mScratchTextureNum--;
            unlock();
            return;
        }
    }
    unlock();
}

void sRender::setSceneAttribute(u32 v) {
    if (mSceneAttribute == v) {
        return;
    }
    mSceneAttribute = v;
    mDeviceReset = mDeviceReset | 64u;
}

void sRender::setDeferredLightingTransparentType(nDraw::DEFERRED_LIGHTING_TRANSPARENT_TYPE type) {
    if (mDeferredLightingTransparentType == type) {
        return;
    }
    mDeferredLightingTransparentType = type;
    mDeviceReset = mDeviceReset | 64u;
}

void sRender::beforeMove() {
    (sUnit::mpInstance)->sUnit::resetDrawCommandCacheCount();
    (sUnit::mpInstance)->sUnit::updateDrawCommandCache();
}

void sRender::move() {
    if (mDeviceReset) {
        return;
    }
    sShader2::getInstance()->move();
    mTempVertexBufPt = 0;
    mTempIndexBufPt = 0;
    mDrawBufferPt = 0;
    mTempVertexBufSize -= 0x20000;
    mTempIndexBufSize -= 0x20000;
    mDrawBufferSize -= 0x20000;
    cDraw* pdraw = &mDraw;
    pdraw->beginCommand(mDrawTagBuffer[mWbFlag], 262144);
    sScene::getInstance()->setup(pdraw);
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(0);
    pdraw->setDrawView(nDraw::VIEW_COMMON);
    pdraw->beginBranch(nDraw::MODE_DEFAULT, "Common");
    sUnit::getInstance()->draw(pdraw);
    pdraw->endBranch();
    sCamera::getInstance()->draw(pdraw, mpPrimaryScene, 0);
    if (mTempVertexBufPt > static_cast<s32>(mTempVertexBufSize)) {
        mTempVertexBufPt = mTempVertexBufSize;
    }
    if (mTempIndexBufPt > static_cast<s32>(mTempIndexBufSize)) {
        mTempIndexBufPt = mTempIndexBufSize;
    }
    if (mDrawBufferPt > static_cast<s32>(mDrawBufferSize)) {
        mDrawBufferPt = mDrawBufferSize;
    }
    mTempVertexBufSize += 0x20000;
    mTempIndexBufSize += 0x20000;
    mDrawBufferSize += 0x20000;
    pdraw->setDrawPass(nDraw::PASS_END, false);
    pdraw->setDrawPriority(0);
    pdraw->setRenderTarget(mpPrimaryScene->getRenderTargetView(nDraw::PASS_END, 0), mpPrimaryScene->getDepthStencilView(nDraw::PASS_END), 0, 0);
    sCamera::getInstance()->clearBlank(pdraw, MtRect(getScreenSize()));
    pdraw->setViewport(MtRect(getScreenSize()));
    updateFrameCache(pdraw);
    pdraw->beginBranch(nDraw::MODE_DEFAULT, "Overlay");
    pdraw->setDrawView(nDraw::VIEW_OVERLAY);
    sUnit::getInstance()->draw(pdraw);
    pdraw->endBranch();
    pdraw->beginBranch(nDraw::MODE_DEFAULT, "SysMenu");
    nPrim::beginBranch(pdraw, nullptr, 0, true);
    sToolBase::getInstance()->drawSysMenu(pdraw);
    nPrim::endBranch(pdraw, nullptr, 0);
    pdraw->endBranch();
    if (mSSTrigger && mSSState == SS_WAITING && mpScreenShotTexture != nullptr) {
        pdraw->resolve(mpScreenShotTexture, 0, 0);
        mSSState = SS_EXECUTE;
    }
    drawBackBuffer(pdraw, 0);
    mDrawTagNum[mWbFlag] = pdraw->endCommand();
    mpDrawTags[mWbFlag] = pdraw->getTags();
    mDrawTotalTagNum = pdraw->getTotalTagNum();
    cDraw::TAG* ptag = mpDrawTags[mWbFlag];
    u32 tag_num = mDrawTagNum[mWbFlag];
    cDraw::TAG* pserial_tags = mDrawTagBufferSerial[mWbFlag];
    u32 serial_tag_num = serializeTagsRecursive(0, pserial_tags, 262144, ptag, tag_num);
    if (mParallelRenderingActive[mWbFlag]) {
        u32 t0 = serial_tag_num / mParallelExecuteNumActive[mWbFlag];
        for (u32 i = 0; i < mParallelExecuteNumActive[mWbFlag]; i++) {
            const bool t1 = i < mParallelExecuteNumActive[mWbFlag] - 1;
            mParallelExecuteContext[i].mpTag = pserial_tags;
            mParallelExecuteContext[i].mTagNum = t1 ? t0 : serial_tag_num;
            pserial_tags += t0;
            serial_tag_num -= t0;
        }
    } else {
        mParallelExecuteContext[0].mpTag = pserial_tags;
        mParallelExecuteContext[0].mTagNum = serial_tag_num;
    }
    sUnit::getInstance()->calcDrawCommandCacheRate();
}

void sRender::updateFrameCache(cDraw* pdraw) {
    MtSize sz = mScreenSize;
    if (mFrameCacheState == FRAME_CACHE_SETUP) {
        mFrameCacheState = FRAME_CACHE_KEEP;
        pdraw->resolve(mpFrameCacheBuffer, 0, 0);
        pdraw->pushContext(false);
        pdraw->setRenderTarget(mpFrameCacheBuffer->getRenderTargetView(0), nullptr, 0, 0);
        MtRect rectvp(0, 0, sz.w, sz.h);
        pdraw->setTexture(0x0af34338, mpPrimaryScene->mpRTView[nDraw::PASS_END][0]->getRenderTargetView(0)->mpTexture);
        pdraw->setTechnique(0xa583bb13, 0, 0);
        pdraw->setBlendState(0x185, MtColor::White);
        pdraw->setDepthStencilState(0x1b8, 0);
        pdraw->setRasterizerState(0x1d1);
        pdraw->setSamplerState(0x40e, 0x40e);
        copyRegion(pdraw, rectvp, rectvp, sz, false, false);
        pdraw->popContext(false);
    }
}

void sRender::drawBackBuffer(cDraw* pdraw, u32 display_no) {
    MtSize sz = mScreenSize;
    pdraw->setRenderTarget(mpBackBuffer->getRenderTargetView(0), nullptr, 0, 0);
    pdraw->setDrawPriority(0x7ffffff);
    pdraw->setTexture(0x0af34338, mpPrimaryScene->getRenderTargetView(nDraw::PASS_END, 0)->getTexture());
    pdraw->setSamplerState(0x40e, 0x40e);
    pdraw->setTechnique(0xa583bb13, 0, 0);
    pdraw->setBlendState(0x185, MtColor::White);
    copyRegion(pdraw, MtRect(sz), MtRect(sz), sz, false, false);
}

MtUI* sRender::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sRender::setScaleMode(u32 scaleMode) {
    mScaleMode = scaleMode;
}

void sRender::setPresentInterval(u32 interval) {
}

void sRender::setPresentThreshold(u32 t) {
}

u32 sRender::getPresentInterval() {
    return mPresentInterval;
}

u32 sRender::getPresentThreshold() {
    return mPresentThreshold;
}

void sRender::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RenderFps", reinterpret_cast<MT_MFUNC>(&::sRender::getRenderFps), reinterpret_cast<MT_MFUNC>(&::sRender::setRenderFps), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "PresentInterval", reinterpret_cast<MT_MFUNC>(&::sRender::getPresentInterval), reinterpret_cast<MT_MFUNC>(&::sRender::setPresentInterval), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "PresentThreshold", reinterpret_cast<MT_MFUNC>(&::sRender::getPresentThreshold), reinterpret_cast<MT_MFUNC>(&::sRender::setPresentThreshold), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mPresentRect", &mPresentRect, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ScaleMode", reinterpret_cast<MT_MFUNC>(&::sRender::getScaleMode), reinterpret_cast<MT_MFUNC>(&::sRender::setScaleMode), 384u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Gamma", reinterpret_cast<MT_MFUNC>(&::sRender::getDACGamma), reinterpret_cast<MT_MFUNC>(&::sRender::setDACGamma), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSRGBEnable", &mSRGBEnable, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisplaySize", &mDisplaySize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBackBufferSize", &mBackBufferSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrameSkip", &mFrameSkip, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScreenSize", &mScreenSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "HDREmphasis", reinterpret_cast<MT_MFUNC>(&::sRender::getHDREmphasis), reinterpret_cast<MT_MFUNC>(&::sRender::setHDREmphasis), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "HalfLambertBlendCoeff", reinterpret_cast<MT_MFUNC>(&::sRender::getHalfLambertBlendCoeff), reinterpret_cast<MT_MFUNC>(&::sRender::setHalfLambertBlendCoeff), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SceneAttribute", reinterpret_cast<MT_MFUNC>(&::sRender::getSceneAttribute), reinterpret_cast<MT_MFUNC>(&::sRender::setSceneAttribute), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeferredLightingHybridLighting", &mDeferredLightingHybridLighting, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDeferredLightingForcedForwardRendering", &mDeferredLightingForcedForwardRendering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "DeferredLightingNormalType", reinterpret_cast<MT_MFUNC>(&::sRender::getDeferredLightingNormalEncodeType), reinterpret_cast<MT_MFUNC>(&::sRender::setDeferredLightingNormalEncodeType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "DeferredLightingTransparentType", reinterpret_cast<MT_MFUNC>(&::sRender::getDeferredLightingTransparentType), reinterpret_cast<MT_MFUNC>(&::sRender::setDeferredLightingTransparentType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeferredLightingDiffuseLuminanceThreshold", &mDeferredLightingDiffuseLuminanceThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDeferredLightingFadeOutLighting", &mDeferredLightingFadeOutLighting, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "DeferredLightingFadeOutLightinDistance", reinterpret_cast<MT_MFUNC>(&::sRender::getDeferredLightingFadeOutLightingDistance), reinterpret_cast<MT_MFUNC>(&::sRender::setDeferredLightingFadeOutLightingDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeferredLightingLodThreshold", &mDeferredLightingLodThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTangentRendering", &mTangentRendering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDraw", static_cast<MtObject*>(&mDraw), 2050u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawBufferPt", &mDrawBufferPt, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawBufferSize", &mDrawBufferSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTempVertexBufPt", &mTempVertexBufPt, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTempVertexBufSize", &mTempVertexBufSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTempIndexBufPt", &mTempIndexBufPt, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTempIndexBufSize", &mTempIndexBufSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDynamicTrans", &mDynamicTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParallelTrans", &mParallelTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParallelRendering", &mParallelRendering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableRendering", &mDisableRendering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConnectDrawCall", &mConnectDrawCall, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParallelExecuteNum", &mParallelExecuteNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPersRate", &mPersRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSkinningBorder", &mSkinningBorder, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSkinningBorderEx", &mSkinningBorderEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFeatureLevel", reinterpret_cast<s32*>(&mFeatureLevel), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMipLODBias", &mMipLODBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpPrimaryScene", reinterpret_cast<MtObject* *>(&mpPrimaryScene), 2055u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFrameCacheBuffer", reinterpret_cast<MtObject* *>(&mpFrameCacheBuffer), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Begin Cache", static_cast<MT_MFUNC>(&::sRender::beginFrameCache), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "End Cache", static_cast<MT_MFUNC>(&::sRender::endFrameCache), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AmbientOcclusion", &mIsDrawFilterArray[0], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Bloom", &mIsDrawFilterArray[1], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Blur", &mIsDrawFilterArray[2], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Bokeh", &mIsDrawFilterArray[3], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ChromaticAberration", &mIsDrawFilterArray[4], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ColorCorrect", &mIsDrawFilterArray[5], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CrossFade", &mIsDrawFilterArray[6], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "DOF", &mIsDrawFilterArray[7], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "EdgeAntiAliasing", &mIsDrawFilterArray[8], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "FishEye", &mIsDrawFilterArray[9], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "GodRays", &mIsDrawFilterArray[10], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "HAZE", &mIsDrawFilterArray[11], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ImagePlane", &mIsDrawFilterArray[12], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "MotionBlur", &mIsDrawFilterArray[13], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Outline", &mIsDrawFilterArray[14], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "RadialBlur", &mIsDrawFilterArray[15], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "TangentBlur", &mIsDrawFilterArray[16], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "TVNoise", &mIsDrawFilterArray[17], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ToneMapControl", &mIsDrawFilterArray[18], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "VolumeNoise", &mIsDrawFilterArray[19], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ColorFog", &mIsDrawFogArray[0], 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightScatteringFog", &mIsDrawFogArray[1], 2u, 0u);
}

void sRender::setRenderFps(f32) {
}

static auto ddon_emit_0x01ba6ac0 __attribute__((used)) = &sRender::getScaleMode;

static auto ddon_emit_0x01ac9230 __attribute__((used)) = &sRender::getDACGamma;

static auto ddon_emit_0x01ac9240 __attribute__((used)) = &sRender::setDACGamma;

f32 sRender::getHDREmphasis() {
    return mpPrimaryScene->mHDREmphasis;
}

void sRender::setHDREmphasis(f32 v) {
    mpPrimaryScene->mHDREmphasis = v;
}

static auto ddon_emit_0x01ba6af0 __attribute__((used)) = &sRender::getHalfLambertBlendCoeff;

static auto ddon_emit_0x01ba6b00 __attribute__((used)) = &sRender::setHalfLambertBlendCoeff;

static auto ddon_emit_0x01ba6b10 __attribute__((used)) = &sRender::getSceneAttribute;

static auto ddon_emit_0x01ba6b20 __attribute__((used)) = &sRender::getDeferredLightingNormalEncodeType;

static auto ddon_emit_0x01ba6b30 __attribute__((used)) = &sRender::setDeferredLightingNormalEncodeType;

static auto ddon_emit_0x01ba6b40 __attribute__((used)) = &sRender::getDeferredLightingTransparentType;

static auto ddon_emit_0x01ba6b50 __attribute__((used)) = &sRender::getDeferredLightingFadeOutLightingDistance;

void sRender::setDeferredLightingFadeOutLightingDistance(f32 distance) {
    mDeferredLightingFadeOutLightingDistance = distance > 0.0f ? distance : mDeferredLightingFadeOutLightingDistance;
}

void sRender::beginFrameCache() {
    mFrameCacheState = FRAME_CACHE_SETUP;
}

void sRender::endFrameCache() {
    mFrameCacheState = FRAME_CACHE_NONE;
}

void sRender::drawFrameCache(cDraw* pdraw, const MtRect* pdrect, const MtRect* psrect) {
    if (mFrameCacheState != FRAME_CACHE_KEEP) {
        return;
    }
    pdraw->setFunction(0x40e, 0x40e);
    pdraw->setTechnique(0xa583bb13, 0, 0);
    MtSize sz = mScreenSize;
    MtRect srect = psrect ? *psrect : MtRect(sz);
    pdraw->setTexture(0x0af34338, mpFrameCacheBuffer);
    pdraw->setDepthStencilState(0x1b8, 0);
    pdraw->setRasterizerState(0x1c1);
    copyRegion(pdraw, *pdrect, srect, sz, false, false);
}

void sRender::copyRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size, bool duplicateFor3DStereo, bool drawBkBuf) {
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv;
    };
    f32 pixelofsx = 0.0f;
    f32 pixelofsy = 0.0f;
    f32 pixelofsw = 2.0f;
    f32 pixelofsh = 2.0f;
    // workaround
    pdraw->setInputLayout(0xabee5001, 0);
    f32 sl = static_cast<f32>(src_rect.l) / static_cast<f32>(src_size.w);
    f32 st = static_cast<f32>(src_rect.t) / static_cast<f32>(src_size.h);
    f32 sr = static_cast<f32>(src_rect.r) / static_cast<f32>(src_size.w);
    f32 sb = static_cast<f32>(src_rect.b) / static_cast<f32>(src_size.h);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->beginDraw();
    VERTEX* vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[0].uv = MtFloat2(sl, st);
        vertices[1].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy - pixelofsh);
        vertices[1].uv = MtFloat2(sl, sb);
        vertices[2].pos = MtFloat2(-1.0f + pixelofsx + pixelofsw, 1.0f + pixelofsy);
        vertices[2].uv = MtFloat2(sr, st);
        vertices[3].pos = MtFloat2(-1.0f + pixelofsx + pixelofsw, 1.0f + pixelofsy - pixelofsh);
        vertices[3].uv = MtFloat2(sr, sb);
    }
    pdraw->endDraw();
}

__attribute__((weak)) void sRender::makeMipMapSubLevel(cDraw* pdraw, nDraw::Texture* ptexture, nDraw::Texture* ptemp, SO_HANDLE func, bool clear_min_level, MtColor clear_color) {
    DDON_STUB("sRender::makeMipMapSubLevel")
    /* stub */
}

void* jpg_encoder_allocate(size_t size, void* user_data) {
    void* p = MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(size, 16);
    return p;
}

void jpg_encoder_deallocate(void* ptr, void* user_data) {
    MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(ptr);
}

void sRender::PhotoExportThread::execute(void* pcontext) {
    sRender::getInstance()->photoExportThreadMain(static_cast<EXPORT_THREAD_PARAM*>(pcontext));
}

s32 dataPresenFunc(void* * data, size_t* datasize, void* userdata) {
    *data = sRender::getInstance()->mExportParam.memory;
    *datasize = sRender::getInstance()->mExportParam.size;
    return -1;
}

void sRender::setPhotoExportTriggerFromMemory(void* pdata, u32 size) {
    if (mpExportThread != nullptr) {
        if (mpExportThread->getStatus() != MtThread::TERMINATED) {
            return;
        }
        if (mpExportThread != nullptr) {
            delete mpExportThread;
            mpExportThread = nullptr;
        }
    }
    mExportParam.type = EXPORT_MEMORY;
    mExportParam.memory = pdata;
    mExportParam.size = size;
    mExportParam.success = EXPORT_PROCESSED;
    mpExportThread = new (16u) PhotoExportThread(&mExportParam);
    mpExportThread->resume();
}

sRender::EXPORT_RESULT sRender::photoExportResult() {
    if ((mpExportThread != nullptr) && (mpExportThread->getStatus() != MtThread::TERMINATED)) {
        return EXPORT_PROCESSED;
    }
    return static_cast<EXPORT_RESULT>(mExportParam.success);
}

void sRender::setPhotoExportParam(MT_CTSTR photo_title, MT_CTSTR game_title, MT_CTSTR comment) {
    memset(static_cast<void*>(&mPhotoExportPhotoTitle[0]), 0, 3072ul);
    memcpy(static_cast<void*>(&mPhotoExportPhotoTitle[0]), static_cast<const void*>(photo_title), 1023ul);
    memcpy(static_cast<void*>(&mPhotoExportGameTitle[0]), static_cast<const void*>(game_title), 1023ul);
    memcpy(static_cast<void*>(&mPhotoExportComment[0]), static_cast<const void*>(comment), 1023ul);
}

bool sRender::beginScreenShot() {
    if ((sRender::mSSTrigger) != 0) {
        return false;
    } else {
        mpScreenShotTexture = nullptr;
        mJpgBuffer = nullptr;
        mJpgBufferSize = 0;
        mSSState = SS_NONE;
        return true;
    }
}

bool sRender::setScreenShotTrigger() {
    const s32 trigger = sceAtomicIncrement32(&mSSTrigger);
    if (trigger != 0) {
        sceAtomicDecrement32(&mSSTrigger);
        return false;
    }
    if (mpScreenShotTexture != nullptr) {
        mpScreenShotTexture->release();
        mpScreenShotTexture = nullptr;
    }
    u32 w = mScreenSize.w;
    u32 h = mScreenSize.h;
    mpScreenShotTexture = new (16u) nDraw::Texture(w, h, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_RENDERTARGET, 16, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    mSSState = SS_WAITING;
    mSSResult = SCREENSHOT_PROCESSING;
    return true;
}

sRender::SCREENSHOT_RESULT sRender::screenShotResult() {
    return mSSResult;
}

u32 sRender::getJpgSize() {
    if (mSSState == SS_SUCCESS) {
        return mJpgBufferSize;
    } else {
        return 0;
    }
}

u32 sRender::outputJpg(void* pout) {
    if (mSSState == SS_SUCCESS) {
        memcpy(pout, mJpgBuffer, mJpgBufferSize);
        return mJpgBufferSize;
    } else {
        return 0;
    }
}

bool sRender::endScreenShot() {
    if (mJpgBuffer != nullptr) {
        MtMemory::mpAllocatorType[7]->memFree(mJpgBuffer);
        mJpgBuffer = nullptr;
        mJpgBufferSize = 0;
    }
    mSSState = SS_NONE;
    return true;
}

void sRender::setRenderDetailControl(bool b) {
    if (!b) {
        mRenderDetail = 0;
    }
    mRenderDetailControlEnable = b;
}

const MtDTI& sRender::getDTI() const {
    return sRender::DTI;
}

bool sRender::isPossibleDrawFromDrawBuffer() {
    return true;
}

inline void sRender::createCaps() {
    memset(&mCaps, 0, sizeof(mCaps));
    mCaps.devicename = mCaps.name;
    mCaps.vtf = CAPS::VTF_MASK;
    mCaps.ps_version = 0x400;
    mCaps.vs_version = 0x400;
    mCaps.gamma = true;
    strcpy(mCaps.name, "SONY PlayStation4");
    mCaps.rtf = CAPS::RT_A8R8G8B8 | CAPS::RT_A16B16G16R16F | CAPS::RT_A2B10G10R10 | CAPS::RT_B10G11R11F;
}

inline nDraw::SCENE_DESC sRender::createSceneDesc() const {
    nDraw::SCENE_DESC desc;
    desc.width = mScreenSize.w;
    desc.height = mScreenSize.h;
    desc.hdr_type = mHDRType;
    desc.aa_type = mAntiAliasType;
    desc.scene_attr = mSceneAttribute | 0x40;
    desc.clear_color = 0xFF404040u;
    desc.dl_light = mDeferredLightingLightType;
    desc.dl_hdr = mDeferredLightingHDRType;
    desc.dl_transparent = mDeferredLightingTransparentType;
    return desc;
}

inline void sRender::photoExportThreadMain(sRender::EXPORT_THREAD_PARAM* th_param) {
    // workaround
    extern s32 dataPresenFunc(void** data, size_t* datasize, void* userdata);
    s32 export_id = ::sceContentExportStart();
    SceContentExportParam param;
    memset(&param, 0, sizeof(param));
    strcpy(param.contenttype, "image/jpeg");
    memcpy(param.title, mPhotoExportPhotoTitle, strlen(mPhotoExportPhotoTitle));
    memcpy(param.comment, mPhotoExportComment, strlen(mPhotoExportComment));
    u8 path[1024];
    s32 ret = ::sceContentExportFromData(export_id, &param, mExportParam.size, dataPresenFunc, nullptr, reinterpret_cast<char*>(path), sizeof(path));
    ::sceContentExportFinish(export_id);
    if (ret < 0) {
        th_param->success = EXPORT_FAILED;
    } else {
        th_param->success = EXPORT_OK;
    }
}

inline void sRender::setBranch(sRender::RENDER_STATE& rs, cDraw::CMD_BRANCH* pbranch) {
    // unproven
    rs.cs_pt++;
    rs.cs[rs.cs_pt].ptag = pbranch->tags;
    rs.cs[rs.cs_pt].ptag_end = &pbranch->tags[pbranch->tag_num];
    rs.cs[rs.cs_pt].name = pbranch->name;
}

inline s32 sRender::termVideoOut() {
    extern s32 videoOutClose(s32) __asm__("sceVideoOutClose");
    videoOutClose(mVideoOutHandle);
    for (u32 i = 0; i < DISPLAY_BUFFER_NUM; i++) {
        if (mpDisplayBuffers[i] != nullptr) {
            mpDisplayBuffers[i]->release();
            mpDisplayBuffers[i] = nullptr;
        }
    }
    return 0;
}

