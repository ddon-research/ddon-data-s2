// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <ymath.h>
#include "uFilter.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDraw.h"
#include "nDrawBlendState.h"
#include "nDrawConstantTable.h"
#include "nDrawDepthStencilState.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "rTexture.h"
#include "sCamera.h"
#include "sRender.h"
#include "sResource.h"
#include "sScene.h"
#include "sUnit.h"
#include "uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool uBloomFilter::mCTREmulation;

MtObject* uFilter::MyDTI::newInstance() const {
    return nullptr;
}

uFilter::uFilter() {
    mDrawMode = 1;
    mPass = 5;
    mPriority = 1;
    mScreenLayer = 0;
}

uFilter::~uFilter() {
}

void uFilter::setSampleCount(cDraw* pdraw, u32 nSamples) {
    static const SO_HANDLE func[33] = {
        1120449714,
        1944839347,
        3874505908,
        2516133045,
        3701675190,
        2947183799,
        984732856,
        1236841657,
        3093406906,
        3412640955,
        2962330812,
        3281581245,
        1451447486,
        629814463,
        1825572032,
        534340801,
        2328020162,
        4190872771,
        135443652,
        2065421509,
        1705878726,
        379897031,
        2210358472,
        4038460617,
        3119264970,
        3404027083,
        1610544332,
        754422989,
        3710813390,
        2921850063,
        3602494672,
        2779829457,
        816542930,
    };
    if (nSamples > 32u) {
        if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 19744)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040))) {
            if ((pdraw->mES & 128u) != 0) {
                u32 t0 = pdraw->mStateCuePt;
                pdraw->mStateCue[t0].index = 1202;
                pdraw->mStateCue[t0].layout = 0;
                unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040);
                pdraw->mStateCue[t0].state = pdraw->mContext.states[1202];
                pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 19744);
                pdraw->mContext.states[1202].crc = 0x7263C4D2;
                pdraw->mContext.sstate.modified = 1;
                pdraw->mContext.sstate.modifiedcrc = 1;
            } else {
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 19744);
                pdraw->mContext.states[1202].crc = 0x7263C4D2;
                pdraw->mContext.sstate.modified = 1;
                pdraw->mContext.sstate.modifiedcrc = 1;
            }
        }
    } else {
        const unsigned int t2 = func[nSamples];
        if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&pdraw->mDefaultStates[t2 & 4095u]) + 0)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040))) {
            if ((pdraw->mES & 128u) != 0) {
                u32 t3 = pdraw->mStateCuePt;
                pdraw->mStateCue[t3].index = 1202;
                pdraw->mStateCue[t3].layout = 0;
                unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040);
                pdraw->mStateCue[t3].state = pdraw->mContext.states[1202];
                pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&pdraw->mDefaultStates[t2 & 4095u]) + 0);
                pdraw->mContext.states[1202].crc = t2 ^ 0x42C8B000u;
                pdraw->mContext.sstate.modified = 1;
                pdraw->mContext.sstate.modifiedcrc = 1;
            } else {
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 20040) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&pdraw->mDefaultStates[t2 & 4095u]) + 0);
                pdraw->mContext.states[1202].crc = t2 ^ 0x42C8B000u;
                pdraw->mContext.sstate.modified = 1;
                pdraw->mContext.sstate.modifiedcrc = 1;
            }
        }
    }
}

void uFilter::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPass", &mPass, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScreenLayer", &mScreenLayer, 0u, 0u);
}

MtUI* uFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

u64 uFilter::getSystemUnitGroup() const {
    return 1;
}

void uFilter::drawImage(cDraw* pdraw, const MtRect& dstRect, const MtRect& srcRect, const MtSize& srcTex, MtColor c, f32 tl, f32 tt, f32 tw, f32 th) {
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv0;
        MtFloat2 uv1;
        MtColor col;
    };
    pdraw->setViewport(dstRect);
    // workaround
    pdraw->setInputLayout(0x97c15006, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    f32 sl = (f32)srcRect.l / (f32)srcTex.w;
    f32 st = (f32)srcRect.t / (f32)srcTex.h;
    f32 sr = (f32)srcRect.r / (f32)srcTex.w;
    f32 sb = (f32)srcRect.b / (f32)srcTex.h;
    f32 pixelofsx = 0.0f;
    f32 pixelofsy = 0.0f;
    pdraw->beginDraw();
    VERTEX* vertices = (VERTEX*)pdraw->drawUP(4, sizeof(VERTEX));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[0].uv0 = MtFloat2(sl, st);
        vertices[0].uv1 = MtFloat2(tl, tt);
        vertices[0].col = c;
        vertices[1].pos = MtFloat2(-1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[1].uv0 = MtFloat2(sl, sb);
        vertices[1].uv1 = MtFloat2(tl, th);
        vertices[1].col = c;
        vertices[2].pos = MtFloat2(1.0f + pixelofsx, 1.0f + pixelofsy);
        vertices[2].uv0 = MtFloat2(sr, st);
        vertices[2].uv1 = MtFloat2(tw, tt);
        vertices[2].col = c;
        vertices[3].pos = MtFloat2(1.0f + pixelofsx, -1.0f + pixelofsy);
        vertices[3].uv0 = MtFloat2(sr, sb);
        vertices[3].uv1 = MtFloat2(tw, th);
        vertices[3].col = c;
    }
    pdraw->endDraw();
}

void uFilter::copyRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size) {
    pdraw->setViewport(dst_rect);
    drawRegion(pdraw, dst_rect, src_rect, src_size);
}

void uFilter::drawRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size) {
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv;
    };
    // workaround
    pdraw->setInputLayout(0xd6c17009, 0);
    f32 sl = (f32)src_rect.l / (f32)src_size.w;
    f32 st = (f32)src_rect.t / (f32)src_size.h;
    f32 sr = (f32)src_rect.r / (f32)src_size.w;
    f32 sb = (f32)src_rect.b / (f32)src_size.h;
    f32 pixelofsx = 0.0f;
    f32 pixelofsy = 0.0f;
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->beginDraw();
    VERTEX* vertices = (VERTEX*)pdraw->drawUP(4, sizeof(VERTEX));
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

void uFilter::drawImage(cDraw* pdraw, f32 off_x, f32 off_y, MtColor c, f32 tl, f32 tt, f32 tw, f32 th) {
    struct VERTEX {
        MtFloat2 pos;
        MtFloat2 uv0;
        MtFloat2 uv1;
        MtColor col;
    };
    // workaround
    pdraw->setInputLayout(0x97c15006, 0);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->beginDraw();
    VERTEX* vertices = static_cast<VERTEX*>(pdraw->drawUP(4, sizeof(VERTEX)));
    if (vertices != nullptr) {
        vertices[0].pos = MtFloat2(-1.0f - off_x, 1.0f + off_y);
        vertices[0].uv0 = MtFloat2(0.0f, 0.0f);
        vertices[0].uv1 = MtFloat2(tl, tt);
        vertices[0].col = c;
        vertices[1].pos = MtFloat2(-1.0f - off_x, -1.0f + off_y);
        vertices[1].uv0 = MtFloat2(0.0f, 1.0f);
        vertices[1].uv1 = MtFloat2(tl, th);
        vertices[1].col = c;
        vertices[2].pos = MtFloat2(1.0f - off_x, 1.0f + off_y);
        vertices[2].uv0 = MtFloat2(1.0f, 0.0f);
        vertices[2].uv1 = MtFloat2(tw, tt);
        vertices[2].col = c;
        vertices[3].pos = MtFloat2(1.0f - off_x, -1.0f + off_y);
        vertices[3].uv0 = MtFloat2(1.0f, 1.0f);
        vertices[3].uv1 = MtFloat2(tw, th);
        vertices[3].col = c;
    }
    pdraw->endDraw();
}

f32 uFilter::calcCullingAngleRate(f32 CullingRate, f32 CullingAngleStart, f32 CullingAngleEnd, bool CullingBothDir, bool CullingOverlap, const MtVector3& CameraDir, const MtVector3& ParticleDir) {
    MtVector3 particleDir = ParticleDir.normalize();
    f32 value = CameraDir.innerProduct(particleDir);
    if (value < -1.0f) {
        value = -1.0f;
    } else if (value > 1.0f) {
        value = 1.0f;
    }
    value = acosf(value);
    f32 cullingAngleRate = 0.0f;
    if (value <= CullingAngleStart) {
        cullingAngleRate = 1.0f;
    } else if (value >= CullingAngleEnd) {
        cullingAngleRate = 0.0f;
    } else {
        cullingAngleRate = 1.0f - (value - CullingAngleStart) / (CullingAngleEnd - CullingAngleStart);
    }
    if (CullingBothDir) {
        value = CameraDir.innerProduct(-particleDir);
        if (value < -1.0f) {
            value = -1.0f;
        } else if (value > 1.0f) {
            value = 1.0f;
        }
        value = acosf(value);
        f32 cullingAngleRateRev = 0.0f;
        if (value <= CullingAngleStart) {
            cullingAngleRateRev = 1.0f;
        } else if (value >= CullingAngleEnd) {
            cullingAngleRateRev = 0.0f;
        } else {
            cullingAngleRateRev = 1.0f - (value - CullingAngleStart) / (CullingAngleEnd - CullingAngleStart);
        }
        if (CullingOverlap) {
            if (cullingAngleRate > cullingAngleRateRev) {
                cullingAngleRate = cullingAngleRateRev;
            }
        } else {
            if (cullingAngleRate < cullingAngleRateRev) {
                cullingAngleRate = cullingAngleRateRev;
            }
        }
    }
    return (1.0f - CullingRate) * cullingAngleRate + CullingRate;
}

f32 uFilter::calcScreenAttenuate(cDraw* pDraw, f32 ScreenAttenuateRate, f32 ScreenAttenuateDist, const MtVector3& Pos) {
    MtVector4 scrnPos = pDraw->getSVPosition(Pos);
    if (scrnPos.w >= 0.0f) {
        f32 rate = 1.0f;
        MtRect scrnRect = pDraw->getViewport();
        f32 scrnW = static_cast<f32>(scrnRect.w());
        f32 scrnH = static_cast<f32>(scrnRect.h());
        f32 scrnDistX = 0.0f;
        f32 scrnDistY = 0.0f;
        if (scrnPos.x < 0.0f) {
            scrnDistX = -scrnPos.x;
        } else if (scrnPos.x > scrnW) {
            scrnDistX = scrnPos.x - scrnW;
        }
        if (scrnPos.y < 0.0f) {
            scrnDistY = -scrnPos.y;
        } else if (scrnPos.y > scrnH) {
            scrnDistY = scrnPos.y - scrnH;
        }
        if (scrnDistX > 0.0f || scrnDistY > 0.0f) {
            if (scrnDistX > 0.0f) {
                if (scrnDistX < ScreenAttenuateDist) {
                    rate *= 1.0f - scrnDistX / ScreenAttenuateDist;
                } else {
                    rate = 0.0f;
                }
            }
            if (scrnDistY > 0.0f) {
                if (scrnDistY < ScreenAttenuateDist) {
                    rate *= 1.0f - scrnDistY / ScreenAttenuateDist;
                } else {
                    rate = 0.0f;
                }
            }
        }
        return (1.0f - ScreenAttenuateRate) * rate + ScreenAttenuateRate;
    }
    return 0.0f;
}

__attribute__((weak)) MtObject* uDOFFilter::MyDTI::newInstance() const {
    DDON_STUB("uDOFFilter::MyDTI::newInstance")
    return nullptr;
}

uDOFFilter::~uDOFFilter() {
    for (s32 i = 0; i < 2; i++) {
        if (mpTempTexture[i] != nullptr) {
            mpTempTexture[i]->release();
            mpTempTexture[i] = nullptr;
        }
    }
    if (mpTempAccTexture != nullptr) {
        mpTempAccTexture->release();
        mpTempAccTexture = nullptr;
    }
    if (mpDiaphragm != nullptr) {
        mpDiaphragm->release();
        mpDiaphragm = nullptr;
    }
    if (mpGSDOFBlendState != nullptr) {
        mpGSDOFBlendState->release();
        mpGSDOFBlendState = nullptr;
    }
    if (mpGSDOFDepthState != nullptr) {
        mpGSDOFDepthState->release();
        mpGSDOFDepthState = nullptr;
    }
}

void uDOFFilter::move() {
}

void uDOFFilter::sync() {
    if (!(sRender::mpInstance)->mSRGBEnable) {
        if (mbGSDOF) {
            if (mpDiaphragm == nullptr) {
                mpDiaphragm = static_cast<rTexture*>((sResource::mpInstance)->create(rTexture::DTI, "system\\texture\\diaphragm_MM", 1u));
            }
            if (mpTempAccTexture == nullptr) {
                mpTempAccTexture = new (16u) nDraw::Texture(uDOFFilter::DTI.mName, "TempTexture", static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh), static_cast<u32>((sRender::mpInstance)->mScreenSize.wh >> 32), 1u, 1u, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        } else {
            if (mpTempTexture[0] == nullptr) {
                mpTempTexture[0] = new (16u) nDraw::Texture(uDOFFilter::DTI.mName, "TempTexture00", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh) >> 31)) >> 1), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + ((sRender::mpInstance)->mScreenSize.wh >> 63)) >> 1), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
            if (mpTempTexture[1] == nullptr) {
                mpTempTexture[1] = new (16u) nDraw::Texture(uDOFFilter::DTI.mName, "TempTexture01", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh) >> 31)) >> 1), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + ((sRender::mpInstance)->mScreenSize.wh >> 63)) >> 1), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        }
    } else {
        if (mbGSDOF) {
            if (mpDiaphragm == nullptr) {
                mpDiaphragm = static_cast<rTexture*>((sResource::mpInstance)->create(rTexture::DTI, "system\\texture\\diaphragm_MM", 1u));
            }
            if (mpTempAccTexture == nullptr) {
                mpTempAccTexture = new (16u) nDraw::Texture(uDOFFilter::DTI.mName, "TempTexture", static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh), static_cast<u32>((sRender::mpInstance)->mScreenSize.wh >> 32), 1u, 1u, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        } else {
            if (mpTempTexture[0] == nullptr) {
                mpTempTexture[0] = new (16u) nDraw::Texture(uDOFFilter::DTI.mName, "TempTexture00", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh) >> 31)) >> 1), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + ((sRender::mpInstance)->mScreenSize.wh >> 63)) >> 1), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
            if (mpTempTexture[1] == nullptr) {
                mpTempTexture[1] = new (16u) nDraw::Texture(uDOFFilter::DTI.mName, "TempTexture01", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh) >> 31)) >> 1), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + ((sRender::mpInstance)->mScreenSize.wh >> 63)) >> 1), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        }
    }
}

void uDOFFilter::draw(cDraw* pdraw) {
    if (mbGSDOF) {
        drawGSDOF(pdraw);
    } else {
        drawNormalDOF(pdraw);
    }
}

__attribute__((weak)) void uDOFFilter::drawGSDOF(cDraw* pdraw) {
    DDON_STUB("uDOFFilter::drawGSDOF")
    /* stub */
}

__attribute__((weak)) void uDOFFilter::drawNormalDOF(cDraw* pdraw) {
    DDON_STUB("uDOFFilter::drawNormalDOF")
    /* stub */
}

void uDOFFilter::setGSDOF(bool enable) {
    mbGSDOF = enable;
}

void uDOFFilter::setBlurCount(u32 n) {
    if (mBlurCount == n) {
        return;
    }
    mBlurCount = n;
}

