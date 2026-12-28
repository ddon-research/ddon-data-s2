// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "nDrawMaterial.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCRC.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawRasterizerState.h"
#include "nDrawResource.h"
#include "nDrawSamplerState.h"
#include "nDrawScene.h"
#include "nDrawShader.h"
#include "nDrawTexture.h"
#include "sRender.h"
#include "sScene.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::Animation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::Animation::MyDTI nDraw::Animation::DTI("nDraw::Animation", &::nDraw::Resource::DTI, 40ul, 0u, 0u);

inline nDraw::CBuffer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::CBuffer::MyDTI nDraw::CBuffer::DTI("nDraw::CBuffer", &::nDraw::Resource::DTI, 56ul, 0u, 0u);

inline nDraw::CBufferSystem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::CBufferSystem::MyDTI nDraw::CBufferSystem::DTI("nDraw::CBufferSystem", &::nDraw::Resource::DTI, 40ul, 0u, 0u);

inline nDraw::Material::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::Material::MyDTI nDraw::Material::DTI("nDraw::Material", &::nDraw::Resource::DTI, 208ul, 0u, 0u);

MtObject* nDraw::Animation::MyDTI::newInstance() const {
    return new (16u) nDraw::Animation(nullptr);
}

void* nDraw::Animation::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::Animation::DTI)->memAlloc(sz, align, ::nDraw::Animation::DTI.mID);
}

inline u32 nDraw::Animation::getAnimationNum() const {
    return this->mpList->animation_num;
}

inline void* nDraw::Animation::allocBuf(BUFSTATE& bs, u32 size) {
    if (size == 0) {
        return nullptr;
    }
    void* p = bs.pbuf + bs.pt;
    bs.pt += size;
    return p;
}

inline void* nDraw::CBufferSystem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::CBufferSystem::DTI)->memAlloc(sz, align, ::nDraw::CBufferSystem::DTI.getID());
}

inline nDraw::CBufferSystem::CBufferSystem(const nDraw::Animation* panm, SO_HANDLE* vdcb, u32 vdcb_num) : mAnimation(nullptr), mVertexDisplacement(nullptr) {
    generate(panm, vdcb, vdcb_num);
}

nDraw::Animation::Animation(const nDraw::Animation::ANIMATION_LIST* list) {
    u32 bufsize = 0;
    void* pbuf = nullptr;
    ANIMATION_LIST* plist = nullptr;
    if (list != nullptr) {
        bufsize = calcBufSize(list);
        pbuf = MtMemoryAllocator::getAllocator(nDraw::Animation::DTI)->memAlloc(bufsize, 16u);
        plist = copyAnimationList(pbuf, bufsize, list);
    }
    mpList = plist;
    mBufferSize = bufsize;
}

u32 nDraw::Animation::calcBufSize(const nDraw::Animation::ANIMATION_LIST* list) {
    u32 bufsize = 0;
    if (list != nullptr) {
        bufsize = list->animation_num * sizeof(ANIMATION*) + 8;
        for (u32 i = 0; i < list->animation_num; i++) {
            const ANIMATION* panim = list->animations[i];
            bufsize += panim->param_num * sizeof(PARAM*) + panim->cbuffer_num * sizeof(SO_HANDLE) + 24;
            for (u32 j = 0; j < panim->param_num; j++) {
                const PARAM* pparam = panim->params[j];
                switch (pparam->type) {
                case 0:
                    bufsize += pparam->key_num * sizeof(KEY_INT) + 12;
                    break;
                case 1:
                    bufsize += pparam->key_num * sizeof(KEY_VECTOR) + 12;
                    break;
                case 2:
                    bufsize += pparam->key_num * sizeof(KEY_FLOAT) + 12;
                    break;
                case 3:
                    bufsize += pparam->key_num * sizeof(KEY_TEX) + 8;
                    break;
                case 4:
                    bufsize += pparam->key_num * 80 + 12;
                    break;
                case 5:
                    bufsize += pparam->key_num * sizeof(KEY_SAMPLER) + 8;
                    break;
                case 6:
                    bufsize += pparam->key_num * sizeof(KEY_TEXCOORD) + 12;
                    break;
                case 7:
                    bufsize += pparam->key_num * 24 + 12;
                    break;
                }
            }
        }
    }
    return bufsize;
}

nDraw::Animation::ANIMATION_LIST* nDraw::Animation::copyAnimationList(void* pdst, u32 dst_size, const nDraw::Animation::ANIMATION_LIST* psrc) {
    BUFSTATE bs;
    bs.pbuf = static_cast<u8*>(pdst);
    bs.bufsize = dst_size;
    bs.pt = 0;
    ANIMATION_LIST* ptgt = static_cast<ANIMATION_LIST*>(allocBuf(bs, static_cast<u32>(sizeof(ANIMATION_LIST) + sizeof(ANIMATION*) * (psrc->animation_num - 1))));
    ptgt->animation_num = psrc->animation_num;
    for (u32 i = 0; i < ptgt->animation_num; ++i) {
        ANIMATION* psanm = psrc->animations[i];
        ANIMATION* pdanm = static_cast<ANIMATION*>(allocBuf(bs, static_cast<u32>(sizeof(ANIMATION) + sizeof(PARAM*) * (psanm->param_num - 1))));
        pdanm->cbuffers = static_cast<SO_HANDLE*>(allocBuf(bs, static_cast<u32>(sizeof(SO_HANDLE) * psanm->cbuffer_num)));
        pdanm->cbuffer_num = psanm->cbuffer_num;
        pdanm->crc = psanm->crc;
        pdanm->length = psanm->length;
        pdanm->param_num = psanm->param_num;
        pdanm->repeat = psanm->repeat;
        pdanm->run = psanm->run;
        memcpy(pdanm->cbuffers, psanm->cbuffers, sizeof(SO_HANDLE) * pdanm->cbuffer_num);
        for (u32 j = 0; j < pdanm->param_num; ++j) {
            u32 param_size = 0;
            PARAM* psp = psanm->params[j];
            switch (psp->type) {
            case TYPE_FLOAT:
            case TYPE_INT:
                param_size = static_cast<u32>(sizeof(PARAM_INT) + sizeof(KEY_INT) * (psp->key_num - 1));
                break;
            case TYPE_SAMPLER:
                param_size = static_cast<u32>(sizeof(PARAM_SAMPLER) + sizeof(KEY_SAMPLER) * (psp->key_num - 1));
                break;
            case TYPE_TEXCOORD:
            case TYPE_TEXCOORD2:
                param_size = static_cast<u32>(sizeof(PARAM_TEXCOORD) + sizeof(KEY_TEXCOORD) * (psp->key_num - 1));
                break;
            case TYPE_TEX:
                param_size = static_cast<u32>(sizeof(PARAM_TEX) + sizeof(KEY_TEX) * (psp->key_num - 1));
                break;
            case TYPE_VECTOR:
                param_size = static_cast<u32>(sizeof(PARAM_VECTOR) + sizeof(KEY_VECTOR) * (psp->key_num - 1));
                break;
            case TYPE_LEGACY:
                param_size = static_cast<u32>(sizeof(PARAM_LEGACY) + sizeof(LEGACY_ANIMATION) * (psp->key_num - 1));
                break;
            default:
                break;
            }
            PARAM* pdp = static_cast<PARAM*>(allocBuf(bs, param_size));
            memcpy(pdp, psp, param_size);
            if (psp->type == TYPE_TEX) {
                PARAM_TEX* pparam_tex = static_cast<PARAM_TEX*>(pdp);
                for (u32 k = 0; k < pparam_tex->key_num; ++k) {
                    nDraw::Texture* ptex = pparam_tex->keys[k].value;
                    if (ptex != nullptr) {
                        ptex->addRef();
                    }
                }
            }
            pdanm->params[j] = pdp;
        }
        ptgt->animations[i] = pdanm;
    }
    return ptgt;
}

