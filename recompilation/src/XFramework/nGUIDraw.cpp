// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nGUIDraw.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "rTexture.h"
#include "sGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nGUI::Draw::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGUI::Draw::MyDTI nGUI::Draw::DTI("nGUI::Draw", &::MtObject::DTI, 752ul, 0u, 0u);

u32 nGUI::Draw::PassTable[5] = {0, 1, 2, 3, 3};

SO_HANDLE nGUI::Draw::DepthStencil[5][5] = {{3937673656, 3937673656, 3937673656, 3937673656, 3937673656}, {3937673656, 140235488, 1195365089, 2736906978, 3274040035}, {2100257211, 810619327, 2351592164, 2020389605, 2539672294}, {2842149308, 3617456573, 3011216103, 4111213288, 2491437801}, {3088290233, 3356123582, 155509482, 4225639147, 2034823916}};

MtObject* nGUI::Draw::MyDTI::newInstance() const {
    return new (16u) ::nGUI::Draw;
}

nGUI::Draw::Draw(cDraw* pDraw, bool _3d) : mpDraw(pDraw), mColorStackCount(0), mDrawPass(nGUI::DRAW_PASS_NUM), mTechniquePass(TECHNIQUE_PASS_NUM), mDepthState(1), mStencilState(STENCIL_STATE_NONE), mBillboard(3), mpTexture(nullptr), mpFontTexture(nullptr), mNDrawPass(static_cast<nDraw::PASS_TYPE>(25)), mStencilMaskCount(0), mStencilRefCount(0), mStencilStart(0), mStencilMaskStackCount(0), mViewZ(-1.0f), mAlphaMaskStackCount(0), mAlphaMaskApply(0) {
    mpDraw->setRasterizerState(0x1c1u);
    mpDraw->setAlphaTest(true, nDraw::CMP_GREATER, 0, true);
    mOffset = MtVector2::Zero;
    mScale = MtVector2::One;
    mAttr &= ~ATTR_ENALBE_SCISSOR;
    mpDraw->setRasterizerState(0x1c1u);
    mScissorRect = MtRect::Zero;
    mpDraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    mpDraw->setInputLayout(0xfc6e2055u, 0);
    mpDraw->setFunction(0x933u, 0x933u);
    if (_3d) {
        setDrawPass(nGUI::DRAW_PASS_TRANSPARENT);
        setDepthState(4);
        mpDraw->setFunction(0x928u, 0x83d5192au);
        mpDraw->setFunction(0x92bu, 0x208ac92du);
        mAttr = ATTR_3D;
    } else {
        setDrawPass(nGUI::DRAW_PASS_SCREEN);
        setDepthState(1);
        mpDraw->setFunction(0x928u, 0x30c10929u);
        mpDraw->setFunction(0x92bu, 0x939ed92cu);
        mAttr = 0;
    }
    mpDraw->setFunction(0x935u, 0x935u);
    mpDraw->setFunction(0x937u, 0x937u);
    mpDraw->setFunction(0x931u, 0x931u);
    mpDraw->setFunction(0x939u, 0x939u);
    mpRenderTargetBackup = nullptr;
    mpDepthStencilBackup = nullptr;
    setVisible(true);
}

void nGUI::Draw::setup() {
}

void nGUI::Draw::pushColorConstantBuffer(const MtVector4& colorScale, const MtVector4& ambientColor) {
    if (mColorStackCount > 15) {
        return;
    }
    if (mColorStackCount == 0) {
        mColorScaleStack[mColorStackCount] = colorScale;
        mAmbientColorStack[mColorStackCount] = ambientColor;
        mpDraw->setFunction(0x935u, 0xadf08936u);
    } else {
        mColorScaleStack[mColorStackCount] = mColorScaleStack[mColorStackCount - 1] * colorScale;
        mAmbientColorStack[mColorStackCount] = ambientColor * mColorScaleStack[mColorStackCount - 1] + mAmbientColorStack[mColorStackCount - 1];
    }
    if (mColorScaleStack[mColorStackCount].w <= 0.0f) {
        mAttr &= ~ATTR_VISIBLE;
    } else {
        mAttr |= ATTR_VISIBLE;
    }
    nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d3u, false);
    if (pct != nullptr) {
        pct->setVectorF(0xc00u, &mColorScaleStack[mColorStackCount].x);
        pct->setVectorF(0x4c00u, &mAmbientColorStack[mColorStackCount].x);
        mpDraw->endConstantBuffer(0x2d3u);
    }
    mColorStackCount++;
}