MtUI* uDOFFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uDOFFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurType", &mBlurType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurSize", &mBlurSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGradateColor", &mGradateColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mBlurCount", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::getBlurCount), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setBlurCount), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mNearBlurLimit", &mNearBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFarBlurLimit", &mFarBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFocal", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::getFocal), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setFocal), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mNear", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::getNear), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setNear), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFar", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::getFar), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setFar), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mbGSDOF", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::isGSDOF), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setGSDOF), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAperture", &mAperture, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFocalLength", &mFocalLength, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCoCScale", &mCoCScale, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCoCBias", &mCoCBias, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLowCoCScale", &mLowCoCScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture[0]", reinterpret_cast<MtObject* *>(&mpTempTexture[0]), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture[1]", reinterpret_cast<MtObject* *>(&mpTempTexture[1]), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempAccTexture", reinterpret_cast<MtObject* *>(&mpTempAccTexture), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDiaphragm", "resource", static_cast<void*>(&mpDiaphragm), 0u, 0u);
}

static auto ddon_emit_0x01b5e910 __attribute__((used)) = &uDOFFilter::getBlurCount;

f32 uDOFFilter::getFocal() {
    return mFocal;
}

void uDOFFilter::setFocal(f32 f) {
    mFocal = f;
}

f32 uDOFFilter::getNear() {
    return mNear;
}

void uDOFFilter::setNear(f32 f) {
    mNear = f;
    if (f > mFocal) {
        mNear = mFocal;
        if ((sCamera::mpInstance)->mViewport[0].mpCamera != nullptr) {
            if ((sCamera::mpInstance)->mViewport[0].mpCamera->mNearPlane > mNear) {
                mNear = (sCamera::mpInstance)->mViewport[0].mpCamera->mNearPlane;
            }
        }
        if (0.0f > mNear) {
            mNear = 0.0f;
        }
    } else {
        if ((sCamera::mpInstance)->mViewport[0].mpCamera != nullptr) {
            if ((sCamera::mpInstance)->mViewport[0].mpCamera->mNearPlane > f) {
                mNear = (sCamera::mpInstance)->mViewport[0].mpCamera->mNearPlane;
                if (0.0f > mNear) {
                    mNear = 0.0f;
                }
            } else {
                if (0.0f > f) {
                    mNear = 0.0f;
                }
            }
        } else {
            if (0.0f > f) {
                mNear = 0.0f;
            }
        }
    }
}

f32 uDOFFilter::getFar() {
    return mFar;
}

void uDOFFilter::setFar(f32 f) {
    mFar = f;
    if (mFocal > f) {
        mFar = mFocal;
        if ((sCamera::mpInstance)->mViewport[0].mpCamera != nullptr) {
            if (mFar > (sCamera::mpInstance)->mViewport[0].mpCamera->mFarPlane) {
                mFar = (sCamera::mpInstance)->mViewport[0].mpCamera->mFarPlane;
            }
        }
    } else {
        if ((sCamera::mpInstance)->mViewport[0].mpCamera != nullptr) {
            if (f > (sCamera::mpInstance)->mViewport[0].mpCamera->mFarPlane) {
                mFar = (sCamera::mpInstance)->mViewport[0].mpCamera->mFarPlane;
            }
        }
    }
}

static auto ddon_emit_0x01b5e920 __attribute__((used)) = &uDOFFilter::isGSDOF;

MtObject* uTVNoiseFilter::MyDTI::newInstance() const {
    return new (16u) uTVNoiseFilter;
}

uTVNoiseFilter::~uTVNoiseFilter() {
    if (mpTVNoiseTexture != nullptr) {
        mpTVNoiseTexture->release();
        mpTVNoiseTexture = nullptr;
    }
    if (mpTVMaskTexture != nullptr) {
        mpTVMaskTexture->release();
        mpTVMaskTexture = nullptr;
    }
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
}

void uTVNoiseFilter::move() {
    if (mRandomUVOffset) {
        u32 t0 = MtRandom::instance.nrand();
        u32 t1 = MtRandom::instance.nrand();
        mNoisyUVOffset.x = 2.3283064e-10f * static_cast<float>(t0);
        mNoisyUVOffset.y = 2.3283064e-10f * static_cast<float>(t1);
        mNoisyUVOffset.z = 0.0f;
        mNoisyUVOffset.pad_ = 0.0f;
        mBlankOfs_y = mBlankOfs_y - mBlankSpeed;
        if (mShockNoiseTime != 0) {
            f32 t2 = mHSyncNoiseValue;
            u32 t3 = MtRandom::instance.nrand();
            mHSyncLag = t2 * (2.3283064e-10f * static_cast<float>(t3));
            f32 t4 = mVSyncNoiseValue;
            u32 t5 = MtRandom::instance.nrand();
            mVSyncLag = t4 * (1.0f + ((2.3283064e-10f * static_cast<float>(t5)) / 10.0f));
            f32 t6 = mShockDetailReduction;
            u32 t7 = MtRandom::instance.nrand();
            mDetailReduction = t6 * (1.0f + ((2.3283064e-10f * static_cast<float>(t7)) / 10.0f));
            mShockNoiseTime = mShockNoiseTime - 1u;
        } else {
            u32 t8 = MtRandom::instance.nrand();
            if (mShockNoiseFreq > (2.3283064e-10f * static_cast<float>(t8))) {
                mShockNoiseTime = MtRandom::instance.nrand() & 15u;
                u32 t9 = MtRandom::instance.nrand();
                mHSyncNoiseValue = mHSyncNoiseAmplitude * (-1.0f + ((2.3283064e-10f * static_cast<float>(t9)) + (2.3283064e-10f * static_cast<float>(t9))));
                u32 t10 = MtRandom::instance.nrand();
                mVSyncNoiseValue = mVSyncNoiseAmplitude * (-1.0f + ((2.3283064e-10f * static_cast<float>(t10)) + (2.3283064e-10f * static_cast<float>(t10))));
                u32 t11 = MtRandom::instance.nrand();
                mHSyncNoiseOffset = 2.3283064e-10f * static_cast<float>(t11);
                mHSyncLag = 0.0f;
                mVSyncLag = 0.0f;
                mDetailReduction = 0.0f;
            } else {
                mHSyncLag = 0.0f;
                mVSyncLag = 0.0f;
                mDetailReduction = 0.0f;
            }
        }
    } else {
        mBlankOfs_y = mBlankOfs_y - mBlankSpeed;
        if (mShockNoiseTime != 0) {
            f32 t2 = mHSyncNoiseValue;
            u32 t3 = MtRandom::instance.nrand();
            mHSyncLag = t2 * (2.3283064e-10f * static_cast<float>(t3));
            f32 t4 = mVSyncNoiseValue;
            u32 t5 = MtRandom::instance.nrand();
            mVSyncLag = t4 * (1.0f + ((2.3283064e-10f * static_cast<float>(t5)) / 10.0f));
            f32 t6 = mShockDetailReduction;
            u32 t7 = MtRandom::instance.nrand();
            mDetailReduction = t6 * (1.0f + ((2.3283064e-10f * static_cast<float>(t7)) / 10.0f));
            mShockNoiseTime = mShockNoiseTime - 1u;
        } else {
            u32 t8 = MtRandom::instance.nrand();
            if (mShockNoiseFreq > (2.3283064e-10f * static_cast<float>(t8))) {
                mShockNoiseTime = MtRandom::instance.nrand() & 15u;
                u32 t9 = MtRandom::instance.nrand();
                mHSyncNoiseValue = mHSyncNoiseAmplitude * (-1.0f + ((2.3283064e-10f * static_cast<float>(t9)) + (2.3283064e-10f * static_cast<float>(t9))));
                u32 t10 = MtRandom::instance.nrand();
                mVSyncNoiseValue = mVSyncNoiseAmplitude * (-1.0f + ((2.3283064e-10f * static_cast<float>(t10)) + (2.3283064e-10f * static_cast<float>(t10))));
                u32 t11 = MtRandom::instance.nrand();
                mHSyncNoiseOffset = 2.3283064e-10f * static_cast<float>(t11);
                mHSyncLag = 0.0f;
                mVSyncLag = 0.0f;
                mDetailReduction = 0.0f;
            } else {
                mHSyncLag = 0.0f;
                mVSyncLag = 0.0f;
                mDetailReduction = 0.0f;
            }
        }
    }
}

__attribute__((weak)) void uTVNoiseFilter::draw(cDraw* pdraw) {
    DDON_STUB("uTVNoiseFilter::draw")
    /* stub */
}

MtUI* uTVNoiseFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uTVNoiseFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mNoisyUVOffset", &mNoisyUVOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRandomUVOffset", &mRandomUVOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoisePower", &mNoisePower, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoisePowerCroma", &mNoisePowerCroma, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScaleY", &mScaleY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScaleCrCb", &mScaleCrCb, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTVNoiseTexture", "resource", static_cast<void*>(&mpTVNoiseTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScanlineSize", &mScanlineSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScanlineAlpha", &mScanlineAlpha, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTVMaskTexture", "resource", static_cast<void*>(&mpTVMaskTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableBlankScan", &mEnableBlankScan, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlankSpeed", &mBlankSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlankAlpha", &mBlankAlpha, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlankSize", &mBlankSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShockNoiseFreq", &mShockNoiseFreq, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHSyncNoiseAmplitude", &mHSyncNoiseAmplitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVSyncNoiseAmplitude", &mVSyncNoiseAmplitude, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShockDetailReduction", &mShockDetailReduction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHSyncBlankWidth", &mHSyncBlankWidth, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVSyncBlankWidth", &mVSyncBlankWidth, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVSyncBlankColor", &mVSyncBlankColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "", MtProperty::TYPE_END, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture", reinterpret_cast<MtObject* *>(&mpTempTexture), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "", MtProperty::TYPE_END, 2u);
}

MtObject* uImagePlaneFilter::MyDTI::newInstance() const {
    return new (16u) uImagePlaneFilter;
}

void* uImagePlaneFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uImagePlaneFilter::DTI)->memAlloc(sz, align, uImagePlaneFilter::DTI.mID);
}

uImagePlaneFilter::uImagePlaneFilter() {
    mpTexture = nullptr;
    mColor.x = 1.0f;
    mColor.y = 1.0f;
    mColor.z = 1.0f;
    mColor.w = 1.0f;
    mPos.x = 0.0f;
    mPos.y = 0.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mAngle = 0.0f;
    mBlendType = BLEND_ALPHA;
}

uImagePlaneFilter::~uImagePlaneFilter() {
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
}

MtUI* uImagePlaneFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uImagePlaneFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexture", "resource", static_cast<void*>(&mpTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendType", reinterpret_cast<s32*>(&mBlendType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAngle", &mAngle, 0u, 0u);
}

void uImagePlaneFilter::setTexture(rTexture* ptex) {
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    mpTexture = ptex;
    if (ptex == nullptr) {
        return;
    }
    ptex->addRef();
}

void uImagePlaneFilter::move() {
}

__attribute__((weak)) void uImagePlaneFilter::draw(cDraw* pdraw) {
    DDON_STUB("uImagePlaneFilter::draw")
    /* stub */
}

MtObject* uCrossFadeFilter::MyDTI::newInstance() const {
    return new (16u) uCrossFadeFilter;
}

uCrossFadeFilter::~uCrossFadeFilter() {
    if (mCached) {
        sRender::getInstance()->endFrameCache();
    }
}

MtUI* uCrossFadeFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uCrossFadeFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Capture", static_cast<MT_MFUNC>(&::uCrossFadeFilter::capture), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlend", &mBlend, 0u, 0u);
}

void uCrossFadeFilter::capture() {
    (sRender::mpInstance)->sRender::beginFrameCache();
    mCached = true;
}

__attribute__((weak)) void uCrossFadeFilter::draw(cDraw* pdraw) {
    DDON_STUB("uCrossFadeFilter::draw")
    /* stub */
}

MtObject* uVolumeNoiseFilter::MyDTI::newInstance() const {
    return new (16u) uVolumeNoiseFilter;
}

uVolumeNoiseFilter::~uVolumeNoiseFilter() {
    if (mpVolumeNoiseTexture != nullptr) {
        mpVolumeNoiseTexture->release();
        mpVolumeNoiseTexture = nullptr;
    }
}

void uVolumeNoiseFilter::move() {
    uCamera* pCamera = sCamera::getInstance()->getCamera(sCamera::VIEWPORT_0);
    if (pCamera != nullptr) {
        MtMatrix vimat = pCamera->getViewMat();
    }
    MtVector3 move = mCameraPos - mCameraPosPrev;
    mUVWOffset += move * (1.0f / 1280.0f) * mMoveScale * getDeltaTime();
    mUVWOffset += mDirection * mSpeed * getDeltaTime();
    if (mUVWOffset.x > 1.0f) {
        mUVWOffset.x = -1.0f;
    }
    if (mUVWOffset.y > 1.0f) {
        mUVWOffset.y = -1.0f;
    }
    if (mUVWOffset.z > 1.0f) {
        mUVWOffset.z = -1.0f;
    }
    if (mUVWOffset.x < -1.0f) {
        mUVWOffset.x = 1.0f;
    }
    if (mUVWOffset.y < -1.0f) {
        mUVWOffset.y = 1.0f;
    }
    if (mUVWOffset.z < -1.0f) {
        mUVWOffset.z = 1.0f;
    }
    mCameraPosPrev = mCameraPos;
}

__attribute__((weak)) void uVolumeNoiseFilter::draw(cDraw* pdraw) {
    DDON_STUB("uVolumeNoiseFilter::draw")
    /* stub */
}

MtUI* uVolumeNoiseFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uVolumeNoiseFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendStateType", &mBlendStateType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVolumeNoiseTexture", "resource", static_cast<void*>(&mpVolumeNoiseTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTexScale", &mTexScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBias", &mBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEaseCurve", &mEaseCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthCenter", &mDepthCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVWOffset", &mUVWOffset, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDirection", &mDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveScale", &mMoveScale, 0u, 0u);
}

MtObject* uNoiseFogFilter::MyDTI::newInstance() const {
    return new (16u) uNoiseFogFilter;
}

uNoiseFogFilter::~uNoiseFogFilter() {
    if (mpVolumeNoiseTexture != nullptr) {
        mpVolumeNoiseTexture->release();
        mpVolumeNoiseTexture = nullptr;
    }
}

void uNoiseFogFilter::move() {
    uCamera* pCamera = sCamera::getInstance()->getCamera(sCamera::VIEWPORT_0);
    if (pCamera != nullptr) {
        MtMatrix vimat = pCamera->getViewMat();
    }
    MtVector3 move = mCameraPos - mCameraPosPrev;
    mUVWOffset += move * (1.0f / 1280.0f) * mMoveScale * getDeltaTime();
    mUVWOffset += mDirection * mSpeed * getDeltaTime();
    if (mUVWOffset.x > 1.0f) {
        mUVWOffset.x = -1.0f;
    }
    if (mUVWOffset.y > 1.0f) {
        mUVWOffset.y = -1.0f;
    }
    if (mUVWOffset.z > 1.0f) {
        mUVWOffset.z = -1.0f;
    }
    if (mUVWOffset.x < -1.0f) {
        mUVWOffset.x = 1.0f;
    }
    if (mUVWOffset.y < -1.0f) {
        mUVWOffset.y = 1.0f;
    }
    if (mUVWOffset.z < -1.0f) {
        mUVWOffset.z = 1.0f;
    }
    mCameraPosPrev = mCameraPos;
}

MtUI* uNoiseFogFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uNoiseFogFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpVolumeNoiseTexture", "resource", static_cast<void*>(&mpVolumeNoiseTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTexScale", &mTexScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBias", &mBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVWOffset", &mUVWOffset, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDirection", &mDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveScale", &mMoveScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthStart", &mDepthStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthEnd", &mDepthEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightStart", &mHeightStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightEnd", &mHeightEnd, 0u, 0u);
}

MtObject* uRadialBlurFilter::MyDTI::newInstance() const {
    return new (16u) uRadialBlurFilter;
}