nDraw::Animation::~Animation() {
    if (mpList != nullptr) {
        for (u32 i = 0; i < mpList->animation_num; i++) {
            for (u32 j = 0; j < mpList->animations[i]->param_num; j++) {
                PARAM* pparam = mpList->animations[i]->params[j];
                if (pparam->type == TYPE_TEX) {
                    PARAM_TEX* pparam_tex = static_cast<PARAM_TEX*>(pparam);
                    for (u32 k = 0; k < pparam_tex->key_num; k++) {
                        if (pparam_tex->keys[k].value != nullptr) {
                            pparam_tex->keys[k].value->release();
                            pparam_tex->keys[k].value = nullptr;
                        }
                    }
                }
            }
        }
    }
    MtMemoryAllocator::getAllocator(nDraw::Animation::DTI)->memFree(mpList);
}

s32 nDraw::Animation::getNo(MT_CTSTR name) const {
    u32 crc = ::MtCRC::getCRC(name, 0xFFFFFFFFu);
    nDraw::Animation::ANIMATION_LIST* v0_1 = mpList;
    u32 v0_2 = v0_1->animation_num;
    u32 v2_9;
    if (v0_2 == 0) {
        v2_9 = 0xFFFFFFFF;
    } else {
        for (u32 i = 0;;) {
            if (v0_1->animations[i]->crc != crc) {
                if ((i + 1u) < v0_2) {
                    i = i + 1u;
                } else {
                    break;
                }
            } else {
                v2_9 = i;
                return static_cast<s32>(v2_9);
            }
        }
        v2_9 = 0xFFFFFFFF;
    }
    return static_cast<s32>(v2_9);
}

MtObject* nDraw::CBuffer::MyDTI::newInstance() const {
    return new (16u) CBuffer(256u);
}

nDraw::CBuffer::~CBuffer() {
    mHandleCount = 0;
    mTempCount = 0;
    if (mHandles != nullptr) {
        ::MtMemoryAllocator::getAllocator(::nDraw::CBuffer::DTI)->memFree(static_cast<void*>(mHandles));
        mHandles = nullptr;
    }
    mppCBuffers[2] = nullptr;
    mppCBuffers[1] = nullptr;
    mppCBuffers[0] = nullptr;
}

void nDraw::CBuffer::generate() {
    const u32 handleNum = mHandles[0];
    u32 size = 0;
    if (handleNum == 0) {
        return;
    }
    mRefFrame = mRenderFrame + mProtectFrame;
    for (u32 i = 0; i < handleNum; i++) {
        const nDraw::CBUFFER* pcbuf = static_cast<const nDraw::CBUFFER*>(sShader2::getInstance()->getObject(mHandles[i + 1]));
        size += pcbuf->size * sizeof(u32) * BUFFER_NUM;
    }
    const u32 handle_size = sizeof(SO_HANDLE) * handleNum;
    const u32 cbuffer_size = sizeof(void*) * handleNum;
    size += handle_size + cbuffer_size * BUFFER_NUM + 24;
    u8* org = static_cast<u8*>(getAllocator()->memAlloc(size, 16u));
    u8* pdata = org;
    memcpy(pdata, mHandles + 1, handle_size);
    getAllocator()->memFree(mHandles);
    mHandleCount = handleNum;
    mHandles = static_cast<SO_HANDLE*>(static_cast<void*>(org));
    pdata += handle_size;
    pdata = (u8*)(((size_t)pdata + 7u) & ~size_t(7u));
    for (u32 i = 0; i < BUFFER_NUM; i++) {
        mppCBuffers[i] = static_cast<void**>(static_cast<void*>(pdata));
        pdata += cbuffer_size;
    }
    pdata = (u8*)(((size_t)pdata + 15u) & ~size_t(15u));
    for (u32 i = 0; i < BUFFER_NUM; i++) {
        for (u32 j = 0; j < handleNum; j++) {
            const nDraw::CBUFFER* pcbuf = static_cast<const nDraw::CBUFFER*>(sShader2::getInstance()->getObject(mHandles[j]));
            mppCBuffers[i][j] = pdata;
            pdata += pcbuf->size * sizeof(u32);
        }
    }
}

__attribute__((weak)) void nDraw::CBuffer::setConstantTable(cDraw* pdraw, SO_HANDLE handle) {
    DDON_STUB("nDraw::CBuffer::setConstantTable")
    /* stub */
}

MtObject* nDraw::CBufferSystem::MyDTI::newInstance() const {
    return new (16u) CBufferSystem(nullptr, nullptr, 0u);
}

void nDraw::CBufferSystem::generate(const nDraw::Animation* panm, SO_HANDLE* vdcb, u32 vdcb_num) {
    protect();
    if (vdcb_num != 0 && vdcb != nullptr) {
        if (mVertexDisplacement == nullptr) {
            mVertexDisplacement = new (16u) CBuffer(vdcb_num);
        }
        mVertexDisplacement->reset();
        for (u32 i = 0; i < vdcb_num; i++) {
            mVertexDisplacement->add(vdcb[i]);
        }
        mVertexDisplacement->generate();
    }
    if (panm != nullptr) {
        if (mAnimation == nullptr) {
            mAnimation = new (16u) CBuffer(256);
        }
        mAnimation->reset();
        const u32 MAX_TEMP = 256;
        SO_HANDLE cbuffers[MAX_TEMP];
        u32 tempCount = 0;
        for (u32 i = 0; i < panm->mpList->animation_num; i++) {
            const Animation::ANIMATION* pa = panm->mpList->animations[i];
            for (u32 j = 0; j < pa->cbuffer_num; j++) {
                const SO_HANDLE handle = pa->cbuffers[j] & 0xfff;
                bool found = false;
                for (u32 k = 0; k < tempCount; k++) {
                    if ((cbuffers[k] & 0xfff) == handle) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    mAnimation->add(handle);
                    cbuffers[tempCount++] = handle;
                }
            }
        }
        mAnimation->generate();
    }
}

