// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <xtgmath.h>
#include "uFog.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "rImplicitSurface.h"
#include "rModel.h"
#include "rTexture.h"
#include "sRender.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uFog::MyDTI::newInstance() const {
    return nullptr;
}

void uFog::usage() {
}

uFog::uFog() {
    DDON_STUB("uFog::uFog")
    /* stub */
}

uFog::~uFog() {
    if (mpHeightMap != nullptr) {
        mpHeightMap->release();
        mpHeightMap = nullptr;
    }
    if (mpImplicitSurface != nullptr) {
        mpImplicitSurface->release();
        mpImplicitSurface = nullptr;
    }
    if (mpModel != nullptr) {
        mpModel->release();
        mpModel = nullptr;
    }
    if (mpFogFrontDepth != nullptr) {
        mpFogFrontDepth->release();
        mpFogFrontDepth = nullptr;
    }
    if (mpFogBackDepth != nullptr) {
        mpFogBackDepth->release();
        mpFogBackDepth = nullptr;
    }
    if (mpFogFrontDepthSmall != nullptr) {
        mpFogFrontDepthSmall->release();
        mpFogFrontDepthSmall = nullptr;
    }
    if (mpFogBackDepthSmall != nullptr) {
        mpFogBackDepthSmall->release();
        mpFogBackDepthSmall = nullptr;
    }
    if (mpDummy != nullptr) {
        mpDummy->release();
        mpDummy = nullptr;
    }
    (sScene::mpInstance)->sScene::detach(static_cast<cUnit*>(this));
}

void uFog::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRenderType", reinterpret_cast<s32*>(&mRenderType), 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightType", reinterpret_cast<s32*>(&mHeightType), 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLegacyMode", &mLegacyMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightStart", &mHeightStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightEnd", &mHeightEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightDensity", &mHeightDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightColor", &mHeightColor, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpHeightMap", "resource", static_cast<void*>(&mpHeightMap), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightSlopeBias", &mHeightSlopeBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVScale", &mUVScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVOffset", &mUVOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpImplicitSurface", "resource", static_cast<void*>(&mpImplicitSurface), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpModel", "resource", static_cast<void*>(&mpModel), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseHighPrecisionModel", &mUseHighPrecisionModel, 0u, 0u);
}

MtUI* uFog::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

u64 uFog::getSystemUnitGroup() const {
    return 8;
}

void uFog::copyRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size) {
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv;
    };
    pdraw->setViewport(dst_rect);
    // workaround
    pdraw->setInputLayout(0xd6c17009, 0);
    f32 sl = static_cast<f32>(src_rect.l) / static_cast<f32>(src_size.w);
    f32 st = static_cast<f32>(src_rect.t) / static_cast<f32>(src_size.h);
    f32 sr = static_cast<f32>(src_rect.r) / static_cast<f32>(src_size.w);
    f32 sb = static_cast<f32>(src_rect.b) / static_cast<f32>(src_size.h);
    f32 pixelofsx = 0.0f;
    f32 pixelofsy = 0.0f;
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->beginDraw();
    VERTEX* vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[0].uv = MtFloat2(sl, st);
        vertices[1].pos = MtFloat2(-1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[1].uv = MtFloat2(sl, sb);
        vertices[2].pos = MtFloat2(1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[2].uv = MtFloat2(sr, st);
        vertices[3].pos = MtFloat2(1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[3].uv = MtFloat2(sr, sb);
    }
    pdraw->endDraw();
}

__attribute__((weak)) void uFog::drawDepth(cDraw* pdraw) {
    DDON_STUB("uFog::drawDepth")
    /* stub */
}

void uFog::drawImplicitSurface(cDraw* pdraw) {
    if (mpImplicitSurface == nullptr) {
        return;
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x173u, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xE00u, mWmat.transpose());
    }
    pdraw->endConstantBuffer(0x173u);
    pdraw->setFunction(0x50Au, 0xD3D3750Bu);
    pdraw->setFunction(0x61Cu, 0x61Cu);
    // workaround
    pdraw->setTechnique(0xD9F30B2Au, 0, 0u);
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    pdraw->setInputLayout(0xA7D7D036u, 0u);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLELIST);
    pdraw->setTechnique(0x25FCFB26u, 0, 0u);
    const rImplicitSurface::PRIMITIVE_INFO* p_prim_info = mpImplicitSurface->getPrimitiveInfo();
    const u32 info_num = mpImplicitSurface->getPrimitiveInfoNum();
    if (info_num == 0) {
        return;
    }
    pdraw->setIndexBuffer(mpImplicitSurface->getIB(), 0u);
    pdraw->setVertexBuffer(0u, mpImplicitSurface->getVB(), p_prim_info->vertex_stride, 0u);
    pdraw->beginDraw();
    for (u32 i = 0; i < info_num; i++) {
        const rImplicitSurface::PRIMITIVE_INFO& prim = p_prim_info[i];
        if (pdraw->intersectAABB(prim.aabb) > 0) {
            pdraw->drawIndexed(prim.index_count, prim.index_base, prim.vertex_base);
        }
    }
    pdraw->endDraw();
}