void uRadialBlurFilter::RadialBlurParam::init() {
    mBlurStart = 1.0f;
    mBlurWidth = -0.1f;
    mCenter = MtVector4(0.5f, 0.5f, 0.0f, 0.0f);
    mMode = MODE_2D;
    mSamples = 15;
    mPos = MtVector3::Zero;
    mStartZ = 0.0f;
    mEndZ = 10000.0f;
    mStartW = 0.5f;
    mEndW = 1.0f;
    mStartH = 0.5f;
    mEndH = 1.0f;
    mColor = MtVector4::One;
    mBrightThreshold = 0.0f;
    mMaskRectUV = MtVector4(0.0f, 0.0f, 1.0f, 1.0f);
    mBlendStateType = 0;
    mMaskRectEnable = 1;
    mMaskScale = 1.0f;
    mpMaskTexture = nullptr;
    mpLinearRTexture = nullptr;
    mCullingEnable = 0;
    mScreenAttenuateFlag = 0;
    mpOcclusionFactor = nullptr;
    mOcclusionSphereRadius = 1.0f;
    mOcclusionBlurWidthEnable = 0;
    mOcclusionAlphaEnable = 0;
    mOcclusionBlurWidthScale = 0.0f;
    mOcclusionBlurWidthOffset = 1.0f;
}

void uRadialBlurFilter::RadialBlurParam::createTextures(uFilter* pOwner) {
    if (sRender::getInstance()->getPrimaryScene()->getHDRType() != nDraw::HDR_FLOAT && sRender::getInstance()->isSRGBEnable()) {
        const u32 WIDTH = sRender::getInstance()->getScreenSize().w;
        const u32 HEIGHT = sRender::getInstance()->getScreenSize().h;
        if ((sRender::getInstance()->getCaps().rtf & 4u) != 0) {
            mpLinearRTexture = new (16u) nDraw::Texture(pOwner->getDTI().getName(), "mpLinearRTexture", WIDTH, HEIGHT, 1u, 1u, nDraw::FORMAT_R10G10B10A2_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        } else if ((sRender::getInstance()->getCaps().rtf & 8u) != 0) {
            mpLinearRTexture = new (16u) nDraw::Texture(pOwner->getDTI().getName(), "mpLinearRTexture", WIDTH, HEIGHT, 1u, 1u, nDraw::FORMAT_R11G11B10_FLOAT, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        } else if ((sRender::getInstance()->getCaps().rtf & 2u) != 0) {
            mpLinearRTexture = new (16u) nDraw::Texture(pOwner->getDTI().getName(), "mpLinearRTexture", WIDTH, HEIGHT, 1u, 1u, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
    }
    mpOcclusionFactor = new (16u) nDraw::Texture(pOwner->getDTI().getName(), "OcclusionFactor", 1u, 1u, 1u, 1u, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0u, nDraw::TEXMEMORY_VRAM);
}

uRadialBlurFilter::~uRadialBlurFilter() {
    if (mParam.mpMaskTexture != nullptr) {
        mParam.mpMaskTexture->release();
        mParam.mpMaskTexture = nullptr;
    }
    mParam.releaseTextures();
}

void uRadialBlurFilter::RadialBlurParam::releaseTextures() {
    if (mpOcclusionFactor != nullptr) {
        mpOcclusionFactor->release();
        mpOcclusionFactor = nullptr;
    }
    if (mpLinearRTexture == nullptr) {
        return;
    }
    mpLinearRTexture->release();
    mpLinearRTexture = nullptr;
}

void uRadialBlurFilter::draw(cDraw* pdraw) {
    if (pdraw->mContext.pscene == nullptr) {
        return;
    }
    uRadialBlurFilter::drawRadialBlur(pdraw, static_cast<uFilter*>(this), mParam, 1.0f);
}

__attribute__((weak)) void uRadialBlurFilter::drawRadialBlur(cDraw* pdraw, uFilter* pOwner, const uRadialBlurFilter::RadialBlurParam& Param, f32 Transparency) {
    DDON_STUB("uRadialBlurFilter::drawRadialBlur")
    /* stub */
}

MtUI* uRadialBlurFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uRadialBlurFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mBlendStateType", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::getBlendStateType), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setBlendStateType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMode", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::getMode), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSamples", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::getSamples), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setSamples), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBlurStart", &mParam.mBlurStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurWidth", &mParam.mBlurWidth, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBrightThreshold", &mParam.mBrightThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mParam.mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCenter", &mParam.mCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartW", &mParam.mStartW, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndW", &mParam.mEndW, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartH", &mParam.mStartH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndH", &mParam.mEndH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWPos", &mParam.mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartZ", &mParam.mStartZ, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndZ", &mParam.mEndZ, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "MaskTexture", "resource", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::getMaskTexture), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setMaskTexture), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "lt", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::getMaskLT), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setMaskLT), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "rb", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::getMaskRB), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setMaskRB), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUseOcclusionBlurWidth", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::isOcclusionBlurWidthEnable), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setOcclusionBlurWidthEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUseOcclusionAlpha", reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::isOcclusionAlphaEnable), reinterpret_cast<MT_MFUNC>(&::uRadialBlurFilter::setOcclusionAlphaEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionSphereRadius", &mParam.mOcclusionSphereRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionBlurWidthScale", &mParam.mOcclusionBlurWidthScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionBlurWidthOffset", &mParam.mOcclusionBlurWidthOffset, 0u, 0u);
}

static auto ddon_emit_0x01b5e990 __attribute__((used)) = &uRadialBlurFilter::getBlendStateType;

static auto ddon_emit_0x01b5e9a0 __attribute__((used)) = &uRadialBlurFilter::setBlendStateType;

static auto ddon_emit_0x01b5e9b0 __attribute__((used)) = &uRadialBlurFilter::getMode;

static auto ddon_emit_0x01b5e9c0 __attribute__((used)) = &uRadialBlurFilter::setMode;

static auto ddon_emit_0x01b5e9d0 __attribute__((used)) = &uRadialBlurFilter::getSamples;

static auto ddon_emit_0x01b5e9e0 __attribute__((used)) = &uRadialBlurFilter::setSamples;

static auto ddon_emit_0x01b5e9f0 __attribute__((used)) = &uRadialBlurFilter::getMaskTexture;

void uRadialBlurFilter::setMaskTexture(rTexture* ptex) {
    if (mParam.mpMaskTexture != nullptr) {
        mParam.mpMaskTexture->release();
        mParam.mpMaskTexture = nullptr;
    }
    mParam.mpMaskTexture = ptex;
    if (ptex == nullptr) {
        return;
    }
    ptex->addRef();
}

const MtFloat2 uRadialBlurFilter::getMaskLT() {
    return MtFloat2(mParam.mMaskRectUV.x, mParam.mMaskRectUV.y);
}

static auto ddon_emit_0x01b5ea20 __attribute__((used)) = &uRadialBlurFilter::setMaskLT;

const MtFloat2 uRadialBlurFilter::getMaskRB() {
    return MtFloat2(mParam.mMaskRectUV.z, mParam.mMaskRectUV.w);
}

static auto ddon_emit_0x01b5ea60 __attribute__((used)) = &uRadialBlurFilter::setMaskRB;

bool uRadialBlurFilter::isOcclusionBlurWidthEnable() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 255)) & 2) >> 1);
}

static auto ddon_emit_0x01b5ea90 __attribute__((used)) = &uRadialBlurFilter::setOcclusionBlurWidthEnable;

bool uRadialBlurFilter::isOcclusionAlphaEnable() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 255)) & 4) >> 2);
}

static auto ddon_emit_0x01b5eac0 __attribute__((used)) = &uRadialBlurFilter::setOcclusionAlphaEnable;

void uRadialBlurFilter::RadialBlurParam::update(const uRadialBlurFilter::RadialBlurParam& Param) {
    rTexture* pMaskTexture = mpMaskTexture;
    nDraw::Texture* pOcclusionFactor = mpOcclusionFactor;
    nDraw::Texture* pLinearRTexture = mpLinearRTexture;
    // workaround
    memcpy(this, &Param, sizeof(uRadialBlurFilter::RadialBlurParam));
    mpMaskTexture = pMaskTexture;
    mpOcclusionFactor = pOcclusionFactor;
    mpLinearRTexture = pLinearRTexture;
}

bool uRadialBlurFilter::RadialBlurParam::isTexturesCreated() const {
    if (mpOcclusionFactor != nullptr) {
        return mpLinearRTexture != nullptr;
    } else {
        return false;
    }
}

MtObject* uMotionBlurFilter::MyDTI::newInstance() const {
    return new (16u) uMotionBlurFilter;
}

void* uMotionBlurFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMotionBlurFilter::DTI)->memAlloc(sz, align, uMotionBlurFilter::DTI.mID);
}

uMotionBlurFilter::uMotionBlurFilter() {
    mPriority = 2;
    mDepthLimit = 3000.0f;
    mOBLimit = 0.1f;
    mSBScale = 0.5f;
    mSBDepthBias = 20.0f;
    mFBLimit = 0.05f;
    mFBScale = 0.5f;
    mFBDepthBias = 20.0f;
    mRBScale = 0.5f;
    mFeedbackNum = 0;
    mStretchBlur = true;
    mCameraBlur = false;
    mMedianBlur = false;
    mReconstructBlur = true;
    mSampleLevel = SAMPLE_8;
    mResolution = RESOLUTION_FULL;
    mpNeighborMax = nullptr;
    mpTileMax = nullptr;
    mpVelocityDepthMap = nullptr;
    mpVelocityMap = nullptr;
    mpBlurTempTexture = nullptr;
    mpTempTexture = nullptr;
    mPrevFrameResolution = __RESOLUTION__U32;
    mVelocityResolution = VRESOLUTION_FULL;
    mPrevFrameVelocityResolution = __VRESOLUTION__U32;
}

uMotionBlurFilter::~uMotionBlurFilter() {
    if (mpVelocityMap != nullptr) {
        mpVelocityMap->release();
        mpVelocityMap = nullptr;
    }
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    if (mpBlurTempTexture != nullptr) {
        mpBlurTempTexture->release();
        mpBlurTempTexture = nullptr;
    }
    if (mpVelocityDepthMap != nullptr) {
        mpVelocityDepthMap->release();
        mpVelocityDepthMap = nullptr;
    }
    if (mpTileMax != nullptr) {
        mpTileMax->release();
        mpTileMax = nullptr;
    }
    if (mpNeighborMax != nullptr) {
        mpNeighborMax->release();
        mpNeighborMax = nullptr;
    }
}