nDraw::CBufferSystem::~CBufferSystem() {
    if (mVertexDisplacement != nullptr) {
        delete mVertexDisplacement;
        mVertexDisplacement = nullptr;
    }
    if (mAnimation == nullptr) {
        return;
    }
    delete mAnimation;
    mAnimation = nullptr;
}

MtObject* nDraw::Material::MyDTI::newInstance() const {
    // workaround
    return new (::MtMemoryAllocator::getAllocator(::nDraw::Material::DTI)->memAlloc(sizeof(::nDraw::Material), 16u, ::nDraw::Material::DTI.getID())) ::nDraw::Material(0);
}

nDraw::Material::Material(SO_HANDLE technique) {
    mTechnique = technique;
    mAlphaTestEnable = 0;
    mAlphaTestCmpFunc = nDraw::CMP_GREATER;
    mAlphaTestRopTest = 1;
    mAlphaTestRef = 0;
    mSelect = 0;
    mLayerID = 0;
    mDeferredShadowEnable = 1;
    mDrawPass = 12;
    mFogEnable = 1;
    mStateNum = 0;
    mProceduralTextureNum = 0;
    mDeferredLighting = 1;
    mAlbedoAlpha = 0;
    mTangent = 0;
    mHalfLambert = 0;
    mID = 0;
    mAnimationSpeed = 1.0f;
    mpBlendState = nullptr;
    mpRasterizerState = nullptr;
    mpDepthStencilState = nullptr;
    mBlendStateHandle = 0;
    mStates = nullptr;
    mProceduralTexture = nullptr;
    mpAnimation = nullptr;
    mpCBuffer = nullptr;
    mLegacyAnimation = true;
    memset(mAnimationState, 0, sizeof(mAnimationState));
    for (u32 i = 0; i < 4; ++i) {
        mAnimationState[i].no = -1;
    }
    mBlendFactor = MtColorF::Black;
    mpBlendState = sShader2::getInstance()->getBlendState(0x4d2c8185u);
    mBlendStateHandle = 0x4d2c8185u;
    mStencilRef = 0;
    mpDepthStencilState = sShader2::getInstance()->getDepthStencilState(0x1b9u);
    mpRasterizerState = sShader2::getInstance()->getRasterizerState(0x1c2u);
    mpStateAccessTable[0] = nullptr;
    memset(mStateAccessTableNum, 0, sizeof(mStateAccessTableNum));
}

inline nDraw::BlendState* sShader2::getBlendState(SO_HANDLE handle) {
    return static_cast<nDraw::BlendState*>(this->mShaderStates[handle & 0xfffu].pvalue);
}

inline nDraw::RasterizerState* sShader2::getRasterizerState(SO_HANDLE handle) {
    return static_cast<nDraw::RasterizerState*>(this->mShaderStates[handle & 0xfffu].pvalue);
}

void nDraw::Material::setBlendState(SO_HANDLE state, const MtColorF& blendfactor) {
    mBlendFactor = blendfactor;
    mpBlendState = sShader2::getInstance()->getBlendState(state);
    mBlendStateHandle = state;
}

void nDraw::Material::setDepthStencilState(SO_HANDLE state, u8 ref) {
    mStencilRef = ref;
    mpDepthStencilState = sShader2::getInstance()->getDepthStencilState(state);
}

void nDraw::Material::setRasterizerState(SO_HANDLE state) {
    mpRasterizerState = sShader2::getInstance()->getRasterizerState(state);
}

nDraw::Material::~Material() {
    releaseStateBuffer();
    if (mpAnimation != nullptr) {
        mpAnimation->release();
        mpAnimation = nullptr;
    }
    if (mpCBuffer == nullptr) {
        return;
    }
    mpCBuffer->release();
    mpCBuffer = nullptr;
}

void nDraw::Material::releaseStateBuffer() {
    for (u32 i = 0; i < mStateNum; ++i) {
        STATE* pstate = &mStates[i];
        switch (pstate->type) {
        case STATE_SAMPLER: {
            nDraw::Resource* pss = static_cast<nDraw::Resource*>(pstate->state.pvalue);
            if (mRefFrame >= nDraw::Resource::mRenderFrame && pss != nullptr) {
                pss->mRefFrame = nDraw::Resource::mRenderFrame + nDraw::Resource::mProtectFrame;
            }
            if (pss != nullptr) {
                pss->release();
            }
            break;
        }
        case STATE_TEXTURE: {
            nDraw::Resource* pt = static_cast<nDraw::Resource*>(pstate->state.pvalue);
            if (mRefFrame >= nDraw::Resource::mRenderFrame && pt != nullptr) {
                pt->mRefFrame = nDraw::Resource::mRenderFrame + nDraw::Resource::mProtectFrame;
            }
            if (pt != nullptr) {
                pt->release();
            }
            break;
        }
        default:
            break;
        }
    }
    MtMemoryAllocator::getAllocator(nDraw::Material::DTI)->memFree(mStates);
    mStates = nullptr;
    mStateNum = 0;
    MtMemoryAllocator::getAllocator(nDraw::Material::DTI)->memFree(mProceduralTexture);
    mProceduralTextureNum = 0;
    mProceduralTexture = nullptr;
    MtMemoryAllocator::getAllocator(nDraw::Material::DTI)->memFree(mpStateAccessTable[0]);
    memset(mpStateAccessTable, 0, sizeof(mpStateAccessTable));
    memset(mStateAccessTableNum, 0, sizeof(mStateAccessTableNum));
}

void nDraw::Material::resetAllAnimation() {
    nDraw::Animation* panm = mpAnimation;
    memset(mAnimationState, 0, sizeof(mAnimationState));
    for (u32 i = 0; i < 4; ++i) {
        mAnimationState[i].no = -1;
    }
    if (panm != nullptr) {
        u32 slot = 0;
        const u32 n = panm->getAnimationNum();
        for (u32 i = 0; i < n; ++i) {
            const nDraw::Animation::ANIMATION* pa = panm->getAnimation(i);
            if (pa->run && slot < 4) {
                ANIMATION_STATE astate;
                astate.no = static_cast<s32>(i);
                astate.state = 0;
                astate.frame = 0.0f;
                mAnimationState[slot] = astate;
                ++slot;
            }
        }
    }
}

void nDraw::Material::setAnimation(nDraw::Material::SLOT_TYPE slot, s32 no) {
    mAnimationState[slot].frame = 0.0f;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mAnimationState[slot]) + 0) = static_cast<unsigned short>(no);
}