void nGUI::Draw::popColorConstantBuffer() {
    if (mColorStackCount == 0) {
        return;
    }
    --mColorStackCount;
    if (mColorStackCount == 0) {
        mpDraw->setFunction(0x935u, 0x935u);
    }
    if (mColorStackCount == 0 || mColorScaleStack[mColorStackCount - 1].w > 0.0f) {
        mAttr |= ATTR_VISIBLE;
    } else {
        mAttr &= ~ATTR_VISIBLE;
    }
    if (mColorStackCount != 0) {
        nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d3u, false);
        if (pct != nullptr) {
            pct->setVectorF(0x0c00u, &mColorScaleStack[mColorStackCount - 1].x);
            pct->setVectorF(0x4c00u, &mAmbientColorStack[mColorStackCount - 1].x);
            mpDraw->endConstantBuffer(0x2d3u);
        }
    }
}

void nGUI::Draw::setColorAttribute(bool valid, f32 saturation) {
    if (valid) {
        nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d4u, false);
        if (pct != nullptr) {
            MtVector4 param(saturation, saturation, saturation, 0.0f);
            pct->setVectorF(0xc00u, &param.x);
            mpDraw->endConstantBuffer(0x2d4u);
        }
        mpDraw->setFunction(0x937u, 0x6f82938u);
    } else {
        mpDraw->setFunction(0x937u, 0x937u);
    }
}

__attribute__((weak)) void nGUI::Draw::beginStencilMask(u32 type) {
    DDON_STUB("nGUI::Draw::beginStencilMask")
    /* stub */
}

void nGUI::Draw::setMatrix2D(const MtMatrix& matrix) {
    nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x6A0FC2D1u, false);
    if (pct != nullptr) {
        MtMatrix mat = matrix;
        mat.m[3].z += mBaseZ;
        pct->setMatrixF(0xB4400F01u, mat);
        mpDraw->endConstantBuffer(0x6A0FC2D1u);
    }
}

void nGUI::Draw::applyStencilMask() {
    switch (mStencilMaskStack[mStencilMaskStackCount - 1].type) {
    case nGUI::MASK_TYPE_ON:
    case nGUI::MASK_TYPE_ON_ADD:
        mStencilState = 2;
        break;
    case nGUI::MASK_TYPE_REVERSE:
    case nGUI::MASK_TYPE_REVERSE_ADD:
        mStencilState = 3;
        break;
    }
    mpDraw->setDepthStencilState(DepthStencil[mDepthState][mStencilState], mStencilStart + mStencilMaskCount);
}

void nGUI::Draw::endStencilMask() {
    mStencilMaskStackCount--;
    if (mStencilMaskStackCount == 0) {
        mStencilState = 0;
        mStencilMaskCount = 0;
        mpDraw->setDepthStencilState(DepthStencil[mDepthState][mStencilState], mStencilStart);
    } else {
        mStencilMaskCount = mStencilMaskStack[mStencilMaskStackCount - 1].maskCount;
        applyStencilMask();
    }
}