void uMotionBlurFilter::sync() {
    if (mPrevFrameResolution == mResolution && mPrevFrameVelocityResolution == mVelocityResolution) {
        return;
    }
    mPrevFrameResolution = mResolution;
    mPrevFrameVelocityResolution = mVelocityResolution;
    if (mpVelocityDepthMap != nullptr) {
        mpVelocityDepthMap->release();
        mpVelocityDepthMap = nullptr;
    }
    if (mpVelocityMap != nullptr) {
        mpVelocityMap->release();
        mpVelocityMap = nullptr;
    }
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    if (mpBlurTempTexture != nullptr) {
        mpBlurTempTexture->release();
        mpBlurTempTexture = nullptr;
    }
    if (mpTileMax != nullptr) {
        mpTileMax->release();
        mpTileMax = nullptr;
    }
    if (mpNeighborMax != nullptr) {
        mpNeighborMax->release();
        mpNeighborMax = nullptr;
    }
    f32 scale = 1.0f;
    u32 velocity_scale = 1;
    switch (mResolution) {
    case RESOLUTION_FULL:
        scale = 1.0f;
        break;
    case RESOLUTION_THREE_QUARTER:
        scale = 0.75f;
        break;
    case RESOLUTION_TWO_THIRD:
        scale = 2.0f / 3.0f;
        break;
    case RESOLUTION_HALF:
        scale = 0.5f;
        break;
    }
    switch (mVelocityResolution) {
    case VRESOLUTION_FULL:
        velocity_scale = 1;
        break;
    case VRESOLUTION_HALF:
        velocity_scale = 2;
        break;
    case VRESOLUTION_ONE_THIRD:
        velocity_scale = 3;
        break;
    case VRESOLUTION_ONE_QUARTER:
        velocity_scale = 4;
        break;
    }
    if (mReconstructBlur) {
        scale = 1.0f;
        velocity_scale = 1;
    }
    if (sRender::getInstance()->getCaps().rtf & 4) {
        mpVelocityMap = new (16u) nDraw::Texture(sRender::getInstance()->getScreenSize().w / velocity_scale, sRender::getInstance()->getScreenSize().h / velocity_scale, 1, 1, nDraw::FORMAT_R10G10B10A2_UNORM, nDraw::USAGE_RENDERTARGET, 2, sRender::getInstance()->getPrimaryScene()->getTexture(nDraw::PASS_FILTER), 0, nullptr, nDraw::TEXMEMORY_VRAM);
    } else {
        mpVelocityMap = new (16u) nDraw::Texture(sRender::getInstance()->getScreenSize().w / velocity_scale, sRender::getInstance()->getScreenSize().h / velocity_scale, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    if (mReconstructBlur) {
        MtSize size = sRender::getInstance()->getScreenSize();
        size.w = (size.w + 19) / 20;
        size.h = (size.h + 19) / 20;
        nDraw::FORMAT_TYPE fmt = (sRender::getInstance()->getCaps().rtf & 4) ? nDraw::FORMAT_R10G10B10A2_UNORM : nDraw::FORMAT_B8G8R8A8_UNORM;
        mpTileMax = new (16u) nDraw::Texture(size.w, size.h, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
        mpNeighborMax = new (16u) nDraw::Texture(size.w, size.h, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    } else {
        if (mVelocityResolution != VRESOLUTION_FULL) {
            mpVelocityDepthMap = new (16u) nDraw::Texture(getDTI().getName(), "TempD", sRender::getInstance()->getScreenSize().w / velocity_scale, sRender::getInstance()->getScreenSize().h / velocity_scale, 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nDraw::TEXMEMORY_VRAM);
        }
        nDraw::FORMAT_TYPE fmt = nDraw::FORMAT_B8G8R8A8_UNORM;
        if (sRender::getInstance()->getPrimaryScene()->getHDRType() != nDraw::HDR_FLOAT && sRender::getInstance()->isSRGBEnable()) {
            fmt = nDraw::FORMAT_B8G8R8A8_UNORM_SRGB;
        }
        mpTempTexture = new (16u) nDraw::Texture(getDTI().getName(), "Temp", sRender::getInstance()->getScreenSize().w * scale, sRender::getInstance()->getScreenSize().h * scale, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
        if (mResolution != RESOLUTION_FULL) {
            mpBlurTempTexture = new (16u) nDraw::Texture(getDTI().getName(), "Tmp2", sRender::getInstance()->getScreenSize().w * scale, sRender::getInstance()->getScreenSize().h * scale, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
        }
    }
}

void uMotionBlurFilter::draw(cDraw* pdraw) {
    if (!(sRender::mpInstance)->mIsDrawFilterArray[13]) {
        return;
    }
    if (mReconstructBlur) {
        drawReconstructBlur(pdraw);
    } else {
        drawStretchBlur(pdraw);
    }
}

__attribute__((weak)) void uMotionBlurFilter::drawReconstructBlur(cDraw* pdraw) {
    DDON_STUB("uMotionBlurFilter::drawReconstructBlur")
    /* stub */
}

__attribute__((weak)) void uMotionBlurFilter::drawStretchBlur(cDraw* pdraw) {
    DDON_STUB("uMotionBlurFilter::drawStretchBlur")
    /* stub */
}

void uMotionBlurFilter::setReconstructBlur(bool enable) {
    mReconstructBlur = enable;
    mPrevFrameVelocityResolution = __VRESOLUTION__U32;
}

MtUI* uMotionBlurFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uMotionBlurFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mStretchBlur", &mStretchBlur, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraBlur", &mCameraBlur, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMedianBlur", &mMedianBlur, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mReconstructBlur", reinterpret_cast<MT_MFUNC>(&::uMotionBlurFilter::isReconstructBlur), reinterpret_cast<MT_MFUNC>(&::uMotionBlurFilter::setReconstructBlur), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDepthLimit", &mDepthLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFeedbackNum", &mFeedbackNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSampleLevel", reinterpret_cast<s32*>(&mSampleLevel), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResolution", reinterpret_cast<s32*>(&mResolution), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVelocityResolution", reinterpret_cast<s32*>(&mVelocityResolution), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFBLimit", &mFBLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFBScale", &mFBScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFBDepthBias", &mFBDepthBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOBLimit", &mOBLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSBScale", &mSBScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSBDepthBias", &mSBDepthBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRBScale", &mRBScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVelocityMap", reinterpret_cast<MtObject* *>(&mpVelocityMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture", reinterpret_cast<MtObject* *>(&mpTempTexture), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpBlurTempTexture", reinterpret_cast<MtObject* *>(&mpBlurTempTexture), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTileMax", reinterpret_cast<MtObject* *>(&mpTileMax), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpNeighborMax", reinterpret_cast<MtObject* *>(&mpNeighborMax), 3u, 0u);
}

static auto ddon_emit_0x01b5eaf0 __attribute__((used)) = &uMotionBlurFilter::isReconstructBlur;

MtObject* uHazeFilter::MyDTI::newInstance() const {
    return new (16u) uHazeFilter;
}

uHazeFilter::~uHazeFilter() {
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    if (mpVolumeNoiseTexture != nullptr) {
        mpVolumeNoiseTexture->release();
        mpVolumeNoiseTexture = nullptr;
    }
    if (mpHazeSrc != nullptr) {
        mpHazeSrc->release();
        mpHazeSrc = nullptr;
    }
}

void uHazeFilter::move() {
    uCamera* pCamera = sCamera::getInstance()->getCamera(sCamera::VIEWPORT_0);
    if (pCamera != nullptr) {
        MtMatrix vimat = pCamera->getViewMat();
    }
    MtVector3 move = mCameraPos - mCameraPosPrev;
    mUVWOffset += move * (1.0f / 1280.0f) * mMoveScale * getDeltaTime();
    mUVWOffset += mDirection * mSpeed * getDeltaTime();
    if (mUVWOffset.x > 1.0f) {
        mUVWOffset.x = -1.0f;
    }
    if (mUVWOffset.y > 1.0f) {
        mUVWOffset.y = -1.0f;
    }
    if (mUVWOffset.z > 1.0f) {
        mUVWOffset.z = -1.0f;
    }
    if (mUVWOffset.x < -1.0f) {
        mUVWOffset.x = 1.0f;
    }
    if (mUVWOffset.y < -1.0f) {
        mUVWOffset.y = 1.0f;
    }
    if (mUVWOffset.z < -1.0f) {
        mUVWOffset.z = 1.0f;
    }
    mCameraPosPrev = mCameraPos;
}

__attribute__((weak)) void uHazeFilter::draw(cDraw* pdraw) {
    DDON_STUB("uHazeFilter::draw")
    /* stub */
}

MtUI* uHazeFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uHazeFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpVolumeNoiseTexture", "resource", static_cast<void*>(&mpVolumeNoiseTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpHazeSrc", "resource", static_cast<void*>(&mpHazeSrc), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoiseTexScale", &mNoiseTexScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInvSrc", &mInvSrc, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHazeScale", &mHazeScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVWOffset", &mUVWOffset, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDirection", &mDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveScale", &mMoveScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSrcZ", &mSrcZ, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthStart", &mDepthStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthEnd", &mDepthEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightStart", &mHeightStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightEnd", &mHeightEnd, 0u, 0u);
}

MtObject* uFishEyeFilter::MyDTI::newInstance() const {
    return new (16u) uFishEyeFilter;
}

uFishEyeFilter::~uFishEyeFilter() {
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
}

void uFishEyeFilter::move() {
}

void uFishEyeFilter::draw(cDraw* pdraw) {
    if (!sRender::getInstance()->mIsDrawFilterArray[sRender::DRAW_FILTER_FISHEYE]) {
        return;
    }
    if (pdraw->getScene() == nullptr) {
        return;
    }
    pdraw->pushContext(false);
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    setDrawPass(pdraw);
    MtSize scene(pdraw->getScene()->mpRTMainTarget->getRenderTargetView(0)->getWidth(), pdraw->getScene()->mpRTMainTarget->getRenderTargetView(0)->getHeight());
    pdraw->setDepthStencilState(440, 0);
    pdraw->setRasterizerState(449);
    pdraw->setBlendState(389, MtColor::White);
    pdraw->resolve(pdraw->getScene()->getTexture(nDraw::PASS_FILTER), 0, 0);
    pdraw->setTexture(0x0af34338, pdraw->getScene()->getTexture(nDraw::PASS_FILTER));
    pdraw->setTexture(0x377b633a, pdraw->getScene()->getDepthTexture());
    pdraw->setFunction(0xed2104d5, 0x802);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(687, true);
    if (pct != nullptr) {
        pct->setScalarF(0, mCurvature);
    }
    pdraw->endConstantBuffer(687);
    pdraw->setTechnique(0x316adb18, 0, 0);
    copyRegion(pdraw, pdraw->getViewport(), pdraw->getViewport(), scene);
    pdraw->popContext(false);
}

MtUI* uFishEyeFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uFishEyeFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCurvature", &mCurvature, 0u, 0u);
}

MtObject* uColorFogFilter::MyDTI::newInstance() const {
    return new (16u) uColorFogFilter;
}

uColorFogFilter::~uColorFogFilter() {
}

void uColorFogFilter::move() {
}

void uColorFogFilter::draw(cDraw* pdraw) {
}

MtUI* uColorFogFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uColorFogFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendStateType", &mBlendStateType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthStart", &mDepthStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthEnd", &mDepthEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEaseCurve", &mEaseCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDensity", &mDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightStart", &mHeightStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightEnd", &mHeightEnd, 0u, 0u);
}

MtObject* uBlurFilter::MyDTI::newInstance() const {
    return new (16u) uBlurFilter;
}

uBlurFilter::uBlurFilter() {
    nDraw::FORMAT_TYPE fmt = sRender::getInstance()->isSRGBEnable() ? nDraw::FORMAT_B8G8R8A8_UNORM_SRGB : nDraw::FORMAT_B8G8R8A8_UNORM;
    mPriority = 0x1021;
    mType = BLUR_GAUSSIAN;
    mColor = MtVector4::One;
    mBlendStateType = BS_BLENDALPHA;
    mBlurCount = 1;
    mBlurParam = 1.79f;
    mpTempTexture[0] = new (16u) nDraw::Texture(DTI.getName(), "TempTexture00", sRender::getInstance()->getScreenSize().w / 2, sRender::getInstance()->getScreenSize().h / 2, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
    mpTempTexture[1] = new (16u) nDraw::Texture(DTI.getName(), "TempTexture01", sRender::getInstance()->getScreenSize().w / 2, sRender::getInstance()->getScreenSize().h / 2, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
    mNearDistance = 0.0f;
    mAttenuation = 1.0f;
    mStencilID = -1;
    mUseAlphaMask = false;
    memset(mSpheres, 0, sizeof(mSpheres));
}

uBlurFilter::~uBlurFilter() {
    for (s32 i = 0; i < 2; i++) {
        if (mpTempTexture[i] != nullptr) {
            mpTempTexture[i]->release();
            mpTempTexture[i] = nullptr;
        }
    }
}

void uBlurFilter::move() {
}

MtUI* uBlurFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uBlurFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendStateType", &mBlendStateType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurCount", &mBlurCount, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurParam", &mBlurParam, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStencilID", &mStencilID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseAlphaMask", &mUseAlphaMask, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuation", &mAttenuation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNearDistance", &mNearDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpheres", &mSpheres[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture", reinterpret_cast<MtObject* *>(&mpTempTexture[0]), 35u, 2u);
}

void uBlurFilter::setupMaskParam(cDraw* pdraw) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x2c2u, false);
    u32 sphere_count = 0;
    if (pct != nullptr) {
        MtVector4 spheres[MAX_SPHERE];
        for (u32 i = 0; i < MAX_SPHERE; i++) {
            if (mSpheres[i].r > 1.1920929e-07f && pdraw->intersectSphere(mSpheres[i])) {
                MtVector4 sphere;
                sphere.x = mSpheres[i].pos.x;
                sphere.y = mSpheres[i].pos.y;
                sphere.z = mSpheres[i].pos.z;
                f32 inv_r = 1.0f / mSpheres[i].r;
                sphere.w = (mSpheres[i].r > 9.99999997e-07f) ? inv_r : 1000000.0f;
                spheres[sphere_count] = sphere;
                sphere_count++;
            }
        }
        pct->setVectorArrayF(0xC00u, &spheres[0].x, sphere_count);
        pct->setScalarF(0x21000u, mAttenuation);
        f32 inv_near = 1.0f / mNearDistance;
        pct->setScalarF(0x20000u, (mNearDistance > 9.99999975e-05f) ? inv_near : 10000.0f);
        pdraw->endConstantBuffer(0x2c2u);
    }
    setSampleCount(pdraw, sphere_count);
    pdraw->setFunction(0xddef1883u, (mNearDistance > 1.1920929e-07f) ? 0xd182c884u : 0xddef1883u);
    pdraw->setFunction(0x68641885u, (mUseAlphaMask && mStencilID > 0) ? 0x7dc90886u : 0x68641885u);
}

__attribute__((weak)) void uBlurFilter::draw(cDraw* pdraw) {
    DDON_STUB("uBlurFilter::draw")
    /* stub */
}

__attribute__((weak)) MtMatrix uColorCorrectFilter::Params::getMatrix() const {
    DDON_STUB("uColorCorrectFilter::Params::getMatrix")
    __builtin_unreachable();
}

MtObject* uColorCorrectFilter::Corrector::MyDTI::newInstance() const {
    return new (16) uColorCorrectFilter::Corrector;
}

MtUI* uColorCorrectFilter::Corrector::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uColorCorrectFilter::Corrector::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mParams.mEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mParams.mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFactor", &mParams.mFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFactor2", &mParams.mFactor2, 0u, 0u);
}

void uColorCorrectFilter::ColorCorrectParam::init() {
    for (u32 i = 0;;) {
        mParams[i].mFactor.x = 0.5f;
        mParams[i].mFactor.y = 0.5f;
        mParams[i].mFactor.z = 0.5f;
        mParams[i].mFactor.pad_ = 0.0f;
        mParams[i].mFactor2.x = 1.0f;
        mParams[i].mFactor2.y = 1.0f;
        mParams[i].mFactor2.z = 1.0f;
        mParams[i].mFactor2.pad_ = 0.0f;
        mParams[i].mType = 0;
        mParams[i].mEnable = true;
        if (i != 15) {
            i = i + 1u;
        } else {
            break;
        }
    }
    mPos.x = MtVector3::Zero.x;
    mPos.y = MtVector3::Zero.y;
    mPos.z = MtVector3::Zero.z;
    mPos.pad_ = 0.0f;
    mMatrix.m[0].x = MtMatrix::Identity.m[0].x;
    mMatrix.m[0].y = MtMatrix::Identity.m[0].y;
    mMatrix.m[0].z = MtMatrix::Identity.m[0].z;
    mMatrix.m[0].w = MtMatrix::Identity.m[0].w;
    mMatrix.m[1] = MtMatrix::Identity.m[1];
    mMatrix.m[2] = MtMatrix::Identity.m[2];
    mMatrix.m[3] = MtMatrix::Identity.m[3];
    mToneCurveR = MtHermiteCurve::Linear;
    mToneCurveG = MtHermiteCurve::Linear;
    mToneCurveB = MtHermiteCurve::Linear;
    mGamma.x = MtVector3::One.x;
    mGamma.y = MtVector3::One.y;
    mGamma.z = MtVector3::One.z;
    mpVolumeColorCorrect = nullptr;
    mCullingEnable = false;
    mScreenAttenuateFlag = false;
    mVolumeInterpolateQuality = 0;
    mEndZ = 0.0f;
    mAttenuationEnable = 0;
    mGamma.pad_ = 0.0f;
    mpToneMap = nullptr;
    mStartZ = 0.0f;
}

void uColorCorrectFilter::ColorCorrectParam::update(const uColorCorrectFilter::ColorCorrectParam& Param) {
    nDraw::Texture* pToneMap = mpToneMap;
    rTexture* pVolumeColorCorrect = mpVolumeColorCorrect;
    
    // workaround
    memcpy(this, &Param, sizeof(ColorCorrectParam));
    
    mpVolumeColorCorrect = pVolumeColorCorrect;
    mpToneMap = pToneMap;
}