void nDraw::Material::setAnimationData(nDraw::Animation* panm) {
    if (mpAnimation != panm) {
        if (mpAnimation != nullptr) {
            mpAnimation->release();
            mpAnimation = nullptr;
        }
        if (mpCBuffer != nullptr) {
            mpCBuffer->release();
            mpCBuffer = nullptr;
        }
        mpAnimation = panm;
        if (panm != nullptr) {
            panm->addRef();
            for (u32 i = 0; i < mpAnimation->getAnimationNum(); ++i) {
                const nDraw::Animation::ANIMATION* pa = mpAnimation->getAnimation(i);
                if (pa->cbuffer_num != 0) {
                    mpCBuffer = new (16u) nDraw::CBufferSystem(mpAnimation, nullptr, 0);
                    break;
                }
            }
        }
    }
    nDraw::Animation* preset = mpAnimation;
    memset(mAnimationState, 0, sizeof(mAnimationState));
    for (u32 i = 0; i < 4; ++i) {
        mAnimationState[i].no = -1;
    }
    if (preset != nullptr) {
        u32 slot = 0;
        const u32 n = preset->getAnimationNum();
        for (u32 i = 0; i < n; ++i) {
            const nDraw::Animation::ANIMATION* pa = preset->getAnimation(i);
            if (pa->run && slot < 4) {
                ANIMATION_STATE astate;
                astate.no = static_cast<s32>(i);
                astate.state = 0;
                astate.frame = 0.0f;
                mAnimationState[slot] = astate;
                ++slot;
            }
        }
    }
}

nDraw::Material* nDraw::Material::duplicate() const {
    nDraw::Material* pmat = static_cast<nDraw::Material*>(getDTI().newInstance());
    pmat->mAlphaTestEnable = mAlphaTestEnable;
    pmat->mAlphaTestCmpFunc = mAlphaTestCmpFunc;
    pmat->mAlphaTestRopTest = mAlphaTestRopTest;
    pmat->mAlphaTestRef = mAlphaTestRef;
    pmat->mpBlendState = mpBlendState;
    pmat->mBlendStateHandle = mBlendStateHandle;
    pmat->mpRasterizerState = mpRasterizerState;
    pmat->mpDepthStencilState = mpDepthStencilState;
    pmat->mDrawPass = mDrawPass;
    pmat->mID = mID;
    pmat->mFogEnable = mFogEnable;
    pmat->mStencilRef = mStencilRef;
    pmat->mLayerID = mLayerID;
    pmat->mDeferredLighting = mDeferredLighting;
    pmat->mTangent = mTangent;
    pmat->mHalfLambert = mHalfLambert;
    pmat->mAnimationSpeed = mAnimationSpeed;
    if (mStates) {
        pmat->setStateBuffer(mStates, mStateNum, MtMemoryAllocator::getAllocator(nDraw::Material::DTI)->memSize(mStates), false);
        if (mpStateAccessTable[0]) {
            if (pmat->mpStateAccessTable[0]) {
                MtMemoryAllocator::getAllocator(nDraw::Material::DTI)->memFree(pmat->mpStateAccessTable[0]);
            }
            u32* pCopyBuffer = static_cast<u32*>(MtMemoryAllocator::getAllocator(nDraw::Material::DTI)->memAlloc(sizeof(u32) * mStateNum, 16u));
            memcpy(pCopyBuffer, mpStateAccessTable[0], sizeof(u32) * mStateNum);
            pmat->mStateAccessTableNum[0] = mStateAccessTableNum[0];
            pmat->mStateAccessTableNum[1] = mStateAccessTableNum[1];
            pmat->mStateAccessTableNum[2] = mStateAccessTableNum[2];
            pmat->mStateAccessTableNum[3] = mStateAccessTableNum[3];
            pmat->mpStateAccessTable[0] = pCopyBuffer;
            pmat->mpStateAccessTable[1] = pCopyBuffer + mStateAccessTableNum[0];
            pmat->mpStateAccessTable[2] = pCopyBuffer + mStateAccessTableNum[0] + mStateAccessTableNum[1];
            pmat->mpStateAccessTable[3] = pCopyBuffer + mStateAccessTableNum[0] + mStateAccessTableNum[1] + mStateAccessTableNum[2];
        }
    }
    pmat->setAnimationData(mpAnimation);
    return pmat;
}

__attribute__((weak)) void nDraw::Material::setStateBuffer(const nDraw::Material::STATE* states, u32 state_num, u32 bufsize, bool maketable) {
    DDON_STUB("nDraw::Material::setStateBuffer")
    /* stub */
}

void nDraw::Material::setBaseColor(const MtVector4& color) {
    nDraw::ConstantTable* pct = getConstantBuffer(0x6c80120eu);
    if (pct != nullptr) {
        f32* t0 = reinterpret_cast<f32*>(pct->mBuffer);
        t0[0] = color.x;
        t0[1] = color.y;
        t0[2] = color.z;
        t0[3] = color.w;
    }
}

nDraw::ConstantTable* nDraw::Material::getConstantBuffer(SO_HANDLE cbuffer) const {
    STATE* pstate = searchState(STATE_CBUFFER, cbuffer);
    if (pstate != nullptr) {
        return reinterpret_cast<nDraw::ConstantTable*>(pstate->state.ivalue & ~static_cast<uintptr>(15));
    }
    return nullptr;
}

MtVector4 nDraw::Material::getBaseColor() const {
    MtVector4 color = MtVector4::One;
    nDraw::ConstantTable* pct = getConstantBuffer(0x6c80120e);
    if (pct != nullptr) {
        color = *reinterpret_cast<const MtVector4*>(pct->mBuffer);
    }
    return color;
}

void nDraw::Material::setBaseMap(nDraw::Texture* ptex) {
    setTexture(0xCD06F36Du, ptex);
}

bool nDraw::Material::setTexture(SO_HANDLE handle, nDraw::Texture* ptex) {
    STATE* pstate = searchState(STATE_TEXTURE, handle);
    if (pstate != nullptr) {
        nDraw::Texture* pstex = static_cast<nDraw::Texture*>(pstate->state.pvalue);
        if (pstex != ptex) {
            if (isProtect() && pstex != nullptr) {
                pstex->protect();
            }
            if (pstex != nullptr) {
                pstex->release();
            }
            if (ptex != nullptr) {
                ptex->addRef();
                pstate->state.pvalue = ptex;
                pstate->state.crc = (handle & 0xFFFFF000u) | ptex->getCRC();
            } else {
                pstate->state.pvalue = nullptr;
                pstate->state.crc = 0;
            }
        }
        return true;
    }
    return false;
}

nDraw::Texture* nDraw::Material::getBaseMap() const {
    return static_cast<const ::nDraw::Material*>(this)->getTexture(0xCD06F36Du);
}

nDraw::Texture* nDraw::Material::getTexture(SO_HANDLE handle) const {
    STATE* pstate = searchState(STATE_TEXTURE, handle);
    if (pstate != nullptr) {
        return static_cast<nDraw::Texture*>(pstate->state.pvalue);
    }
    return nullptr;
}