void nGUI::Draw::beginAlphaMask(u32 type) {
    nDraw::Texture* pAlphaMap = sGUI::getInstance()->mpAlphaMap;
    if (pAlphaMap == nullptr) {
        return;
    }
    mpRenderTargetBackup = mpDraw->getRenderTarget(0);
    mpDepthStencilBackup = mpDraw->getDepthStencil();
    mpDraw->setRenderTarget(pAlphaMap->getRenderTargetView(0), mpDepthStencilBackup, 0, 0);
    if (mAlphaMaskStackCount == 0) {
        mpDraw->pushContext(false);
        const nDraw::ConstantTable* pMatrixConstantTable = mpDraw->duplicateConstantBuffer(0x2d1u);
        const nDraw::ConstantTable* pWMatrixConstantTable = mpDraw->duplicateConstantBuffer(0x2d0u);
        MtRect view = mpDraw->getViewport();
        nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d0u, false);
        if (pct != nullptr) {
            f32 ivs[4] = {2.0f / (view.r - view.l), -2.0f / (view.b - view.t), -1.0f, 1.0f};
            pct->setVectorF(0xc00u, ivs);
            mpDraw->endConstantBuffer(0x2d0u);
        }
        setMatrix2D(MtMatrix::Identity);
        mpDraw->setTechnique(0xd7376b3du, 3, 0);
        mpDraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
        mpDraw->setDepthStencilState(0x1b8u, 0);
        mpDraw->setBlendState(0x2ddu, MtColor::White);
        mpDraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
        mpDraw->setInputLayout(0xfc6e2055u, 0);
        mpDraw->beginDraw();
        nGUI::VERTEX* pVertex = static_cast<nGUI::VERTEX*>(mpDraw->drawUP(4, sizeof(nGUI::VERTEX)));
        if (pVertex != nullptr) {
            pVertex[0].x = 0.0f; pVertex[0].y = 0.0f; pVertex[0].z = 0.0f; pVertex[0].color = 0;
            pVertex[1].x = view.r - view.l; pVertex[1].y = 0.0f; pVertex[1].z = 0.0f; pVertex[1].color = 0;
            pVertex[2].x = 0.0f; pVertex[2].y = view.b - view.t; pVertex[2].z = 0.0f; pVertex[2].color = 0;
            pVertex[3].x = view.r - view.l; pVertex[3].y = view.b - view.t; pVertex[3].z = 0.0f; pVertex[3].color = 0;
        }
        mpDraw->endDraw();
        mpDraw->setConstantBuffer(0x2d1u, pMatrixConstantTable, 0);
        mpDraw->setConstantBuffer(0x2d0u, pWMatrixConstantTable, 0);
        mpDraw->popContext(false);
    } else {
        mAlphaMaskApply = 0;
    }
    mAlphaMaskStack[mAlphaMaskStackCount++] = type;
    mpDraw->setFunction(0x931u, 0x5435e932u);
    mpDraw->setFunction(0x939u, 0x3e7d293au);
}

void nGUI::Draw::applyAlphaMask() {
    nDraw::Texture* pAlphaMap = sGUI::getInstance()->mpAlphaMap;
    if (pAlphaMap != nullptr) {
        mpDraw->setRenderTarget(mpRenderTargetBackup, mpDepthStencilBackup, 0, 0);
        mpDraw->setTexture(0x307a73c3u, pAlphaMap);
        nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d6u, false);
        if (pct != nullptr) {
            MtRect view = mpDraw->getViewport();
            f32 v[4] = {
                static_cast<f32>(view.l) / pAlphaMap->getWidth(),
                static_cast<f32>(view.t) / pAlphaMap->getHeight(),
                static_cast<f32>(view.r - view.l) / pAlphaMap->getWidth(),
                static_cast<f32>(view.b - view.t) / pAlphaMap->getHeight()
            };
            pct->setVectorF(0xc00u, v);
            mpDraw->endConstantBuffer(0x2d6u);
        }
        mpDraw->setFunction(0x939u, 0x7119293bu);
        mAlphaMaskApply = 1;
    }
}