void uColorCorrectFilter::ColorCorrectParam::createTextures() {
    if ((sRender::mpInstance)->mSRGBEnable) {
        if (((sRender::mpInstance)->mpPrimaryScene->mHDRType == nDraw::HDR_FLOAT) && (((sRender::mpInstance)->mCaps.rtf & 4u) != 0)) {
            mpToneMap = new (16u) nDraw::Texture(1024u, 1u, 1u, nDraw::FORMAT_R10G10B10A2_UNORM, nDraw::USAGE_RENDERTARGET, 0u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
        } else {
            mpToneMap = new (16u) nDraw::Texture(1024u, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_RENDERTARGET, 0u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
        }
    } else {
        mpToneMap = new (16u) nDraw::Texture(256u, 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0u, static_cast<nDraw::Texture*>(nullptr), 0u, static_cast<void*>(nullptr), nDraw::TEXMEMORY_VRAM);
    }
}

void uColorCorrectFilter::ColorCorrectParam::releaseTextures() {
    if (mpToneMap != nullptr) {
        mpToneMap->release();
        mpToneMap = nullptr;
    }
    if (mpVolumeColorCorrect == nullptr) {
        return;
    }
    mpVolumeColorCorrect->release();
    mpVolumeColorCorrect = nullptr;
}

bool uColorCorrectFilter::ColorCorrectParam::isTexturesCreated() const {
    if (mpToneMap != nullptr) {
        return mpVolumeColorCorrect != nullptr;
    } else {
        return false;
    }
}

void uColorCorrectFilter::ColorCorrectParam::setAttenuation(f32 StartZ, f32 EndZ) {
    mStartZ = StartZ;
    mEndZ = EndZ;
    mAttenuationEnable = (*reinterpret_cast<u32*>(&mStartZ) | *reinterpret_cast<u32*>(&mEndZ)) != 0;
}

void uColorCorrectFilter::ColorCorrectParam::updateMatrix() {
    this->mMatrix.identity();
    for (u32 i = 0; i < uColorCorrectFilter::MAX_CORRECTOR; ++i) {
        if (this->mParams[i].mEnable && this->mParams[i].mType != 0) {
            this->mMatrix *= this->mParams[i].getMatrix();
        }
    }
}

MtObject* uColorCorrectFilter::MyDTI::newInstance() const {
    return new (16u) uColorCorrectFilter;
}

uColorCorrectFilter::uColorCorrectFilter() {
    mPriority = 0x6590;
    mParam.init();
    mParam.createTextures();
}

uColorCorrectFilter::~uColorCorrectFilter() {
    if (mParam.mpToneMap != nullptr) {
        mParam.mpToneMap->release();
        mParam.mpToneMap = nullptr;
    }
    if (mParam.mpVolumeColorCorrect != nullptr) {
        mParam.mpVolumeColorCorrect->release();
        mParam.mpVolumeColorCorrect = nullptr;
    }
}

void uColorCorrectFilter::move() {
    mParam.mMatrix = MtMatrix::Identity;
    for (u32 i = 0; i < 16; i++) {
        if (mCorrector[i].mParams.mEnable && mCorrector[i].mParams.mType != 0) {
            mParam.mMatrix *= mCorrector[i].mParams.getMatrix();
        }
    }
}

void uColorCorrectFilter::draw(cDraw* pdraw) {
    if (pdraw->mContext.pscene == nullptr) {
        return;
    }
    uColorCorrectFilter::drawColorCorrect(pdraw, static_cast<uFilter*>(this), mParam, 1.0f);
}

__attribute__((weak)) void uColorCorrectFilter::drawColorCorrect(cDraw* pdraw, uFilter* pOwner, const uColorCorrectFilter::ColorCorrectParam& Param, f32 Transparency) {
    DDON_STUB("uColorCorrectFilter::drawColorCorrect")
    /* stub */
}

MtUI* uColorCorrectFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uColorCorrectFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCorrector", static_cast<MtObject*>(&mCorrector[0]), 32u, 16u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_HERMITECURVE, "ToneCurveRGB", reinterpret_cast<MT_MFUNC>(&::uColorCorrectFilter::getToneCurve), reinterpret_cast<MT_MFUNC>(&::uColorCorrectFilter::setToneCurve), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mGamma", &mParam.mGamma, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpToneMap", reinterpret_cast<MtObject* *>(&mParam.mpToneMap), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneCurveR", &mParam.mToneCurveR, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneCurveG", &mParam.mToneCurveG, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneCurveB", &mParam.mToneCurveB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVolumeInterpolateQuality", &mParam.mVolumeInterpolateQuality, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVolumeColorCorrect", "resource", static_cast<void*>(&mParam.mpVolumeColorCorrect), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mParam.mPos, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mStartZ", reinterpret_cast<MT_MFUNC>(&::uColorCorrectFilter::getAttenuationStartZ), reinterpret_cast<MT_MFUNC>(&::uColorCorrectFilter::setAttenuationStartZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mEndZ", reinterpret_cast<MT_MFUNC>(&::uColorCorrectFilter::getAttenuationEndZ), reinterpret_cast<MT_MFUNC>(&::uColorCorrectFilter::setAttenuationEndZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuationEnable", &mParam.mAttenuationEnable, 1u, 0u);
}

MtHermiteCurve uColorCorrectFilter::getToneCurve() {
    return mParam.mToneCurveR;
}

void uColorCorrectFilter::setToneCurve(const MtHermiteCurve& curve) {
    mParam.mToneCurveR = curve;
    mParam.mToneCurveG = curve;
    mParam.mToneCurveB = curve;
}

static auto ddon_emit_0x01b5eb70 __attribute__((used)) = &uColorCorrectFilter::getAttenuationStartZ;

void uColorCorrectFilter::setAttenuationStartZ(f32 StartZ) {
    mParam.mStartZ = StartZ;
    if (*reinterpret_cast<u32*>(&mParam.mStartZ) != 0 || *reinterpret_cast<u32*>(&mParam.mEndZ) != 0) {
        mParam.mAttenuationEnable = 1;
    } else {
        mParam.mAttenuationEnable = 0;
    }
}

static auto ddon_emit_0x01b5ebb0 __attribute__((used)) = &uColorCorrectFilter::getAttenuationEndZ;

void uColorCorrectFilter::setAttenuationEndZ(f32 EndZ) {
    mParam.mEndZ = EndZ;
    mParam.mAttenuationEnable = (*reinterpret_cast<u32*>(&mParam.mStartZ) | *reinterpret_cast<u32*>(&mParam.mEndZ)) != 0;
}

MtObject* uLightScatteringFilter::MyDTI::newInstance() const {
    return new (16u) uLightScatteringFilter;
}

uLightScatteringFilter::~uLightScatteringFilter() {
}

void uLightScatteringFilter::move() {
}

void uLightScatteringFilter::draw(cDraw* pdraw) {
}

MtUI* uLightScatteringFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uLightScatteringFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRaylieghScattering", &mRaylieghScattering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMeiScattering", &mMeiScattering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendFactor", &mBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMeiDirective", &mMeiDirective, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColor", &mSunColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunDir", &mSunDir, 0u, 0u);
}

MtObject* uBloomFilter::MyDTI::newInstance() const {
    return new (16u) uBloomFilter;
}

void uBloomFilter::BloomParam::init() {
    mBloomColor.x = MtVector3::One.x;
    mBloomColor.y = MtVector3::One.y;
    mBloomColor.z = MtVector3::One.z;
    mBloomColor.pad_ = 0.0f;
    mBloomDispersion = 8.0f;
    mBloomThreshold = 1.0f;
    mAttenuationEnable = false;
    mCullingEnable = false;
    mScreenAttenuateFlag = false;
    mConeFilter = true;
    mLegacy = false;
    mStencilID = -1;
}

__attribute__((weak)) void uBloomFilter::BloomParam::createTextures(uFilter* pOwner) {
    DDON_STUB("uBloomFilter::BloomParam::createTextures")
    /* stub */
}

uBloomFilter::~uBloomFilter() {
    mParam.releaseTextures();
}

void uBloomFilter::BloomParam::releaseTextures() {
    if (mpRTGlareTemp[0] != nullptr) {
        mpRTGlareTemp[0]->release();
        mpRTGlareTemp[0] = nullptr;
    }
    if (mpRTBloom[0] != nullptr) {
        mpRTBloom[0]->release();
        mpRTBloom[0] = nullptr;
    }
    if (mpRTGlareTemp[1] != nullptr) {
        mpRTGlareTemp[1]->release();
        mpRTGlareTemp[1] = nullptr;
    }
    if (mpRTBloom[1] != nullptr) {
        mpRTBloom[1]->release();
        mpRTBloom[1] = nullptr;
    }
    if (mpRTGlareTemp[2] != nullptr) {
        mpRTGlareTemp[2]->release();
        mpRTGlareTemp[2] = nullptr;
    }
    if (mpRTBloom[2] != nullptr) {
        mpRTBloom[2]->release();
        mpRTBloom[2] = nullptr;
    }
    if (mpRTGlareTemp[3] != nullptr) {
        mpRTGlareTemp[3]->release();
        mpRTGlareTemp[3] = nullptr;
    }
    if (mpRTBloom[3] != nullptr) {
        mpRTBloom[3]->release();
        mpRTBloom[3] = nullptr;
    }
}

void uBloomFilter::move() {
    f32 BloomCorrectRate = sScene::getInstance()->getCorrectBloomPassageFrame() / sScene::getInstance()->getCorrectBloomUseFrame();
    if (BloomCorrectRate >= 1.0f) {
        setVisible(false);
        setDraw(false);
    } else {
        setVisible(true);
        setDraw(true);
    }
}

void uBloomFilter::draw(cDraw* pdraw) {
    if (pdraw->mContext.pscene == nullptr) {
        return;
    }
    uBloomFilter::drawBloom(pdraw, static_cast<uFilter*>(this), mParam, 1.0f);
}

__attribute__((weak)) void uBloomFilter::drawBloom(cDraw* pdraw, uFilter* pOwner, const uBloomFilter::BloomParam& Param, f32 Transparency) {
    DDON_STUB("uBloomFilter::drawBloom")
    /* stub */
}

__attribute__((weak)) void uBloomFilter::drawBloomPass(cDraw* pdraw, uFilter* pOwner, const uBloomFilter::BloomParam& Param) {
    DDON_STUB("uBloomFilter::drawBloomPass")
    /* stub */
}

void uBloomFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBloomDispersion", &mParam.mBloomDispersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBloomThrethold", &mParam.mBloomThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBloomColor", &mParam.mBloomColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConeFilter", &mParam.mConeFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRTBloom[0]", reinterpret_cast<MtObject* *>(&mParam.mpRTBloom[0]), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStencilID", &mParam.mStencilID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLegacy", &mParam.mLegacy, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCTREmulation", &uBloomFilter::mCTREmulation, 0u, 0u);
}

MtUI* uBloomFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uBloomFilter::BloomParam::update(const uBloomFilter::BloomParam& Param) {
    nDraw::Texture* pGlare[4];
    nDraw::Texture* pBloom[4];
    for (s32 ctr = 0; ctr < 4; ctr++) {
        pGlare[ctr] = mpRTGlareTemp[ctr];
        pBloom[ctr] = mpRTBloom[ctr];
    }
    memcpy(this, &Param, sizeof(*this));
    for (s32 ctr = 0; ctr < 4; ctr++) {
        mpRTGlareTemp[ctr] = pGlare[ctr];
        mpRTBloom[ctr] = pBloom[ctr];
    }
}