void nDraw::Material::duplicateAnimationCBuffer() {
    unsigned int i0_0 = 0;
    unsigned int i1_9;
    unsigned int i2_2;
    for (;;) {
        if (static_cast<int>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mAnimationState[i0_0]) + 0)) * 0x10000u) > -1) {
            nDraw::Animation::ANIMATION* v1_8 = mpAnimation->mpList->animations[static_cast<unsigned int>(static_cast<int>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mAnimationState[i0_0]) + 0)) * 0x10000u) >> 16)];
            if (v1_8->cbuffer_num > 0u) {
                i1_9 = 0;
                for (;;) {
                    nDraw::CBufferSystem* t0 = mpCBuffer;
                    SO_HANDLE v2_3 = v1_8->cbuffers[i1_9];
                    nDraw::ConstantTable* v2_0 = getConstantBuffer(v2_3);
                    nDraw::CBuffer* v2_6 = t0->mAnimation;
                    if (v2_6 != nullptr) {
                        t0->mRefFrame = (::nDraw::Resource::mProtectFrame) + (::nDraw::Resource::mRenderFrame);
                        v2_6->mRefFrame = (::nDraw::Resource::mProtectFrame) + (::nDraw::Resource::mRenderFrame);
                        u32 v2_4 = v2_6->mHandleCount;
                        if (v2_4 != 0) {
                            SO_HANDLE* v2_5 = v2_6->mHandles;
                            i2_2 = 0;
                            for (;;) {
                                if (((v2_3 ^ v2_5[i2_2]) & 4095u) != 0) {
                                    if ((i2_2 + 1u) < v2_4) {
                                        i2_2 = i2_2 + 1u;
                                    } else {
                                        break;
                                    }
                                } else {
                                    ::memcpy(v2_6->mppCBuffers[(::sRender::mpInstance)->mFrameCount % 3u][i2_2], static_cast<const void*>(v2_0), static_cast<size_t>(static_cast<long>(*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>((::sShader2::mpInstance)->mpObjects[v2_3 & 4095u]) + 40)) * 4));
                                    break;
                                }
                            }
                        }
                    }
                    if ((i1_9 + 1u) < v1_8->cbuffer_num) {
                        i1_9 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if ((i0_0 + 1u) != 4) {
            i0_0 = i0_0 + 1u;
        } else {
            break;
        }
    }
}

void nDraw::Material::duplicateAnimationConstant(cDraw* pdraw) {
    if (mpAnimation == nullptr) {
        return;
    }
    for (u32 i = 0; i < 4; i++) {
        ANIMATION_STATE* pstate = &mAnimationState[i];
        if (pstate->no < 0) {
            continue;
        }
        const nDraw::Animation::ANIMATION* pa = mpAnimation->getAnimation(pstate->no);
        for (u32 j = 0; j < pa->cbuffer_num; j++) {
            pdraw->duplicateConstantBuffer(pa->cbuffers[j]);
        }
    }
}

__attribute__((weak)) void nDraw::Material::applyAnimation(f32 dt) {
    DDON_STUB("nDraw::Material::applyAnimation")
    /* stub */
}

s32 nDraw::Material::getAnimation(nDraw::Material::SLOT_TYPE slot) {
    return mAnimationState[slot].no;
}

void nDraw::Material::update(f32 dt) {
    if (mpAnimation == nullptr) {
        return;
    }
    applyAnimation(dt);
}

SO_HANDLE nDraw::Material::getFunction(SO_HANDLE handle) const {
    STATE* pstate = searchState(STATE_FUNCTION, handle);
    if (pstate != nullptr) {
        u32 function_index = pstate->state.crc & 0xFFFu;
        return sShader2::getInstance()->getObjectHandle(function_index);
    }
    return 0;
}

bool nDraw::Material::setFunction(SO_HANDLE handle, SO_HANDLE function) {
    STATE* pstate = searchState(STATE_FUNCTION, handle);
    if (pstate != nullptr) {
        const nDraw::SHADER_STATE* defaultstates = sShader2::getInstance()->getDefaultStates();
        pstate->state.pvalue = defaultstates[function & 0xFFFu].pvalue;
        pstate->state.crc = ((handle ^ function) & 0xFFFFF000u) | (function & 0xFFFu);
        return true;
    }
    return false;
}

bool nDraw::Material::setSamplerState(SO_HANDLE handle, SO_HANDLE sampler_handle) {
    STATE* pstate = searchState(STATE_SAMPLER, handle);
    if (pstate != nullptr) {
        nDraw::SamplerState* psampler = static_cast<nDraw::SamplerState*>(sShader2::getInstance()->getDefaultStates()[sampler_handle & 0xFFFu].pvalue);
        nDraw::SamplerState* psrc = static_cast<nDraw::SamplerState*>(pstate->state.pvalue);
        if (psrc != psampler) {
            if (isProtect() && psrc != nullptr) {
                psrc->protect();
            }
            if (psrc != nullptr) {
                psrc->release();
            }
            if (psampler != nullptr) {
                psampler->addRef();
                pstate->state.pvalue = psampler;
            } else {
                pstate->state.pvalue = nullptr;
            }
        }
        return true;
    }
    return false;
}

bool nDraw::Material::beginDraw(cDraw* pdraw, u32 pass) {
    return false;
}

void nDraw::Material::endDraw(cDraw* pdraw, u32 pass) {
}