void uFog::drawModel(cDraw* pdraw) {
    if (mpModel == nullptr) {
        return;
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x173u, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xE00u, mWmat.transpose());
    }
    pdraw->endConstantBuffer(0x173u);
    pdraw->setFunction(0x50Au, 0xD3D3750Bu);
    pdraw->setFunction(0x61Cu, 0x61Cu);
    const rModel::PRIMITIVE_INFO* pprim = mpModel->mPrimitiveInfo;
    u32 prim_num = mpModel->getPrimitiveNum();
    nDraw::VertexBuffer* pvbuf = mpModel->getVertexBuffer();
    pdraw->setIndexBuffer(mpModel->mpIndexBuffer, 0u);
    // workaround
    pdraw->setTechnique(0xD9F30B2Au, 0, 0u);
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    for (u32 i = 0; i < prim_num; i++) {
        const rModel::PRIMITIVE_INFO* pbase = &pprim[i];
        if (pbase->bridge) {
            continue;
        }
        pdraw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(pprim->topology));
        pdraw->setInputLayout(pbase->inputlayout, 0u);
        pdraw->setVertexBuffer(0u, pvbuf, pbase->vertex_stride, pbase->vertex_base);
        pdraw->beginDraw();
        pdraw->drawIndexed(pbase->index_num, pbase->index_ofs, pbase->index_base);
        pdraw->endDraw();
    }
}

void uFog::move() {
    mWmat.setRotateQuaternion(mQuat);
    mWmat.m[3] = MtVector4(mPos, 1.0f);
    mWmat.m[0] *= mScale.x;
    mWmat.m[1] *= mScale.y;
    mWmat.m[2] *= mScale.z;
}