bool uBloomFilter::BloomParam::isTexturesCreated() const {
    if (mpRTGlareTemp[0] != nullptr) {
        if (mpRTBloom[0] != nullptr) {
            if (mpRTGlareTemp[1] != nullptr) {
                if (mpRTBloom[1] != nullptr) {
                    if (mpRTGlareTemp[2] != nullptr) {
                        if (mpRTBloom[2] != nullptr) {
                            if (mpRTGlareTemp[3] != nullptr) {
                                return mpRTBloom[3] != nullptr;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

void uBloomFilter::BloomParam::setAttenuation(f32 StartZ, f32 EndZ) {
    mStartZ = StartZ;
    mEndZ = EndZ;
    mAttenuationEnable = (*reinterpret_cast<u32*>(&mStartZ) | *reinterpret_cast<u32*>(&mEndZ)) != 0;
}

MtObject* uToneMapControl::MyDTI::newInstance() const {
    return new (16u) uToneMapControl;
}

uToneMapControl::uToneMapControl() {
    setDrawMode(1);
    mpLogScene = new (16u) nDraw::Texture(DTI.getName(), "LogScene", sRender::getInstance()->getScreenSize().w / 8, sRender::getInstance()->getScreenSize().h / 8, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
    mpLogScene64 = new (16u) nDraw::Texture(DTI.getName(), "LogScene64", 64, 64, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
    mpLogScene16 = new (16u) nDraw::Texture(DTI.getName(), "LogScene16", 16, 16, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
    mpLogScene4 = new (16u) nDraw::Texture(DTI.getName(), "LogScene4", 4, 4, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
    mpLogScene4C = new (16u) nDraw::Texture(DTI.getName(), "LogScene4C", 4, 4, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
    for (u32 i = 0; i < 4; i++) {
        mpAvgLuminance[i] = new (16u) nDraw::Texture(16, 1, 1, 1, nDraw::FORMAT_R32_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    mToneMapType = TONEMAP_LINEAR;
    mMidGray = 0.18f;
    mMinLuminance = 0.1f;
    mMaxLuminance = 50.0f;
    mBtSensitivity = 0.05f;
    mDkSensitivity = 0.05f;
    mDelayTime = 0.0f;
    mAdjustCurve = MtHermiteCurve::Linear;
    mCenterRegion = 0.5f;
    mCenterWeight = 0.5f;
    mCompressRange = 2.0f;
    for (u32 i = 0; i < 10; i++) {
        mAvgLuminance[i] = 1.0f / mMidGray;
        mCurLuminance[i] = mAvgLuminance[i];
        mToneMapFactor[i] = 1.0f;
    }
    sScene::getInstance()->attach(this);
}

uToneMapControl::~uToneMapControl() {
    sScene::getInstance()->detach(this);
    if (mpLogScene != nullptr) {
        mpLogScene->release();
        mpLogScene = nullptr;
    }
    if (mpLogScene64 != nullptr) {
        mpLogScene64->release();
        mpLogScene64 = nullptr;
    }
    if (mpLogScene16 != nullptr) {
        mpLogScene16->release();
        mpLogScene16 = nullptr;
    }
    if (mpLogScene4 != nullptr) {
        mpLogScene4->release();
        mpLogScene4 = nullptr;
    }
    if (mpLogScene4C != nullptr) {
        mpLogScene4C->release();
        mpLogScene4C = nullptr;
    }
    for (u32 i = 0; i < 4; i++) {
        if (mpAvgLuminance[i] != nullptr) {
            mpAvgLuminance[i]->release();
            mpAvgLuminance[i] = nullptr;
        }
    }
}

__attribute__((weak)) void uToneMapControl::drawAvgLuminance(cDraw* pdraw) {
    DDON_STUB("uToneMapControl::drawAvgLuminance")
    /* stub */
}

void uToneMapControl::move() {
    nDraw::Texture* ptex = mpAvgLuminance[0];
    for (u32 i = 0; i < MAX_LOGSCENE - 1; i++) {
        mpAvgLuminance[i] = mpAvgLuminance[i + 1];
    }
    mpAvgLuminance[MAX_LOGSCENE - 1] = ptex;
    
    f32* pbuf = static_cast<f32*>(ptex->mpBuffer);
    for (u32 i = 0; i < 10; i++) {
        mAvgLuminance[i] = pbuf[i];
    }
    
    u32 view = getDrawView();
    for (u32 i = 0; i < 10; i++) {
        if ((view & (1 << i)) == 0) {
            continue;
        }
        f32 avg = mAvgLuminance[i];
        f32 cur = mCurLuminance[i];
        if (!isfinite(avg) || isnan(avg)) {
            avg = 1.0f / mMidGray;
        }
        if (avg > cur) {
            cur = cur + (avg - cur) * mDkSensitivity;
        } else {
            cur = cur + (avg - cur) * mBtSensitivity;
        }
        if (cur < mMinLuminance) {
            cur = mMinLuminance;
        }
        if (cur > mMaxLuminance) {
            cur = mMaxLuminance;
        }
        mCurLuminance[i] = cur;
    
        f32 t = cur;
        if (mMaxLuminance > mMinLuminance) {
            f32 minl = logf(mMinLuminance + 1.0f);
            f32 maxl = logf(mMaxLuminance + 1.0f);
            f32 curl = logf(cur + 1.0f);
            t = minl + mAdjustCurve.getValue((curl - minl) / (maxl - minl)) * (maxl - minl);
            t = expf(t) - 1.0f;
        }
        mToneMapFactor[i] = 1.0f / (t * mMidGray < 0.001f ? 0.001f : t * mMidGray);
    }
}

__attribute__((weak)) void uToneMapControl::setState(cDraw* pdraw) {
    DDON_STUB("uToneMapControl::setState")
    /* stub */
}

void uToneMapControl::draw(cDraw* pdraw) {
    if (pdraw->mContext.pscene == nullptr) {
        return;
    }
    drawAvgLuminance(pdraw);
}

void uToneMapControl::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mToneMapType", &mToneMapType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAdjustCurve", &mAdjustCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMidGray", &mMidGray, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMinLuminance", &mMinLuminance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxLuminance", &mMaxLuminance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBtSensitivity", &mBtSensitivity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDkSensitivity", &mDkSensitivity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCenterRegion", &mCenterRegion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCenterWeight", &mCenterWeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCompressRange", &mCompressRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAvgLuminance", &mAvgLuminance[0], 32u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurLuminance", &mCurLuminance[0], 33u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneMapFactor", &mToneMapFactor[0], 33u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLogScene", reinterpret_cast<MtObject* *>(&mpLogScene), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLogScene64", reinterpret_cast<MtObject* *>(&mpLogScene64), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLogScene16", reinterpret_cast<MtObject* *>(&mpLogScene16), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLogScene4", reinterpret_cast<MtObject* *>(&mpLogScene4), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLogScene4C", reinterpret_cast<MtObject* *>(&mpLogScene4C), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpAvgLuminance", reinterpret_cast<MtObject* *>(&mpAvgLuminance[0]), 3u, 0u);
}

MtUI* uToneMapControl::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

MtObject* uOutlineFilter::Detector::MyDTI::newInstance() const {
    return new (16u) uOutlineFilter::Detector;
}

void uOutlineFilter::Detector::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mType", reinterpret_cast<s32*>(&mType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIDStart", &mIDStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIDEnd", &mIDEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthStart", &mDepthStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthEnd", &mDepthEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthBias", &mDepthBias, 0u, 0u);
}

MtUI* uOutlineFilter::Detector::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uOutlineFilter::MyDTI::newInstance() const {
    return new (16u) uOutlineFilter;
}

uOutlineFilter::~uOutlineFilter() {
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    if (mpTempTexture2 != nullptr) {
        mpTempTexture2->release();
        mpTempTexture2 = nullptr;
    }
    if (mpMiniTexture != nullptr) {
        mpMiniTexture->release();
        mpMiniTexture = nullptr;
    }
    if (mpMiniTexture2 != nullptr) {
        mpMiniTexture2->release();
        mpMiniTexture2 = nullptr;
    }
}

void uOutlineFilter::setOutlineType(uOutlineFilter::OUTLINE_TYPE v) {
    if (mOutlineType == v) {
        return;
    }
    mOutlineType = v;
    if (mpTempTexture) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    if (mpTempTexture2) {
        mpTempTexture2->release();
        mpTempTexture2 = nullptr;
    }
    if (mpMiniTexture) {
        mpMiniTexture->release();
        mpMiniTexture = nullptr;
    }
    if (mpMiniTexture2) {
        mpMiniTexture2->release();
        mpMiniTexture2 = nullptr;
    }
    if (mOutlineType >= OUTLINE_COMPLEX_1) {
        mpTempTexture = new (16u) nDraw::Texture(getDTI().getName(), "Temp1", sRender::getInstance()->getScreenSize().w, sRender::getInstance()->getScreenSize().h, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
        mpMiniTexture = new (16u) nDraw::Texture(getDTI().getName(), "TempMini1", sRender::getInstance()->getScreenSize().w / 2, sRender::getInstance()->getScreenSize().h / 2, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
        mpTempTexture2 = new (16u) nDraw::Texture(getDTI().getName(), "Temp2", sRender::getInstance()->getScreenSize().w, sRender::getInstance()->getScreenSize().h, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
        mpMiniTexture2 = new (16u) nDraw::Texture(getDTI().getName(), "TempMini2", sRender::getInstance()->getScreenSize().w / 2, sRender::getInstance()->getScreenSize().h / 2, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
    }
}

__attribute__((weak)) void uOutlineFilter::drawComplex(cDraw* pdraw) {
    DDON_STUB("uOutlineFilter::drawComplex")
    /* stub */
}

void uOutlineFilter::drawGeometry(cDraw* pdraw) {
    pdraw->setDrawPass(nDraw::PASS_TRANSPARENT, false);
    pdraw->setDrawPriority(mPriority);
    pdraw->pushContext(true);
    pdraw->setDrawMode(nDraw::MODE_OUTLINE);
    pdraw->setDrawPriorityOffset(1);
    pdraw->setDrawPass(nDraw::PASS_SOLID, false);
    bool cw = pdraw->isClockwise();
    pdraw->setClockwise(!cw);
    sUnit::getInstance()->draw(pdraw);
    pdraw->setClockwise(cw);
    pdraw->popContext(true);
}

__attribute__((weak)) void uOutlineFilter::drawImageBase(cDraw* pdraw) {
    DDON_STUB("uOutlineFilter::drawImageBase")
    /* stub */
}

__attribute__((weak)) void uOutlineFilter::draw(cDraw* pdraw) {
    DDON_STUB("uOutlineFilter::draw")
    /* stub */
}

void uOutlineFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mOutlineType", reinterpret_cast<MT_MFUNC>(&::uOutlineFilter::getOutlineType), reinterpret_cast<MT_MFUNC>(&::uOutlineFilter::setOutlineType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mGeometryThick", &mGeometryThick, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGeometryIDTest", &mGeometryIDTest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetector", static_cast<MtObject*>(&mDetector[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeEnable", &mFadeEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeStart", &mFadeStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeEnd", &mFadeEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeLimite", &mFadeLimite, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFilterType", reinterpret_cast<s32*>(&mFilterType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFilterLevel", &mFilterLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCompositeType", reinterpret_cast<s32*>(&mCompositeType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMultiColor", &mMultiColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor[0], 32u, 4u);
}

static auto ddon_emit_0x01b5ec40 __attribute__((used)) = &uOutlineFilter::getOutlineType;

MtUI* uOutlineFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

MtObject* uBokehFilter::MyDTI::newInstance() const {
    return new (16u) uBokehFilter;
}

uBokehFilter::~uBokehFilter() {
    if (mpNearTexture != nullptr) {
        mpNearTexture->release();
        mpNearTexture = nullptr;
    }
    if (mpFarTexture != nullptr) {
        mpFarTexture->release();
        mpFarTexture = nullptr;
    }
    if (mpSmallZ != nullptr) {
        mpSmallZ->release();
        mpSmallZ = nullptr;
    }
    if (mpInflateZ == nullptr) {
        return;
    }
    mpInflateZ->release();
    mpInflateZ = nullptr;
}

void uBokehFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mGradateColor", &mGradateColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNearBlurLimit", &mNearBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFarBlurLimit", &mFarBlurLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFocal", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::getFocal), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setFocal), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mNear", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::getNear), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setNear), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFar", reinterpret_cast<MT_MFUNC>(&::uDOFFilter::getFar), reinterpret_cast<MT_MFUNC>(&::uDOFFilter::setFar), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAperture", &mAperture, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFocalLength", &mFocalLength, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCoCScale", &mCoCScale, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCoCBias", &mCoCBias, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLowCoCScale", &mLowCoCScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPreset", &mPreset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPattern", &mPattern, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMipScale", &mMipScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMipBias", &mMipBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMipScaleNear", &mMipScaleNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMipScaleFar", &mMipScaleFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlphaScale", &mAlphaScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScaleNear", &mScaleNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScaleFar", &mScaleFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableNear", &mDisableNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableFar", &mDisableFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseFarReduction", &mUseFarReduction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCorrectReductionNoise", &mCorrectReductionNoise, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFast", &mFast, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFP16", &mFP16, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDithering", &mDithering, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTapPattern", &mTapPattern[0], 32u, 25u);
    s << MtProperty(static_cast<MtObject*>(this), "mTapCount", &mTapCount, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpNearTexture", reinterpret_cast<MtObject* *>(&mpNearTexture), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFarTexture", reinterpret_cast<MtObject* *>(&mpFarTexture), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture[0]", reinterpret_cast<MtObject* *>(&mpTempTexture[0]), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture[1]", reinterpret_cast<MtObject* *>(&mpTempTexture[1]), 2u, 0u);
}

MtUI* uBokehFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uBokehFilter::setComposite(cDraw* pdraw, f32 mipscale, MtFloat2* tappattern) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x2bcu, false);
    if (pct != nullptr) {
        pct->setScalarF(0x1000u, mipscale);
        pct->setScalarF(0x0u, mMipBias);
        pct->setScalarF(0x2000u, mAlphaScale);
        pct->setScalarF(0x3000u, 1.0f / mRangeCompression);
        pct->setScalarF(0x4000u, 0.0f);
        pct->setVectorArrayF(0x8400u, &tappattern->x, mTapCount);
        pdraw->endConstantBuffer(0x2bcu);
    }
}

void uBokehFilter::moveAfter() {
    if (mPreset < 3) {
        mTapCount = mPatternTemplates[mPreset].count;
        memcpy(mTapPattern, mPatternTemplates[mPreset].pattern, sizeof(mTapPattern));
    } else {
        const MtFloat2 TAP_PATTERN[25] = {
            {  1.0f,  1.0f }, {  0.5f,  1.0f }, {  0.0f,  1.0f }, { -0.5f,  1.0f }, { -1.0f,  1.0f },
            {  1.0f,  0.5f }, {  0.5f,  0.5f }, {  0.0f,  0.5f }, { -0.5f,  0.5f }, { -1.0f,  0.5f },
            {  1.0f,  0.0f }, {  0.5f,  0.0f }, {  0.0f,  0.0f }, { -0.5f,  0.0f }, { -1.0f,  0.0f },
            {  1.0f, -0.5f }, {  0.5f, -0.5f }, {  0.0f, -0.5f }, { -0.5f, -0.5f }, { -1.0f, -0.5f },
            {  1.0f, -1.0f }, {  0.5f, -1.0f }, {  0.0f, -1.0f }, { -0.5f, -1.0f }, { -1.0f, -1.0f },
        };
        mPattern |= 1 << 12;
        mTapCount = 0;
        u32 count = 0;
        u64 pattern = mPattern;
        while (pattern != 0) {
            if (pattern & 1) {
                mTapPattern[mTapCount] = TAP_PATTERN[count];
                mTapCount++;
            }
            pattern >>= 1;
            count++;
        }
    }
}

void uBokehFilter::sync() {
    // Approximate from the ELF
    if ((sRender::mpInstance)->mSRGBEnable) {
        if (mpSmallZ == nullptr) {
            mpSmallZ = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt1", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh) >> 31) >> 30)) >> 2), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + (static_cast<unsigned int>(static_cast<long>((sRender::mpInstance)->mScreenSize.wh) >> 63) >> 30)) >> 2), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpInflateZ == nullptr) {
            mpInflateZ = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt2", static_cast<unsigned int>((static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh)) * 1717986919) >> 63) + (static_cast<int>(static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh)) * 1717986919) >> 32) >> 1)), static_cast<unsigned int>((static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32)) * 1717986919) >> 63) + (static_cast<int>(static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32)) * 1717986919) >> 32) >> 1)), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpTempTexture[0] == nullptr) {
            mpTempTexture[0] = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt3", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh) >> 31)) >> 1), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + ((sRender::mpInstance)->mScreenSize.wh >> 63)) >> 1), 3u, 1u, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mDisableNear) {
            if (mpNearTexture != nullptr) {
                mpNearTexture->release();
                mpNearTexture = nullptr;
            }
        } else {
            if (mpNearTexture == nullptr) {
                mpNearTexture = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt4", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh) / 3), static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32) / 3), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        }
        if (mDisableFar) {
            if (mpFarTexture != nullptr) {
                mpFarTexture->release();
                mpFarTexture = nullptr;
            }
        } else {
            if (mpFarTexture == nullptr) {
                mpFarTexture = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt5", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh) / 3), static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32) / 3), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        }
    } else {
        if (mpSmallZ == nullptr) {
            mpSmallZ = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt1", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh) >> 31) >> 30)) >> 2), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + (static_cast<unsigned int>(static_cast<long>((sRender::mpInstance)->mScreenSize.wh) >> 63) >> 30)) >> 2), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpInflateZ == nullptr) {
            mpInflateZ = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt2", static_cast<unsigned int>((static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh)) * 1717986919) >> 63) + (static_cast<int>(static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh)) * 1717986919) >> 32) >> 1)), static_cast<unsigned int>((static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32)) * 1717986919) >> 63) + (static_cast<int>(static_cast<unsigned long>(static_cast<long>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32)) * 1717986919) >> 32) >> 1)), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mpTempTexture[0] == nullptr) {
            mpTempTexture[0] = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt3", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh + (static_cast<unsigned int>((sRender::mpInstance)->mScreenSize.wh) >> 31)) >> 1), static_cast<u32>(static_cast<int>(((sRender::mpInstance)->mScreenSize.wh >> 32) + ((sRender::mpInstance)->mScreenSize.wh >> 63)) >> 1), 3u, 1u, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
        }
        if (mDisableNear) {
            if (mpNearTexture != nullptr) {
                mpNearTexture->release();
                mpNearTexture = nullptr;
            }
        } else {
            if (mpNearTexture == nullptr) {
                mpNearTexture = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt4", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh) / 3), static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32) / 3), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        }
        if (mDisableFar) {
            if (mpFarTexture != nullptr) {
                mpFarTexture->release();
                mpFarTexture = nullptr;
            }
        } else {
            if (mpFarTexture == nullptr) {
                mpFarTexture = new (16u) nDraw::Texture(uBokehFilter::DTI.mName, "tt5", static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh) / 3), static_cast<u32>(static_cast<int>((sRender::mpInstance)->mScreenSize.wh >> 32) / 3), 1u, 1u, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 2u, nDraw::TEXMEMORY_VRAM);
            }
        }
    }
}

__attribute__((weak)) void uBokehFilter::draw(cDraw* pdraw) {
    DDON_STUB("uBokehFilter::draw")
    /* stub */
}

MtObject* uEdgeAntiAliasingFilter::MyDTI::newInstance() const {
    return new (16u) uEdgeAntiAliasingFilter;
}

uEdgeAntiAliasingFilter::~uEdgeAntiAliasingFilter() {
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
}

MtUI* uEdgeAntiAliasingFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uEdgeAntiAliasingFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEdgeDetectionType", reinterpret_cast<s32*>(&mEdgeDetectionType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAntiAliasingType", reinterpret_cast<s32*>(&mAntiAliasingType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthFactor", &mDepthFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthMinimum", &mDepthMinimum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSamplingFactor", &mSamplingFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture", reinterpret_cast<MtObject* *>(&mpTempTexture), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableTransparent", &mEnableTransparent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckEdgeWeight", &mCheckEdgeWeight, 2u, 0u);
}

void uEdgeAntiAliasingFilter::sync() {
}

__attribute__((weak)) void uEdgeAntiAliasingFilter::draw(cDraw* pdraw) {
    DDON_STUB("uEdgeAntiAliasingFilter::draw")
    /* stub */
}

MtObject* uGodRaysFilter::MyDTI::newInstance() const {
    return new (16u) uGodRaysFilter;
}

uGodRaysFilter::uGodRaysFilter() {
    mPriority = 0x400;
    mParam.init();
    mUpdate = true;
}

void uGodRaysFilter::GodRaysParam::init() {
    mColor = MtVector4::One;
    mDirection.x = MtVector3::AxisY.x;
    mDirection.y = MtVector3::AxisY.y;
    mDirection.z = MtVector3::AxisY.z;
    mDirection.pad_ = 0.0f;
    mPoint.x = MtVector3::Zero.x;
    mPoint.y = MtVector3::Zero.y;
    mPoint.z = MtVector3::Zero.z;
    mPoint.pad_ = 0.0f;
    mMaskRadius = 1000.0f;
    mMaskWeight = 1.0f;
    mDecay = 0.9f;
    mThreshold = 0.0f;
    mGamma = 1.0f;
    mDirectionLength = 10000.0f;
    mShadowFactor = 0.0f;
    mShadowThreshold = 1.0f;
    mStartZ = 10000.0f;
    mEndZ = 20000.0f;
    mScale = 1.0f;
    mpOcclusionFactor = nullptr;
    mpTempTexture = nullptr;
    mpFinal = nullptr;
    mpBlur[4] = nullptr;
    mpBlur[3] = nullptr;
    mpBlur[2] = nullptr;
    mpBlur[1] = nullptr;
    mpBlur[0] = nullptr;
    mOcclusionSphereRadius = 0.5f;
    mMode = 2;
    mQuality = 1;
    mIterativeNum = 3;
    mUsePoint = 0;
    mUseLDR = 0;
    mCutoff = 1;
    mShadow = 0;
    mGray = 0;
    mCullingEnable = 0;
    mScreenAttenuateFlag = 0;
    mOcclusionAlphaEnable = 0;
    mOcclusionBlurWidthEnable = 0;
    mOcclusionBlurWidthOffset = 1.0f;
    mOcclusionBlurWidthScale = 0.0f;
}

uGodRaysFilter::~uGodRaysFilter() {
    mParam.releaseTextures();
}

void uGodRaysFilter::GodRaysParam::releaseTextures() {
    if (mpBlur[0] != nullptr) {
        mpBlur[0]->release();
        mpBlur[0] = nullptr;
    }
    if (mpBlur[1] != nullptr) {
        mpBlur[1]->release();
        mpBlur[1] = nullptr;
    }
    if (mpBlur[2] != nullptr) {
        mpBlur[2]->release();
        mpBlur[2] = nullptr;
    }
    if (mpBlur[3] != nullptr) {
        mpBlur[3]->release();
        mpBlur[3] = nullptr;
    }
    if (mpBlur[4] != nullptr) {
        mpBlur[4]->release();
        mpBlur[4] = nullptr;
    }
    if (mpFinal != nullptr) {
        mpFinal->release();
        mpFinal = nullptr;
    }
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    if (mpOcclusionFactor != nullptr) {
        mpOcclusionFactor->release();
        mpOcclusionFactor = nullptr;
    }
}

void uGodRaysFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMode", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::getMode), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mQuality", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::getLevel), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setLevel), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mCutoff", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::isCutoff), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setCutoff), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUseLDR", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::isUseLDR), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setUseLDR), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUseShadow", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::isShadow), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setShadow), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mIterativeNum", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::getIterativeNum), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setIterativeNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUseGray", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::isGray), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setGray), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDecay", &mParam.mDecay, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mParam.mScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUsePoint", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::isUsePoint), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setUsePoint), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDirection", &mParam.mDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDirectionLength", &mParam.mDirectionLength, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPoint", &mParam.mPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionSphereRadius", &mParam.mOcclusionSphereRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUseOcclusionBlurWidth", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::isOcclusionBlurWidthEnable), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setOcclusionBlurWidthEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mUseOcclusionAlpha", reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::isOcclusionAlphaEnable), reinterpret_cast<MT_MFUNC>(&::uGodRaysFilter::setOcclusionAlphaEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionBlurWidthScale", &mParam.mOcclusionBlurWidthScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionBlurWidthOffset", &mParam.mOcclusionBlurWidthOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaskWeight", &mParam.mMaskWeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaskRadius", &mParam.mMaskRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThreshold", &mParam.mThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowThreshold", &mParam.mShadowThreshold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartZ", &mParam.mStartZ, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndZ", &mParam.mEndZ, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowFactor", &mParam.mShadowFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGamma", &mParam.mGamma, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mParam.mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFinal", reinterpret_cast<MtObject* *>(&mParam.mpFinal), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpOcclusionFactor", reinterpret_cast<MtObject* *>(&mParam.mpOcclusionFactor), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture", reinterpret_cast<MtObject* *>(&mParam.mpTempTexture), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpBlur", reinterpret_cast<MtObject* *>(&mParam.mpBlur[0]), 35u, 5u);
}

static auto ddon_emit_0x01b5ec80 __attribute__((used)) = &uGodRaysFilter::getMode;

static auto ddon_emit_0x01b5ec90 __attribute__((used)) = &uGodRaysFilter::setMode;

static auto ddon_emit_0x01b5ecc0 __attribute__((used)) = &uGodRaysFilter::getLevel;

static auto ddon_emit_0x01b5ecd0 __attribute__((used)) = &uGodRaysFilter::setLevel;

bool uGodRaysFilter::isCutoff() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 146)) & 4) >> 2);
}

static auto ddon_emit_0x01b5ed10 __attribute__((used)) = &uGodRaysFilter::setCutoff;

bool uGodRaysFilter::isUseLDR() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 146)) & 2) >> 1);
}