u32 nDraw::Material::setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass) {
    nDraw::PASS_TYPE drawpass = static_cast<nDraw::PASS_TYPE>(mDrawPass);
    if (getBaseColor().w < 0.001f) {
        return 0;
    }
    if (overrideDrawPass < nDraw::MAX_PASS) {
        drawpass = overrideDrawPass;
    }
    if (pdraw->getDrawMode() & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV)) {
        pdraw->setDrawPass(nDraw::PASS_LIGHT_MASK, false);
    } else {
        pdraw->setDrawPass(drawpass, false);
    }
    nDraw::Scene* scene = pdraw->getScene();
    nDraw::RenderTargetView* rv;
    if (scene && scene->mpRTView[nDraw::PASS_AMBIENT_MASK][0] && (drawpass == nDraw::PASS_SOLID || drawpass == nDraw::PASS_ALPHA_MASK) && (rv = scene->mpRTView[nDraw::PASS_AMBIENT_MASK][0]->getRenderTargetView(0))) {
        pdraw->setFunction(0x722, 0x49d9b723);
        pdraw->setTexture(0x0a82039b, rv->getTexture());
    } else {
        pdraw->setFunction(0x722, 0x722);
        pdraw->setTexture(0x0a82039b, nullptr);
    }
    u32 draw_mode = pdraw->getDrawMode();
    if (draw_mode & (nDraw::MODE_DEFAULT | nDraw::MODE_REFLECTION | nDraw::MODE_ENV | nDraw::MODE_REFRACTION | nDraw::MODE_ZPREPASS)) {
        if (mFogEnable) {
            sScene::getInstance()->setFogState(pdraw, 1);
        } else {
            sScene::getInstance()->setFogState(pdraw, 0);
        }
        setTechniqueState(pdraw, 0);
        if (sScene::getInstance()->mUseBruteForceLighting && pdraw->getFunction(0x55c) == 0x2399055c) {
            if (sScene::getInstance()->mUseApproximateLighting) {
                pdraw->setFunction(0x55c, 0x59c25898);
            } else {
                pdraw->setFunction(0x55c, 0x91801896);
            }
        }
        if (mHalfLambert && (sRender::getInstance()->getSceneAttribute() & 0x200000)) {
            pdraw->setFunction(0x55a, 0x602f655b);
        }
        if (mSelect) {
            pdraw->setBlendState(0x190, MtColor::Red);
        }
        switch (drawpass) {
        case nDraw::PASS_SOLID:
        case nDraw::PASS_ALPHA_MASK:
          if (pdraw->mContext.transparency < 1.0f) {
            const nDraw::ConstantTable* pct = pdraw->getConstantBuffer(0x23a);
            if (pct->getScalarF(0x2000) == 0.0f) {
                pdraw->setBlendState(0x188, MtColor::White);
                drawpass = nDraw::PASS_TRANSPARENT;
            } else {
                drawpass = nDraw::PASS_ALPHA_MASK;
            }
            pdraw->setDrawPass(drawpass, false);
          }
          break;
        case nDraw::PASS_TRANSPARENT: {
            const nDraw::ConstantTable* pct = pdraw->getConstantBuffer(0x23a);
            if (pct->getScalarF(0x2000) != 0.0f) {
                pdraw->setDrawPass(nDraw::PASS_ALPHA_MASK, false);
            }
            break;
        }
        default:
            break;
        }
        return 1;
    } else if (draw_mode & nDraw::MODE_MOTIONBLUR) {
        if (setVelocityState(pdraw, drawpass)) {
            return 1;
        }
    } else if (draw_mode & nDraw::MODE_OUTLINE) {
        if (setOutlineState(pdraw, drawpass)) {
            return 1;
        }
    } else if (draw_mode & (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST)) {
        if (setShadowCastState(pdraw, 0, drawpass)) {
            return 1;
        }
    } else if (draw_mode & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV)) {
        switch (drawpass) {
        case nDraw::PASS_SOLID:
        case nDraw::PASS_ALPHA_MASK:
          if (pdraw->mContext.transparency < 1.0f) {
            const nDraw::ConstantTable* pct = pdraw->getConstantBuffer(0x23a);
            if (pct->getScalarF(0x2000) == 0.0f) {
                drawpass = nDraw::PASS_TRANSPARENT;
            } else {
                drawpass = nDraw::PASS_ALPHA_MASK;
            }
          }
          break;
        case nDraw::PASS_TRANSPARENT: {
            const nDraw::ConstantTable* pct = pdraw->getConstantBuffer(0x23a);
            if (pct->getScalarF(0x2000) != 0.0f) {
                drawpass = nDraw::PASS_ALPHA_MASK;
            }
            break;
        }
        default:
            break;
        }
        if (setShadowRecvState(pdraw, (draw_mode & nDraw::MODE_SHADOW0_RECV) ? 0 : 1, drawpass)) {
            return 1;
        }
    }
    return 0;
}

void nDraw::Material::setTechniqueState(cDraw* pdraw, u32 pass) {
    protect();
    pdraw->setTechnique(mTechnique, pass, 0x10fdcb1a);
    pdraw->setDepthStencilState(mpDepthStencilState, mStencilRef);
    pdraw->setBlendState(mBlendStateHandle, MtColor(mBlendFactor));
    pdraw->setRasterizerState(mpRasterizerState);
    pdraw->setAlphaTest(mAlphaTestEnable, static_cast<nDraw::COMPARISON_FUNC>(mAlphaTestCmpFunc), mAlphaTestRef, mAlphaTestRopTest);
    setState(pdraw);
    if (mLegacyAnimation) {
        duplicateAnimationConstant(pdraw);
    } else {
        for (u32 i = 0; i < MAX_SLOT; i++) {
            if (mAnimationState[i].no < 0) {
                continue;
            } else {
                const nDraw::Animation::ANIMATION* animation = mpAnimation->getAnimation(mAnimationState[i].no);
                for (u32 j = 0; j < animation->cbuffer_num; j++) {
                    mpCBuffer->setConstantTableAnim(pdraw, animation->cbuffers[j]);
                }
            }
        }
    }
}

bool nDraw::Material::setVelocityState(cDraw* pdraw, nDraw::PASS_TYPE drawpass) {
    protect();
    if (drawpass != nDraw::PASS_SOLID && drawpass != nDraw::PASS_ALPHA_MASK) {
        return false;
    }
    s32 pass = pdraw->isStretch();
    pdraw->setTechnique(0x76b01b1fu, pass, 0x53e9bb1bu);
    pdraw->setBlendState(0x4d2c8185u, MtColor::White);
    pdraw->setDepthStencilState(0x1b9u, 0);
    pdraw->mContext.dstate.prstate = mpRasterizerState;
    pdraw->mContext.dstate.modified = 1;
    pdraw->mContext.sstate.atest_enable = 0;
    pdraw->mContext.sstate.atest_func = nDraw::CMP_ALWAYS;
    pdraw->mContext.sstate.atest_ref = mAlphaTestRef;
    pdraw->mContext.sstate.atest_rop = mAlphaTestRopTest;
    pdraw->mContext.sstate.modified = 1;
    setState(pdraw);
    return true;
}