void nGUI::Draw::endAlphaMask() {
    if ((::sGUI::mpInstance)->mpAlphaMap != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 124);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 124) = (t0 & 0xFFFFFFF0u) | ((t0 + 15u) & 15u);
        if (((t0 + 15u) & 15u) == 0) {
            cDraw* v0_0 = mpDraw;
            cDraw* v1_0;
            const nDraw::SHADER_STATE* v1_1;
            if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0->mDefaultStates) + 37648)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 38456))) {
                v1_0 = v0_0;
                v1_1 = v0_0->mDefaultStates;
            } else {
                if ((v0_0->mES & 128u) != 0) {
                    u32 t1 = v0_0->mStateCuePt;
                    v0_0->mStateCue[t1].index = 2353;
                    v0_0->mStateCue[t1].layout = 0;
                    unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 38456);
                    v0_0->mStateCue[t1].state = v0_0->mContext.states[2353];
                    v0_0->mStateCuePt = v0_0->mStateCuePt + 1u;
                }
                unsigned long v0_2 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v0_0->mDefaultStates) + 37648);
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 38456) = v0_2;
                v0_0->mContext.states[2353].crc = 2353;
                v0_0->mContext.sstate.modified = 1;
                v0_0->mContext.sstate.modifiedcrc = 1;
                v1_0 = mpDraw;
                v1_1 = mpDraw->mDefaultStates;
            }
            if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v1_1) + 37776)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_0) + 38584))) {
                unsigned long v2_1;
                if ((v1_0->mES & 128u) == 0) {
                    v2_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v1_1) + 37776);
                } else {
                    u32 t3 = v1_0->mStateCuePt;
                    v1_0->mStateCue[t3].index = 2361;
                    v1_0->mStateCue[t3].layout = 0;
                    unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_0) + 38584);
                    v1_0->mStateCue[t3].state = v1_0->mContext.states[2361];
                    v1_0->mStateCuePt = v1_0->mStateCuePt + 1u;
                    v2_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v1_0->mDefaultStates) + 37776);
                }
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_0) + 38584) = v2_1;
                v1_0->mContext.states[2361].crc = 2361;
                v1_0->mContext.sstate.modified = 1;
                v1_0->mContext.sstate.modifiedcrc = 1;
            }
            mAlphaMaskApply = 0;
        }
    }
}

const MtDTI& nGUI::Draw::getDTI() const {
    return nGUI::Draw::DTI;
}

void nGUI::Draw::setMatrix3D(const MtMatrix& matrix) {
    nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x6A0FC2D1u, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xB4400F01u, matrix);
        mpDraw->endConstantBuffer(0x6A0FC2D1u);
    }
}

void nGUI::Draw::setBlendState(nGUI::BlendState::BLEND_MODE mode) {
    const nGUI::BlendState::BLEND_DATA& data = nGUI::BlendState::getBlendData(mode);
    if ((mStencilState == STENCIL_STATE_WRITE || mStencilState == STENCIL_STATE_UPDATE) && !(mAttr & ATTR_3D)) {
        mpDraw->setAlphaTest(true, nDraw::CMP_GREATER, 0, true);
        mpDraw->setBlendState(331624849, MtColor(0));
    } else {
        mpDraw->setAlphaTest(data.alphaTest, nDraw::CMP_GREATER, 0, true);
        if (mAlphaMaskStackCount == 0 || mAlphaMaskApply) {
            mpDraw->setBlendState(data.handle, MtColor::White);
        } else if (mAlphaMaskStackCount == 1) {
            mpDraw->setBlendState(0xe72752dd, MtColor::White);
        } else if (mAlphaMaskStack[mAlphaMaskStackCount - 1] == nGUI::MASK_TYPE_ALPHA) {
            mpDraw->setBlendState(0xee62b2de, MtColor::White);
        } else if (mAlphaMaskStack[mAlphaMaskStackCount - 1] == nGUI::MASK_TYPE_ALPHA_ADD) {
            mpDraw->setBlendState(0xdfa1c2df, MtColor::White);
        }
    }
}

void nGUI::Draw::setWorldMatrix(const MtMatrix& mat, u32 type) {
    if (mBillboard != type || type != 0) {
        mBillboard = type;
        nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d0u, false);
        if (pct != nullptr) {
            pct->setMatrixF(0xF00u, &mat.m[0].x);
            mpDraw->endConstantBuffer(0x2d0u);
        }
    }
}