void uFog::moveAfter() {
    mFogParam.FogHDensity = mHeightDensity;
    mFogParam.FogHColor.x = mHeightColor.x;
    mFogParam.FogHColor.y = mHeightColor.y;
    mFogParam.FogHColor.z = mHeightColor.z;
    mFogParam.FogHStart = mHeightStart;
    if ((mHeightEnd - mHeightStart) == 0.0f) {
        mFogParam.FogHInvRange = 0.0f;
    } else {
        mFogParam.FogHInvRange = 1.0f / (mHeightEnd - mHeightStart);
    }
    mFogParam.FogUVOffset = mUVOffset;
    mFogParam.FogUVScale = mUVScale * 0.001f;
    if (mpHeightMap == nullptr) {
        mFogParam.FogHSlopeBias = 0.0f;
    } else {
        mFogParam.FogHSlopeBias = mHeightSlopeBias * (0.25f * static_cast<float>((mpHeightMap->mOrgWidth < mpHeightMap->mOrgHeight) ? mpHeightMap->mOrgHeight : mpHeightMap->mOrgWidth));
    }
    if ((sScene::mpInstance)->mIsUberFog) {
        if (mHeightType == HEIGHT_WORLD_Y) {
            mHeightFunction = 0x805264E0;
            mHeightVTFFunction = 0x805264E0;
            mFogParam.FogWorldYRate = 1.0f;
            mFogParam.FogDistanceRate = 0.0f;
        } else {
            if (mHeightType == HEIGHT_DISTANCE) {
                mHeightFunction = 0x805264E0;
                mHeightVTFFunction = 0x805264E0;
                mFogParam.FogWorldYRate = 0.0f;
                mFogParam.FogDistanceRate = 1.0f;
            } else {
                mHeightFunction = 0x805264E0;
                mHeightVTFFunction = 0x805264E0;
                mFogParam.FogWorldYRate = 0.0f;
                mFogParam.FogDistanceRate = 0.0f;
                mFogParam.FogHDensity = 0.0f;
            }
        }
    } else {
        if (mHeightType != HEIGHT_VOLUME) {
            if (mHeightType == HEIGHT_DISTANCE) {
                mHeightFunction = 0xE05F34E1;
                mHeightVTFFunction = 0xE05F34E1;
            } else {
                if (mHeightType == HEIGHT_WORLD_Y) {
                    mHeightFunction = 0x805264E0;
                    mHeightVTFFunction = 0x805264E0;
                } else {
                    mHeightFunction = 0x4A0DC4DE;
                    mHeightVTFFunction = 0xD683E4DF;
                }
            }
        } else {
            if ((mpModel == nullptr) && (mpImplicitSurface == nullptr)) {
                mHeightFunction = 0x8A91E4E2;
                mHeightVTFFunction = 0x8A91E4E2;
            } else {
                if (mUseHighPrecisionModel) {
                    mHeightFunction = 0x1B2264E5;
                } else {
                    mHeightFunction = 0xAB9514E3;
                }
                mHeightVTFFunction = 0xD683E4DF;
            }
        }
    }
}

void uFog::sync() {
    if (mpModel == nullptr) {
        if (mpImplicitSurface != nullptr) {
            if (mpFogFrontDepth == nullptr) {
                mpFogFrontDepth = new (16u) nDraw::Texture(static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh), static_cast<u32>((sRender::mpInstance)->mScreenSize.wh >> 32), 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 130u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
            }
            if (mUseHighPrecisionModel) {
                if (mpFogBackDepth == nullptr) {
                    mpFogBackDepth = new (16u) nDraw::Texture(static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh), static_cast<u32>((sRender::mpInstance)->mScreenSize.wh >> 32), 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 130u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
                }
            } else {
                if (mpFogBackDepth != nullptr) {
                    mpFogBackDepth->release();
                    mpFogBackDepth = nullptr;
                    if (mpFogBackDepthSmall != nullptr) {
                        mpFogBackDepthSmall->release();
                        mpFogBackDepthSmall = nullptr;
                    }
                }
            }
        } else {
            if (mpFogFrontDepth != nullptr) {
                mpFogFrontDepth->release();
                mpFogFrontDepth = nullptr;
            }
            if (mpFogBackDepth != nullptr) {
                mpFogBackDepth->release();
                mpFogBackDepth = nullptr;
            }
            if (mpFogFrontDepthSmall != nullptr) {
                mpFogFrontDepthSmall->release();
                mpFogFrontDepthSmall = nullptr;
            }
            if (mpFogBackDepthSmall != nullptr) {
                mpFogBackDepthSmall->release();
                mpFogBackDepthSmall = nullptr;
            }
            if (mpDummy != nullptr) {
                mpDummy->release();
                mpDummy = nullptr;
            }
        }
    } else {
        if (mpFogFrontDepth == nullptr) {
            mpFogFrontDepth = new (16u) nDraw::Texture(static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh), static_cast<u32>((sRender::mpInstance)->mScreenSize.wh >> 32), 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 130u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
        }
        if (mUseHighPrecisionModel) {
            if (mpFogBackDepth == nullptr) {
                mpFogBackDepth = new (16u) nDraw::Texture(static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh), static_cast<u32>((sRender::mpInstance)->mScreenSize.wh >> 32), 1u, 1u, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 130u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
            }
        } else {
            if (mpFogBackDepth != nullptr) {
                mpFogBackDepth->release();
                mpFogBackDepth = nullptr;
                if (mpFogBackDepthSmall != nullptr) {
                    mpFogBackDepthSmall->release();
                    mpFogBackDepthSmall = nullptr;
                }
            }
        }
    }
}