static auto ddon_emit_0x01b5ed40 __attribute__((used)) = &uGodRaysFilter::setUseLDR;

bool uGodRaysFilter::isShadow() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 146)) & 8) >> 3);
}

void uGodRaysFilter::setShadow(bool b) {
    if (mParam.mShadow ? !b : b) {
        mUpdate = true;
    }
    mParam.mShadow = b;
}

static auto ddon_emit_0x01b5edb0 __attribute__((used)) = &uGodRaysFilter::getIterativeNum;

static auto ddon_emit_0x01b5edc0 __attribute__((used)) = &uGodRaysFilter::setIterativeNum;

bool uGodRaysFilter::isGray() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 146)) & 16) >> 4);
}

static auto ddon_emit_0x01b5ede0 __attribute__((used)) = &uGodRaysFilter::setGray;

bool uGodRaysFilter::isUsePoint() {
    return static_cast<bool>(mParam.mUsePoint);
}

static auto ddon_emit_0x01b5ee10 __attribute__((used)) = &uGodRaysFilter::setUsePoint;

bool uGodRaysFilter::isOcclusionBlurWidthEnable() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 147)) & 32) >> 5);
}

void uGodRaysFilter::setOcclusionBlurWidthEnable(bool b) {
    if (isOcclusionFactorEnable() != b) {
        mUpdate = true;
    }
    mParam.mOcclusionBlurWidthEnable = b ? 1 : 0;
}

bool uGodRaysFilter::isOcclusionAlphaEnable() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 147)) & 16) >> 4);
}

void uGodRaysFilter::setOcclusionAlphaEnable(bool b) {
    if (isOcclusionFactorEnable() != b) {
        mUpdate = true;
    }
    mParam.mOcclusionAlphaEnable = b ? 1 : 0;
}

MtUI* uGodRaysFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uGodRaysFilter::moveAfter() {
    if (!mUpdate) {
        return;
    }
    mParam.releaseTextures();
    mParam.createTextures(static_cast<uFilter*>(this));
    mUpdate = false;
}

__attribute__((weak)) void uGodRaysFilter::GodRaysParam::createTextures(uFilter* pOwner) {
    DDON_STUB("uGodRaysFilter::GodRaysParam::createTextures")
    /* stub */
}

void uGodRaysFilter::draw(cDraw* pdraw) {
    if (!mUpdate) {
        uGodRaysFilter::drawGodRays(pdraw, static_cast<uFilter*>(this), mParam, 1.0f);
    }
}

__attribute__((weak)) void uGodRaysFilter::drawGodRays(cDraw* pdraw, uFilter* pOwner, const uGodRaysFilter::GodRaysParam& Param, f32 Transparency) {
    DDON_STUB("uGodRaysFilter::drawGodRays")
    /* stub */
}

__attribute__((weak)) void uGodRaysFilter::drawGodRaysOrthonormalCoordinateFast(cDraw* pdraw, const uGodRaysFilter::GodRaysParam& Param) {
    DDON_STUB("uGodRaysFilter::drawGodRaysOrthonormalCoordinateFast")
    /* stub */
}

__attribute__((weak)) void uGodRaysFilter::drawGodRaysOrthonormalCoordinate(cDraw* pdraw, const uGodRaysFilter::GodRaysParam& Param) {
    DDON_STUB("uGodRaysFilter::drawGodRaysOrthonormalCoordinate")
    /* stub */
}

__attribute__((weak)) void uGodRaysFilter::drawGodRaysPolarCoordinate(cDraw* pdraw, const uGodRaysFilter::GodRaysParam& Param) {
    DDON_STUB("uGodRaysFilter::drawGodRaysPolarCoordinate")
    /* stub */
}

void uGodRaysFilter::GodRaysParam::update(const uGodRaysFilter::GodRaysParam& Param) {
    nDraw::Texture* pBlur[5];
    for (s32 ctr = 0; ctr < 5; ++ctr) {
        pBlur[ctr] = mpBlur[ctr];
    }
    nDraw::Texture* pFinal = mpFinal;
    nDraw::Texture* pTempTexture = mpTempTexture;
    nDraw::Texture* pOcclusionFactor = mpOcclusionFactor;
    
    // workaround
    memcpy(this, &Param, sizeof(uGodRaysFilter::GodRaysParam));
    
    for (s32 ctr = 0; ctr < 5; ++ctr) {
        mpBlur[ctr] = pBlur[ctr];
    }
    mpFinal = pFinal;
    mpTempTexture = pTempTexture;
    mpOcclusionFactor = pOcclusionFactor;
}