void nGUI::Draw::setSamplerState(nGUI::SamplerState::SAMPLER_MODE state, bool useGUIWrap) {
    cDraw* v0_2 = mpDraw;
    const unsigned int* v0_1;
    if (static_cast<int>(state) <= 3) {
        v0_1 = &::nGUI::SamplerState::SAMPLER_DATA[state];
    } else {
        v0_1 = ::nGUI::SamplerState::SAMPLER_DATA;
    }
    unsigned int v1_3 = *v0_1;
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&v0_2->mDefaultStates[v1_3 & 4095u]) + 0)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2) + 12456))) {
        if ((v0_2->mES & 128u) != 0) {
            u32 t0 = v0_2->mStateCuePt;
            v0_2->mStateCue[t0].index = 728;
            v0_2->mStateCue[t0].layout = 0;
            unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2) + 12456);
            v0_2->mStateCue[t0].state = v0_2->mContext.states[728];
            v0_2->mStateCuePt = v0_2->mStateCuePt + 1u;
        }
        unsigned long v1_4 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&v0_2->mDefaultStates[v1_3 & 4095u]) + 0);
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_2) + 12456) = v1_4;
        v0_2->mContext.states[728].crc = v1_3 ^ 0xFD6D5000u;
        v0_2->mContext.sstate.modified = 1;
        v0_2->mContext.sstate.modifiedcrc = 1;
    }
    unsigned int v3_0;
    if (static_cast<unsigned int>(state) > 3) {
        v3_0 = 0xC058592E;
    } else {
        if (!useGUIWrap) {
            v3_0 = 0xC058592E;
        } else {
            v3_0 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 0xF6EE292F; case 1u: return 0x40F4930; case 2u: return 0xF6EE292F; case 3u: return 0x40F4930; default: return 0xF6EE292F; } }(state);
        }
    }
    cDraw* v4_1 = mpDraw;
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&v4_1->mDefaultStates[v3_0 & 4095u]) + 0)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v4_1) + 38408))) {
        if ((v4_1->mES & 128u) != 0) {
            u32 t2 = v4_1->mStateCuePt;
            v4_1->mStateCue[t2].index = 2350;
            v4_1->mStateCue[t2].layout = 0;
            unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v4_1) + 38408);
            v4_1->mStateCue[t2].state = v4_1->mContext.states[2350];
            v4_1->mStateCuePt = v4_1->mStateCuePt + 1u;
        }
        unsigned long v4_4 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&v4_1->mDefaultStates[v3_0 & 4095u]) + 0);
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v4_1) + 38408) = v4_4;
        v4_1->mContext.states[2350].crc = v3_0 ^ 0xC0585000u;
        v4_1->mContext.sstate.modified = 1;
        v4_1->mContext.sstate.modifiedcrc = 1;
    }
}

void nGUI::Draw::setFontTexture(nDraw::Texture* pTexture) {
    if (mpFontTexture != pTexture) {
        nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d5u, false);
        if (pct != nullptr) {
            const f32 inv[2] = {1.0f / pTexture->getWidth(), 1.0f / pTexture->getHeight()};
            pct->setVectorF(0x4400u, inv);
            mpDraw->endConstantBuffer(0x2d5u);
        }
        mpDraw->setTexture(0x5be8c3c1u, pTexture);
        mpTexture = nullptr;
        mpFontTexture = pTexture;
    }
}

void nGUI::Draw::setTexture(nGUI::TEXTURE* texture) {
    if (mpTexture != texture) {
        rTexture* pTexture = texture->pTexture;
        mpDraw->setTexture(0x5be8c3c1u, pTexture->getHandle());
        if (texture->resize) {
            nDraw::ConstantTable* pct = mpDraw->beginConstantBuffer(0x2d5u, false);
            if (pct != nullptr) {
                const f32 inv[2] = { pTexture->getInvWidth(), pTexture->getInvHeight() };
                const f32 clamp[4] = {
                    static_cast<f32>(texture->l) * inv[0],
                    static_cast<f32>(texture->t) * inv[1],
                    static_cast<f32>(texture->r) * inv[0],
                    static_cast<f32>(texture->b) * inv[1]
                };
                pct->setVectorF(0x0c00u, clamp);
                pct->setVectorF(0x4400u, inv);
                mpDraw->endConstantBuffer(0x2d5u);
            }
        } else {
            mpDraw->setConstantBuffer(0x2d5u, reinterpret_cast<const nDraw::ConstantTable*>(texture->clamp), 0);
        }
        mpTexture = texture;
        mpFontTexture = nullptr;
    }
}