MtObject* uColorFog::MyDTI::newInstance() const {
    return new (16u) uColorFog;
}

uColorFog::~uColorFog() {
    if (mpFogTable == nullptr) {
        return;
    }
    mpFogTable->release();
    mpFogTable = nullptr;
}

void uColorFog::createProperty(MtPropertyList& s) {
    this->uFog::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDistanceType", reinterpret_cast<s32*>(&mDistanceType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeBase", &mRangeBase, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDensity", &mDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mExponentDensity", &mExponentDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseBlend", &mDiffuseBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseBlendFactor", &mDiffuseBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurve", &mCurve, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogColorType", reinterpret_cast<s32*>(&mFogColorType), 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRCurve", &mRCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGCurve", &mGCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBCurve", &mBCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFogTable", reinterpret_cast<MtObject* *>(&mpFogTable), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 2048u, 0u);
}

MtUI* uColorFog::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uColorFog::moveAfter() {
    uFog::moveAfter();
    mFogParam.FogColor.x = mColor.x;
    mFogParam.FogColor.y = mColor.y;
    mFogParam.FogColor.z = mColor.z;
    mFogParam.FogDensity = mDensity;
    mFogParam.FogStart = mStart;
    if (mDiffuseBlend) {
        mFogParam.FogDiffuseBlend = mDiffuseBlendFactor;
    } else {
        mFogParam.FogDiffuseBlend = 0.0f;
    }
    if (mDistanceType == DISTANCE_EXP || mDistanceType == DISTANCE_EXP2 || mDistanceType == DISTANCE_REVEXP || mDistanceType == DISTANCE_REVEXP2) {
        mFogParam.FogInvRange = static_cast<f32>(1.0 / pow(static_cast<double>(mExponentDensity), 4.0));
    } else {
        mFogParam.FogInvRange = 1.0f / (mEnd - mStart);
    }
    if (sScene::getInstance()->mIsUberFog2) {
        if (mFogColorType == COLOR_TABLE) {
            mFogColorType = COLOR_CONSTANT;
        } else {
            mFogFunction = 0x596EA4F8;
            mFogVTFFunction = 0x7C35F4FF;
            if (mRangeBase) {
                mFogParam.FogDistanceEstRate = 0.0f;
            } else {
                mFogParam.FogDistanceEstRate = 1.0f;
            }
        }
    } else {
        if (mFogColorType == COLOR_TABLE) {
            if (mDistanceType == DISTANCE_TABLE) {
                if (mRangeBase) {
                    mFogFunction = 0x2E4234F6;
                    mFogVTFFunction = 0x96175500;
                } else {
                    mFogFunction = 0x72E314F7;
                    mFogVTFFunction = 0xF5A4A501;
                }
            } else {
                if (mRangeBase) {
                    mFogFunction = 0x19E3D4F4;
                    mFogVTFFunction = 0x2C23D4FD;
                } else {
                    mFogFunction = 0x311544F5;
                    mFogVTFFunction = 0x2F1C54FE;
                }
            }
        } else {
            if (mRangeBase) {
                mFogFunction = 0x16C024F2;
                mFogVTFFunction = 0x5095A4FB;
            } else {
                mFogFunction = 0x6B37D4F3;
                mFogVTFFunction = 0xE97724FC;
            }
        }
    }
    if (sScene::getInstance()->mIsUberFog) {
        mDistanceFunction = 0xF94A94E8;
        if (mDistanceType == DISTANCE_NONE) {
            mFogParam.FogLinearRate = 0.0f;
        } else {
            mFogParam.FogLinearRate = 1.0f;
        }
    } else {
        switch (mDistanceType) {
        case DISTANCE_LINEAR:
            mDistanceFunction = 0xF94A94E8;
            break;
        case DISTANCE_EXP:
            mDistanceFunction = 0xF73624E9;
            break;
        case DISTANCE_EXP2:
            mDistanceFunction = 0xF6E874EA;
            break;
        case DISTANCE_REVEXP:
            mDistanceFunction = 0xB85E74EB;
            break;
        case DISTANCE_REVEXP2:
            mDistanceFunction = 0xB3DDE4EC;
            break;
        case DISTANCE_TABLE:
            mDistanceFunction = 0x4CDD94ED;
            break;
        default:
            mDistanceFunction = 0x25F1B4E7;
            break;
        }
    }
    if (mDistanceType == DISTANCE_NONE && mHeightType == HEIGHT_NONE) {
        mFogFunction = 0x5D2414EF;
    }
}