bool uGodRaysFilter::GodRaysParam::isTexturesCreated() const {
    if (mpFinal != nullptr) {
        if (mpTempTexture != nullptr) {
            if (mpOcclusionFactor != nullptr) {
                if (mpBlur[0] != nullptr) {
                    if (mpBlur[1] != nullptr) {
                        if (mpBlur[2] != nullptr) {
                            if (mpBlur[3] != nullptr) {
                                return mpBlur[4] != nullptr;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

MtObject* uChromaticAberrationFilter::MyDTI::newInstance() const {
    return new (16u) uChromaticAberrationFilter;
}

uChromaticAberrationFilter::uChromaticAberrationFilter() {
    mDistortion = -1.0f;
    mFocusBegin = 1000.0f;
    mFocusEnd = 100.0f;
    mUseMask = false;
    mSoftness = 0.0f;
    mScaler = 1.0f;
    nDraw::Scene* p_scene = sRender::getInstance()->getPrimaryScene();
    nDraw::FORMAT_TYPE fmt = p_scene->getTexture(nDraw::PASS_FILTER)->getFormat();
    mpTexture = new (16u) nDraw::Texture(getDTI().getName(), "mpTexture", sRender::getInstance()->getScreenSize().w, sRender::getInstance()->getScreenSize().h, 3, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
    mpTempTexture[0] = new (16u) nDraw::Texture(getDTI().getName(), "mpTexture1", sRender::getInstance()->getScreenSize().w >> 1, sRender::getInstance()->getScreenSize().h >> 1, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
    mpTempTexture[1] = new (16u) nDraw::Texture(getDTI().getName(), "mpTexture2", sRender::getInstance()->getScreenSize().w >> 2, sRender::getInstance()->getScreenSize().h >> 2, 1, 1, fmt, nDraw::USAGE_RENDERTARGET, 2, nDraw::TEXMEMORY_VRAM);
    if (sRender::getInstance()->isSRGBEnable()) {
        if (sRender::getInstance()->getPrimaryScene()->getHDRType() == nDraw::HDR_FLOAT && (sRender::getInstance()->getCaps().rtf & 4)) {
            mpToneMap = new (16u) nDraw::Texture(1024, 1, 1, nDraw::FORMAT_R10G10B10A2_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
        } else {
            mpToneMap = new (16u) nDraw::Texture(1024, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
        }
    } else {
        mpToneMap = new (16u) nDraw::Texture(256, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    mpDistortionTexture = nullptr;
    mToneCurve = false;
    mSampleCount = 2;
    mToneCurveR = MtHermiteCurve::Linear;
    mToneCurveG = MtHermiteCurve::Linear;
    mToneCurveB = MtHermiteCurve::Linear;
}

uChromaticAberrationFilter::~uChromaticAberrationFilter() {
    if (mpDistortionTexture != nullptr) {
        mpDistortionTexture->release();
        mpDistortionTexture = nullptr;
    }
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    if (mpToneMap != nullptr) {
        mpToneMap->release();
        mpToneMap = nullptr;
    }
    for (u32 i = 0; i < 2; i++) {
        if (mpTempTexture[i] != nullptr) {
            mpTempTexture[i]->release();
            mpTempTexture[i] = nullptr;
        }
    }
}

void uChromaticAberrationFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDistortion", &mDistortion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScaler", &mScaler, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSoftness", &mSoftness, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDistortionTexture", "resource", static_cast<void*>(&mpDistortionTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseMask", &mUseMask, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFocusBegin", &mFocusBegin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFocusEnd", &mFocusEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSampleCount", &mSampleCount, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneCurve", &mToneCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneCurveR", &mToneCurveR, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneCurveG", &mToneCurveG, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToneCurveB", &mToneCurveB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpToneMap", reinterpret_cast<MtObject* *>(&mpToneMap), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexture", reinterpret_cast<MtObject* *>(&mpTexture), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture[0]", reinterpret_cast<MtObject* *>(&mpTempTexture[0]), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTempTexture[1]", reinterpret_cast<MtObject* *>(&mpTempTexture[1]), 2u, 0u);
}

MtUI* uChromaticAberrationFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uChromaticAberrationFilter::move() {
}

__attribute__((weak)) void uChromaticAberrationFilter::draw(cDraw* pdraw) {
    DDON_STUB("uChromaticAberrationFilter::draw")
    /* stub */
}

MtObject* uTangentBlurFilter::MyDTI::newInstance() const {
    return new (16u) uTangentBlurFilter;
}

uTangentBlurFilter::~uTangentBlurFilter() {
}

void uTangentBlurFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlurType", &mBlurType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVelocityScale", &mVelocityScale, 0u, 0u);
}

MtUI* uTangentBlurFilter::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uTangentBlurFilter::move() {
}

void uTangentBlurFilter::draw(cDraw* pdraw) {
    if (!sRender::getInstance()->mIsDrawFilterArray[sRender::DRAW_FILTER_TANGENTBLUR]) {
        return;
    }
    nDraw::Scene* scn_ptr = pdraw->getScene();
    if (!scn_ptr) {
        return;
    }
    nDraw::Texture* ptmap = scn_ptr->mpTanBuffer;
    if (!ptmap) {
        return;
    }
    nDraw::Texture* psmap = scn_ptr->getTexture(nDraw::PASS_TANGENT);
    if (!psmap) {
        return;
    }
    pdraw->setDrawPass(nDraw::PASS_OVERLAP, false);
    pdraw->mContext.priority = -1;
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(709, false);
    if (pct) {
        pct->setScalarF(0, mVelocityScale);
        pdraw->endConstantBuffer(709);
    }
    pdraw->pushContext(false);
    MtRect vp = pdraw->getViewport();
    pdraw->resolve(vp, vp.lt(), pdraw->getScene()->getTexture(nDraw::PASS_TANGENT), 0, 0);
    pdraw->setTexture(0x0af34338, psmap);
    pdraw->setTexture(0x349123b2, ptmap);
    pdraw->setDepthStencilState(440, 0);
    pdraw->setRasterizerState(449);
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    pdraw->setBlendState(389, MtColor::White);
    if (mBlurType == BLUR_4POINT) {
        pdraw->setTechnique  (0x664dbb39, 0, 0);
    } else if (mBlurType == BLUR_8POINT) {
        pdraw->setTechnique(0x664dbb39, 1, 0);
    }
    MtSize scene = pdraw->getRenderTargetSize();
    MtRect viewport = pdraw->getViewport();
    MtRect src(scene);
    pdraw->setViewport(viewport);
    drawRegion(pdraw, vp, src, scene);
    pdraw->popContext(false);
}

const MtDTI& uFilter::getDTI() const {
    return uFilter::DTI;
}

const MtDTI& uDOFFilter::getDTI() const {
    return uDOFFilter::DTI;
}

const MtDTI& uTVNoiseFilter::getDTI() const {
    return uTVNoiseFilter::DTI;
}

const MtDTI& uImagePlaneFilter::getDTI() const {
    return uImagePlaneFilter::DTI;
}

const MtDTI& uCrossFadeFilter::getDTI() const {
    return uCrossFadeFilter::DTI;
}

const MtDTI& uVolumeNoiseFilter::getDTI() const {
    return uVolumeNoiseFilter::DTI;
}

const MtDTI& uNoiseFogFilter::getDTI() const {
    return uNoiseFogFilter::DTI;
}

const MtDTI& uRadialBlurFilter::getDTI() const {
    return uRadialBlurFilter::DTI;
}

const MtDTI& uMotionBlurFilter::getDTI() const {
    return uMotionBlurFilter::DTI;
}

const MtDTI& uHazeFilter::getDTI() const {
    return uHazeFilter::DTI;
}

const MtDTI& uFishEyeFilter::getDTI() const {
    return uFishEyeFilter::DTI;
}

const MtDTI& uColorFogFilter::getDTI() const {
    return uColorFogFilter::DTI;
}

const MtDTI& uBlurFilter::getDTI() const {
    return uBlurFilter::DTI;
}

const MtDTI& uColorCorrectFilter::Corrector::getDTI() const {
    return uColorCorrectFilter::Corrector::DTI;
}

const MtDTI& uColorCorrectFilter::getDTI() const {
    return uColorCorrectFilter::DTI;
}

const MtDTI& uLightScatteringFilter::getDTI() const {
    return uLightScatteringFilter::DTI;
}

const MtDTI& uBloomFilter::getDTI() const {
    return uBloomFilter::DTI;
}

const MtDTI& uToneMapControl::getDTI() const {
    return uToneMapControl::DTI;
}

void uToneMapControl::getDrawUnitState(u32& type, u32& priority) const {
    type = 6;
    priority = 0;
}

const MtDTI& uOutlineFilter::Detector::getDTI() const {
    return uOutlineFilter::Detector::DTI;
}

const MtDTI& uOutlineFilter::getDTI() const {
    return uOutlineFilter::DTI;
}

const MtDTI& uBokehFilter::getDTI() const {
    return uBokehFilter::DTI;
}

const MtDTI& uEdgeAntiAliasingFilter::getDTI() const {
    return uEdgeAntiAliasingFilter::DTI;
}

const MtDTI& uGodRaysFilter::getDTI() const {
    return uGodRaysFilter::DTI;
}

const MtDTI& uChromaticAberrationFilter::getDTI() const {
    return uChromaticAberrationFilter::DTI;
}

const MtDTI& uTangentBlurFilter::getDTI() const {
    return uTangentBlurFilter::DTI;
}

inline uFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFilter::MyDTI uFilter::DTI("uFilter", &::cUnit::DTI, 88ul, 0u, 1u);

inline uDOFFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDOFFilter::MyDTI uDOFFilter::DTI("uDOFFilter", &::uFilter::DTI, 224ul, 0u, 0u);

inline uTVNoiseFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uTVNoiseFilter::MyDTI uTVNoiseFilter::DTI("uTVNoiseFilter", &::uFilter::DTI, 272ul, 0u, 0u);

inline uImagePlaneFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uImagePlaneFilter::MyDTI uImagePlaneFilter::DTI("uImagePlaneFilter", &::uFilter::DTI, 144ul, 0u, 0u);

inline uCrossFadeFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCrossFadeFilter::MyDTI uCrossFadeFilter::DTI("uCrossFadeFilter", &::uFilter::DTI, 96ul, 0u, 0u);

inline uVolumeNoiseFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uVolumeNoiseFilter::MyDTI uVolumeNoiseFilter::DTI("uVolumeNoiseFilter", &::uFilter::DTI, 240ul, 0u, 2u);

inline uNoiseFogFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uNoiseFogFilter::MyDTI uNoiseFogFilter::DTI("uNoiseFogFilter", &::uFilter::DTI, 224ul, 0u, 2u);

inline uRadialBlurFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRadialBlurFilter::MyDTI uRadialBlurFilter::DTI("uRadialBlurFilter", &::uFilter::DTI, 304ul, 0u, 0u);

inline uMotionBlurFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMotionBlurFilter::MyDTI uMotionBlurFilter::DTI("uMotionBlurFilter", &::uFilter::DTI, 200ul, 0u, 0u);

inline uHazeFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHazeFilter::MyDTI uHazeFilter::DTI("uHazeFilter", &::uFilter::DTI, 224ul, 0u, 0u);

inline uFishEyeFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFishEyeFilter::MyDTI uFishEyeFilter::DTI("uFishEyeFilter", &::uFilter::DTI, 104ul, 0u, 0u);

inline uColorFogFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uColorFogFilter::MyDTI uColorFogFilter::DTI("uColorFogFilter", &::uFilter::DTI, 144ul, 0u, 2u);

inline uBlurFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBlurFilter::MyDTI uBlurFilter::DTI("uBlurFilter", &::uFilter::DTI, 240ul, 0u, 0u);

inline uColorCorrectFilter::Corrector::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uColorCorrectFilter::Corrector::MyDTI uColorCorrectFilter::Corrector::DTI("uColorCorrectFilter::Corrector", &::MtObject::DTI, 64ul, 0u, 0u);

inline uColorCorrectFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uColorCorrectFilter::MyDTI uColorCorrectFilter::DTI("uColorCorrectFilter", &::uFilter::DTI, 2272ul, 0u, 0u);

inline uLightScatteringFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLightScatteringFilter::MyDTI uLightScatteringFilter::DTI("uLightScatteringFilter", &::uFilter::DTI, 176ul, 0u, 2u);

inline uBloomFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBloomFilter::MyDTI uBloomFilter::DTI("uBloomFilter", &::uFilter::DTI, 256ul, 0u, 0u);

inline uToneMapControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uToneMapControl::MyDTI uToneMapControl::DTI("uToneMapControl", &::uFilter::DTI, 384ul, 0u, 0u);

inline uOutlineFilter::Detector::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOutlineFilter::Detector::MyDTI uOutlineFilter::Detector::DTI("uOutlineFilter::Detector", &::MtObject::DTI, 32ul, 0u, 0u);

inline uOutlineFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOutlineFilter::MyDTI uOutlineFilter::DTI("uOutlineFilter", &::uFilter::DTI, 400ul, 0u, 0u);

inline uBokehFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBokehFilter::MyDTI uBokehFilter::DTI("uBokehFilter", &::uDOFFilter::DTI, 512ul, 0u, 0u);

inline uEdgeAntiAliasingFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEdgeAntiAliasingFilter::MyDTI uEdgeAntiAliasingFilter::DTI("uEdgeAntiAliasingFilter", &::uFilter::DTI, 120ul, 0u, 0u);

inline uGodRaysFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGodRaysFilter::MyDTI uGodRaysFilter::DTI("uGodRaysFilter", &::uFilter::DTI, 336ul, 0u, 0u);

inline uChromaticAberrationFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uChromaticAberrationFilter::MyDTI uChromaticAberrationFilter::DTI("uChromaticAberrationFilter", &::uFilter::DTI, 368ul, 0u, 0u);

inline uTangentBlurFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uTangentBlurFilter::MyDTI uTangentBlurFilter::DTI("uTangentBlurFilter", &::uFilter::DTI, 104ul, 0u, 0u);

inline void* uBloomFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uBloomFilter::DTI.::MtDTI::getID());
}

inline uBloomFilter::uBloomFilter() {
    setDrawMode(nDraw::MODE_DEFAULT);
    setPriority(1000);
    mParam.init();
    mParam.createTextures(this);
}

inline uColorCorrectFilter::Corrector::Corrector() {
    mParams.mFactor = MtVector3(0.5f, 0.5f, 0.5f);
    mParams.mFactor2 = MtVector3(1.0f, 1.0f, 1.0f);
    mParams.mType = 0;
    mParams.mEnable = true;
}

inline void* uColorCorrectFilter::Corrector::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uColorCorrectFilter::Corrector::DTI)->memAlloc(sz, align, ::uColorCorrectFilter::Corrector::DTI.::MtDTI::getID());
}

inline void* uColorFogFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uColorFogFilter::DTI.::MtDTI::getID());
}

inline uColorFogFilter::uColorFogFilter() {
    setPriority(8);
    mType = FOG_LINEAR;
    mColor = MtVector4::One;
    mEaseCurve = MtEaseCurve::Exponent;
    mDensity = 0.0001f;
    mDepthStart = 1000.0f;
    mDepthEnd = 30000.0f;
    mHeightStart = 100.0f;
    mHeightEnd = 0.0f;
    mBlendStateType = 2;
}

inline void* uCrossFadeFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCrossFadeFilter::DTI.::MtDTI::getID());
}

inline uCrossFadeFilter::uCrossFadeFilter() {
    mBlend = 1.0f;
    setPriority(100000);
    mCached = false;
}

inline void* uEdgeAntiAliasingFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uEdgeAntiAliasingFilter::DTI.::MtDTI::getID());
}

inline uEdgeAntiAliasingFilter::uEdgeAntiAliasingFilter() {
    setPriority(0x7fffffe);
    mEdgeDetectionType = DETECTION_DEPTH;
    mAntiAliasingType = 0;
    mDepthFactor = 4.0f;
    mDepthMinimum = 0.00001f;
    mSamplingFactor = 0.5f;
    mpTempTexture = nullptr;
    mEnableTransparent = true;
    mCheckEdgeWeight = false;
}

inline void uFilter::setDrawPass(cDraw* pdraw) {
    // unproven
    static const nDraw::PASS_TYPE pass[9] = {nDraw::PASS_BEGIN, nDraw::PASS_SOLID, nDraw::PASS_OVERLAP, nDraw::PASS_TRANSPARENT, nDraw::PASS_TRANSPARENT, nDraw::PASS_FILTER, nDraw::PASS_SCREEN, nDraw::PASS_END, nDraw::PASS_DISTORTION};
    pdraw->setDrawPass(pass[mPass], false);
    if (mPass == PASS_SCREEN) {
        pdraw->setDrawPriority((mPriority & 0xfffff) | (mScreenLayer << 20));
    } else {
        pdraw->setDrawPriority(mPriority);
    }
}

inline void* uFishEyeFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uFishEyeFilter::DTI.::MtDTI::getID());
}

inline uFishEyeFilter::uFishEyeFilter() {
    setPriority(0x1040);
    mCurvature = 0.5f;
    mpTempTexture = nullptr;
}

inline void* uGodRaysFilter::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGodRaysFilter::DTI)->memAlloc(sz, align, ::uGodRaysFilter::DTI.getID());
}

inline void* uHazeFilter::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uHazeFilter::DTI)->memAlloc(sz, align, uHazeFilter::DTI.getID());
}

inline uHazeFilter::uHazeFilter() {
    // unproven
    setPriority(0x1020);
    mUVWOffset = MtVector3(0.0f, 0.0f, 0.0f);
    mNoiseTexScale = 1.0f;
    mDirection = -MtVector4::AxisY;
    mSpeed = 0.005f;
    mHazeScale = 0.05f;
    mMoveScale = 0.0f;
    mCameraPosPrev = MtVector3::Zero;
    mCameraPos = MtVector3::Zero;
    mpVolumeNoiseTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "system\\filter\\VolumeNoise_LIN", 1u));
    mpHazeSrc = nullptr;
    mInvSrc = false;
    mSrcZ = false;
    mDepthStart = 1000.0f;
    mDepthEnd = 30000.0f;
    mHeightStart = 100.0f;
    mHeightEnd = 0.0f;
    mpTempTexture = nullptr;
}

inline void* uLightScatteringFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uLightScatteringFilter::DTI.::MtDTI::getID());
}

inline uLightScatteringFilter::uLightScatteringFilter() {
    setPriority(23000);
    mMeiScattering = MtVector3(100.0f, 100.0f, 100.0f);
    mRaylieghScattering = MtVector3(100.0f, 100.0f, 100.0f);
    mSunColor = MtVector3::One;
    mMeiDirective = 0.0f;
    mSunDir = MtVector3(1.0f, 0.0f, 0.0f);
    mBlendFactor = 0.5f;
}

inline void* uNoiseFogFilter::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uNoiseFogFilter::DTI)->memAlloc(sz, align, uNoiseFogFilter::DTI.getID());
}

inline uNoiseFogFilter::uNoiseFogFilter() {
    // unproven
    setPriority(8);
    mColor = MtVector4::One;
    mTexScale = 0.4f;
    mBias = 0.0f;
    mUVWOffset = MtVector3(0.0f, 0.0f, 0.0f);
    mDirection = MtVector4::AxisZ;
    mSpeed = 0.001f;
    mMoveScale = 1.0f;
    mCameraPosPrev = MtVector3::Zero;
    mCameraPos = MtVector3::Zero;
    mDepthStart = 1000.0f;
    mDepthEnd = 30000.0f;
    mHeightStart = 100.0f;
    mHeightEnd = 0.0f;
    mpVolumeNoiseTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "system\\filter\\VolumeNoise_LIN", 1u));
}

inline void* uOutlineFilter::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uOutlineFilter::DTI)->memAlloc(sz, align, uOutlineFilter::DTI.getID());
}

inline uOutlineFilter::uOutlineFilter() {
    // unproven
    setDrawMode(1);
    setPass(PASS_FILTER);
    setPriority(0);
    mOutlineType = OUTLINE_NONE;
    mFilterType = FILTER_NONE;
    mFilterLevel = 0;
    mCompositeType = COMPOSITE_MODULATE;
    for (u32 i = 0; i < 4; i++) {
        mColor[i] = MtVector4::One;
    }
    mMultiColor = false;
    mFadeEnable = false;
    mFadeStart = 0.0f;
    mFadeEnd = 10000.0f;
    mFadeLimite = 0.0f;
    mGeometryThick = 2.0f;
    mGeometryIDTest = false;
    mpTempTexture = nullptr;
    mpTempTexture2 = nullptr;
    mpMiniTexture = nullptr;
    mpMiniTexture2 = nullptr;
}

inline void* uRadialBlurFilter::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uRadialBlurFilter::DTI)->memAlloc(sz, align, ::uRadialBlurFilter::DTI.getID());
}

inline uRadialBlurFilter::uRadialBlurFilter() {
    mPriority = 0x1004;
    mParam.init();
    mParam.createTextures(this);
}

inline void* uTVNoiseFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uTVNoiseFilter::DTI.::MtDTI::getID());
}

inline uTVNoiseFilter::uTVNoiseFilter() {
    setPriority(32);
    setDrawMode(nDraw::MODE_DEFAULT);
    mNoisyUVOffset = MtVector3(0.0f, 0.0f, 0.0f);
    mRandomUVOffset = true;
    mNoisePower = 0.15f;
    mNoisePowerCroma = 0.25f;
    mScaleY = 1.0f;
    mScaleCrCb = 0.25f;
    mScanlineSize = 1;
    mScanlineAlpha = 0.5f;
    mpTVNoiseTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "system\\filter\\TVNoise_LIN", 1));
    mpTVMaskTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "system\\filter\\TVMask_LIN", 1));
    mEnableBlankScan = true;
    mBlankOfs_y = 0.0f;
    mBlankSpeed = 144.0f;
    mBlankAlpha = 32;
    mBlankSize = 360.0f;
    mShockNoiseFreq = 0.0f;
    mHSyncNoiseAmplitude = 0.0f;
    mVSyncNoiseAmplitude = 0.0f;
    mShockDetailReduction = 1.0f;
    mHSyncBlankWidth = 0.2f;
    mVSyncBlankWidth = 0.2f;
    mpTempTexture = nullptr;
    mShockNoiseTime = 0;
    mVSyncBlankColor = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
}

inline void* uTangentBlurFilter::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uTangentBlurFilter::DTI.::MtDTI::getID());
}

inline uTangentBlurFilter::uTangentBlurFilter() {
    mBlurType = BLUR_8POINT;
    mVelocityScale = 1.0f;
}

inline void* uVolumeNoiseFilter::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(uVolumeNoiseFilter::DTI)->memAlloc(sz, align, uVolumeNoiseFilter::DTI.getID());
}

inline uVolumeNoiseFilter::uVolumeNoiseFilter() {
    // unproven
    setPriority(8);
    mColor = MtVector4::One;
    mTexScale = 0.4f;
    mBias = 0.0f;
    mUVWOffset = MtVector3(0.0f, 0.0f, 0.0f);
    mDirection = MtVector4::AxisZ;
    mSpeed = 0.001f;
    mEaseCurve = MtEaseCurve::Exponent;
    mMoveScale = 0.0f;
    mDepthCenter = 0.5f;
    mCameraPosPrev = MtVector3::Zero;
    mCameraPos = MtVector3::Zero;
    mBlendStateType = BS_BLENDADD;
    mpVolumeNoiseTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "system\\filter\\VolumeNoise_LIN", 1u));
}