bool nDraw::Material::setOutlineState(cDraw* pdraw, nDraw::PASS_TYPE drawpass) {
    mRefFrame = nDraw::Resource::mRenderFrame + nDraw::Resource::mProtectFrame;
    if (drawpass != nDraw::PASS_SOLID && drawpass != nDraw::PASS_ALPHA_MASK) {
        return false;
    }
    const nDraw::ConstantTable* pct0 = pdraw->getConstantBuffer(0x255u);
    const nDraw::ConstantTable* pct1 = pdraw->getConstantBuffer(0x256u);
    if (pct0->getScalarB(0x29000u) != 0) {
        pdraw->setTechnique(0x90AF1B21u, 1, 0x53E9BB1Bu);
    } else {
        pdraw->setTechnique(0x90AF1B21u, 0, 0x53E9BB1Bu);
    }
    const MtVector4& gmask = pct1->getVector4F(0x4000u);
    if (gmask == MtVector4::Zero) {
        return false;
    }
    struct OUTLINE_DETECTOR {
        f32 idstart;
        f32 idend;
        f32 zstart;
        f32 zinvrange;
    };
    const OUTLINE_DETECTOR* ps0 = reinterpret_cast<const OUTLINE_DETECTOR*>(pct0);
    const OUTLINE_DETECTOR* ps1 = ps0 + 1;
    const OUTLINE_DETECTOR* ps2 = ps0 + 2;
    const OUTLINE_DETECTOR* ps3 = ps0 + 3;
    f32 id = mStencilRef * (1.0f / 255.0f);
    MtVector4 cmask = MtVector4::Zero;
    if (gmask.x > 0.0f && id >= ps0->idstart && id <= ps0->idend) {
        cmask.x = 1.0f;
    }
    if (gmask.y > 0.0f && id >= ps1->idstart && id <= ps1->idend) {
        cmask.y = 1.0f;
    }
    if (gmask.z > 0.0f && id >= ps2->idstart && id <= ps2->idend) {
        cmask.z = 1.0f;
    }
    if (gmask.w > 0.0f && id >= ps3->idstart && id <= ps3->idend) {
        cmask.w = 1.0f;
    }
    if (cmask == MtVector4::Zero) {
        return false;
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x256u, false);
    if (pct != nullptr) {
        pct->setVectorF(0x4C00u, &gmask.x);
        pct->setVectorF(0xC00u, &cmask.x);
    }
    pdraw->endConstantBuffer(0x256u);
    if (pct0->getScalarB(0x29000u) != 0) {
        if (pct0->getScalarB(0x28000u) != 0) {
            pdraw->setDepthStencilState(0x258u, mStencilRef);
        } else {
            pdraw->setDepthStencilState(0x1B9u, mStencilRef);
        }
    } else {
        pdraw->setBlendState(0x192u, MtColor::White);
        if (pct0->getScalarB(0x28000u) != 0) {
            pdraw->setDepthStencilState(0x257u, mStencilRef);
        } else {
            pdraw->setDepthStencilState(0x1BBu, mStencilRef);
        }
    }
    pdraw->mContext.dstate.prstate = mpRasterizerState;
    pdraw->mContext.dstate.modified = 1;
    pdraw->mContext.sstate.atest_enable = mAlphaTestEnable;
    pdraw->mContext.sstate.atest_func = mAlphaTestCmpFunc;
    pdraw->mContext.sstate.atest_ref = mAlphaTestRef;
    pdraw->mContext.sstate.atest_rop = mAlphaTestRopTest;
    pdraw->mContext.sstate.modified = 1;
    return true;
}

bool nDraw::Material::setShadowCastState(cDraw* pdraw, u32 group, nDraw::PASS_TYPE drawpass) {
    protect();
    switch (drawpass) {
    case nDraw::PASS_SOLID:
        pdraw->setTechnique(0x17e15b30u, 0, 0x53e9bb1bu);
        break;
    case nDraw::PASS_ALPHA_MASK:
    case nDraw::PASS_TRANSPARENT:
    case nDraw::PASS_DISTORTION:
        pdraw->setTechnique(0x17e15b30u, 1, 0x53e9bb1bu);
        break;
    default:
        return false;
    }
    pdraw->setDepthStencilState(0x1b9u, 0);
    pdraw->setBlendState(0x185u, MtColor::White);
    u32 cull = mpRasterizerState != nullptr ? mpRasterizerState->getDesc()->cull_mode : 2;
    if (cull > 2) {
        cull = 2;
    }
    const nDraw::ConstantTable* cpct = pdraw->getConstantBuffer(0x25du);
    nDraw::ConstantTable* pct = const_cast<nDraw::ConstantTable*>(cpct);
    nDraw::RasterizerState** rs = reinterpret_cast<nDraw::RasterizerState**>(pct);
    if (rs != nullptr) {
        if (pdraw->mContext.dstate.prstate != rs[cull]) {
            pdraw->mContext.dstate.prstate = rs[cull];
            pdraw->mContext.dstate.modified = 1;
        }
    } else {
        pdraw->mContext.dstate.prstate = mpRasterizerState;
        pdraw->mContext.dstate.modified = 1;
    }
    pdraw->mContext.sstate.atest_enable = mAlphaTestEnable;
    pdraw->mContext.sstate.atest_func = mAlphaTestCmpFunc;
    pdraw->mContext.sstate.atest_ref = mAlphaTestRef;
    pdraw->mContext.sstate.atest_rop = mAlphaTestRopTest;
    pdraw->mContext.sstate.modified = 1;
    setState(pdraw);
    if (mLegacyAnimation) {
        duplicateAnimationConstant(pdraw);
    } else {
        for (u32 i = 0; i < 4; i++) {
            if (mAnimationState[i].no < 0) {
                continue;
            }
                const nDraw::Animation::ANIMATION* pa = mpAnimation->getAnimation(mAnimationState[i].no);
                for (u32 j = 0; j < pa->cbuffer_num; j++) {
                    if (mpCBuffer->mAnimation != nullptr) {
                        SO_HANDLE handle = pa->cbuffers[j];
                        mpCBuffer->protect();
                        mpCBuffer->mAnimation->setConstantTable(pdraw, handle);
                    }
                }
        }
    }
    return true;
}

__attribute__((weak)) bool nDraw::Material::setShadowRecvState(cDraw* pdraw, u32 group, nDraw::PASS_TYPE drawpass) {
    DDON_STUB("nDraw::Material::setShadowRecvState")
    return {};
}