__attribute__((weak)) void uColorFog::draw(cDraw* pdraw) {
    DDON_STUB("uColorFog::draw")
    /* stub */
}

__attribute__((weak)) void uColorFog::setState(cDraw* pdraw) {
    DDON_STUB("uColorFog::setState")
    /* stub */
}

bool uColorFog::isValidDrawBySystem() const {
    return (sRender::mpInstance)->mIsDrawFogArray[0];
}

MtObject* uLightScatteringFog::MyDTI::newInstance() const {
    return new (16u) uLightScatteringFog;
}

uLightScatteringFog::~uLightScatteringFog() {
}

__attribute__((weak)) void uLightScatteringFog::moveAfter() {
    DDON_STUB("uLightScatteringFog::moveAfter")
    /* stub */
}

__attribute__((weak)) void uLightScatteringFog::draw(cDraw* pdraw) {
    DDON_STUB("uLightScatteringFog::draw")
    /* stub */
}

__attribute__((weak)) void uLightScatteringFog::setState(cDraw* pdraw) {
    DDON_STUB("uLightScatteringFog::setState")
    /* stub */
}

bool uLightScatteringFog::isValidDrawBySystem() const {
    return (sRender::mpInstance)->mIsDrawFogArray[1];
}

MtUI* uLightScatteringFog::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uLightScatteringFog::createProperty(MtPropertyList& s) {
    this->uFog::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRaylieghScattering", &mRaylieghScattering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMeiScattering", &mMeiScattering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMeiDirective", &mMeiDirective, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDensity", &mDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColor", &mSunColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunDir", &mSunDir, 0u, 0u);
}

const MtDTI& uFog::getDTI() const {
    return uFog::DTI;
}

void uFog::getDrawUnitState(u32& type, u32& priority) const {
    type = 5;
    priority = 0;
}

bool uFog::isValidDrawBySystem() const {
    return true;
}

const MtDTI& uColorFog::getDTI() const {
    return uColorFog::DTI;
}

const MtDTI& uLightScatteringFog::getDTI() const {
    return uLightScatteringFog::DTI;
}

inline uFog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFog::MyDTI uFog::DTI("uFog", &::cUnit::DTI, 448ul, 0u, 1u);

inline uColorFog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uColorFog::MyDTI uColorFog::DTI("uColorFog", &::uFog::DTI, 784ul, 0u, 0u);

inline uLightScatteringFog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLightScatteringFog::MyDTI uLightScatteringFog::DTI("uLightScatteringFog", &::uFog::DTI, 608ul, 0u, 0u);