void nDraw::Material::createProperty(MtPropertyList& s) {
    this->::nDraw::Resource::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR4, "BaseColor", reinterpret_cast<MT_MFUNC>(&::nDraw::Material::getBaseColor), reinterpret_cast<MT_MFUNC>(&::nDraw::Material::setBaseColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR2, "UVOffset", reinterpret_cast<MT_MFUNC>(&::nDraw::Material::getBaseUVOffset), reinterpret_cast<MT_MFUNC>(&::nDraw::Material::setBaseUVOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR2, "UVScale", reinterpret_cast<MT_MFUNC>(&::nDraw::Material::getBaseUVScale), reinterpret_cast<MT_MFUNC>(&::nDraw::Material::setBaseUVScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U8, "StencilRef", reinterpret_cast<MT_MFUNC>(&::nDraw::Material::getStencilRef), reinterpret_cast<MT_MFUNC>(&::nDraw::Material::setStencilRef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "ID", reinterpret_cast<MT_MFUNC>(&::nDraw::Material::getID), reinterpret_cast<MT_MFUNC>(&::nDraw::Material::setID), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mAnimationSpeed", &mAnimationSpeed, 0u, 0u);
}

MtVector2 nDraw::Material::getBaseUVOffset() const {
    f32* pcbuf = reinterpret_cast<f32*>(getConstantBuffer(0x6c80120e));
    if (pcbuf != nullptr) {
        MtVector2 t0;
        const f32 t1 = pcbuf[11];
        const f32 t2 = pcbuf[15];
        t0.x = t1;
        t0.y = t2;
        return t0;
    }
    return MtVector2::Zero;
}

void nDraw::Material::setBaseUVOffset(const MtVector2& v) {
    f32* pcbuf = reinterpret_cast<f32*>(getConstantBuffer(0x6c80120e));
    if (pcbuf != nullptr) {
        pcbuf[11] = v.x;
        pcbuf[15] = v.y;
    }
}

MtVector2 nDraw::Material::getBaseUVScale() const {
    f32* pcbuf = reinterpret_cast<f32*>(getConstantBuffer(0x6c80120e));
    if (pcbuf != nullptr) {
        MtVector2 t0;
        const f32 t1 = pcbuf[8];
        const f32 t2 = pcbuf[13];
        t0.x = t1;
        t0.y = t2;
        return t0;
    }
    return MtVector2::Zero;
}

void nDraw::Material::setBaseUVScale(const MtVector2& v) {
    // workaround
    f32* pcbuf = reinterpret_cast<f32*>(getConstantBuffer(0x6c80120eu));
    if (pcbuf != nullptr) {
        pcbuf[8] = v.x;
        pcbuf[13] = v.y;
    }
}

u8 nDraw::Material::getStencilRef() const {
    return static_cast<u8>(mStencilRef);
}

static auto ddon_emit_0x01b83080 __attribute__((used)) = &nDraw::Material::setStencilRef;

static auto ddon_emit_0x01b83090 __attribute__((used)) = &nDraw::Material::getID;

static auto ddon_emit_0x01b830a0 __attribute__((used)) = &nDraw::Material::setID;

MtUI* nDraw::Material::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nDraw::Material::setState(cDraw* pdraw) {
    STATE* states = mStates;
    for (u32 i = 0; i < mStateNum; i++) {
        pdraw->mContext.states[states[i].index] = states[i].state;
    }
    pdraw->mContext.sstate.modified = 1;
    pdraw->mContext.sstate.modifiedcrc = 1;
}

void nDraw::Material::setScalarF(SV_HANDLE handle, f32 v) {
    nDraw::ConstantTable* pct = getConstantBuffer(0x7b2c216eu);
    if (pct != nullptr) {
        pct->setScalarF(handle, v);
    }
}

void nDraw::Material::setVectorF(SV_HANDLE handle, const f32* v) {
    nDraw::ConstantTable* pct = getConstantBuffer(0x7b2c216eu);
    if (pct != nullptr) {
        pct->setVectorF(handle, v);
    }
}

f32 nDraw::Material::getScalarF(SV_HANDLE handle) const {
    nDraw::ConstantTable* pct = getConstantBuffer(0x7b2c216eu);
    if (pct == nullptr) {
        return 0.0f;
    }
    return pct->getScalarF(handle);
}

const MtFloat3& nDraw::Material::getVector3F(SV_HANDLE handle) const {
    nDraw::ConstantTable* pct = getConstantBuffer(0x7b2c216eu);
    if (pct == nullptr) {
        return MtFloat3::Zero;
    }
    return pct->getVector3F(handle);
}

const MtVector4& nDraw::Material::getVector4F(SV_HANDLE handle) const {
    nDraw::ConstantTable* pct = getConstantBuffer(0x7b2c216eu);
    if (pct == nullptr) {
        return MtVector4::Zero;
    }
    return pct->getVector4F(handle);
}

void nDraw::Material::setSamplerAnimation(SO_HANDLE handle, SO_HANDLE sampler_handle) {
    setSamplerState(handle, sampler_handle);
}

void nDraw::Material::setIntAnimation(SO_HANDLE handle, SV_HANDLE svhandle, s32 value) {
    nDraw::ConstantTable* pct = getConstantBuffer(handle);
    if (pct != nullptr) {
        pct->setScalarI(svhandle, value);
    }
}

void nDraw::Material::setFloatAnimation(SO_HANDLE handle, SV_HANDLE svhandle, f32 value) {
    nDraw::ConstantTable* pct = getConstantBuffer(handle);
    if (pct != nullptr) {
        pct->setScalarF(svhandle, value);
    }
}

void nDraw::Material::setVectorAnimation(SO_HANDLE handle, SV_HANDLE svhandle, const MtVector4& value) {
    nDraw::ConstantTable* pct = getConstantBuffer(handle);
    if (pct != nullptr) {
        pct->setVectorF(svhandle, &value.x);
    }
}

void nDraw::Material::setTexcoordAnimation(SO_HANDLE handle, SV_HANDLE svhandle, const f32* value) {
    nDraw::ConstantTable* pct = getConstantBuffer(handle);
    if (pct != nullptr) {
        pct->setMatrixF(svhandle, value);
    }
}

void nDraw::Material::setTextureAnimation(SO_HANDLE handle, nDraw::Texture* ptex) {
    setTexture(handle, ptex);
}

bool nDraw::Material::isCBuffer() const {
    if (mpCBuffer != nullptr) {
        if (mpCBuffer->mAnimation == nullptr) {
            return mpCBuffer->mVertexDisplacement != nullptr;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

const MtDTI& nDraw::Animation::getDTI() const {
    return nDraw::Animation::DTI;
}

const MtDTI& nDraw::CBuffer::getDTI() const {
    return nDraw::CBuffer::DTI;
}

const MtDTI& nDraw::CBufferSystem::getDTI() const {
    return nDraw::CBufferSystem::DTI;
}

const MtDTI& nDraw::Material::getDTI() const {
    return nDraw::Material::DTI;
}

inline nDraw::CBuffer::CBuffer(u32 tempSize) {
    mHandleCount = 0;
    mTempCount = tempSize;
    mHandles = nullptr;
}

inline void nDraw::CBuffer::add(const SO_HANDLE handle) {
    // unproven
    mHandles[mHandles[0] + 1] = handle;
    mHandles[0]++;
}

inline void* nDraw::CBuffer::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nDraw::CBuffer::DTI)->memAlloc(sz, align, ::nDraw::CBuffer::DTI.getID());
}

inline void nDraw::CBuffer::reset() {
    // unproven
    mHandleCount = 0;
    if (mHandles != nullptr) {
        getAllocator()->memFree(mHandles);
        mHandles = nullptr;
    }
    for (u32 i = 0; i < BUFFER_NUM; i++) {
        mppCBuffers[i] = nullptr;
    }
    mHandles = static_cast<SO_HANDLE*>(getAllocator()->memAlloc(sizeof(SO_HANDLE) * (mTempCount + 1), 16u));
    for (u32 i = 0; i < mTempCount + 1u; i++) {
        mHandles[i] = 0;
    }
}

inline void nDraw::CBufferSystem::setConstantTableAnim(cDraw* pdraw, SO_HANDLE handle) {
    if (mAnimation != nullptr) {
        protect();
        mAnimation->setConstantTable(pdraw, handle);
    }
}

