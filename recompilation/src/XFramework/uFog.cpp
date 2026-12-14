// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uFog.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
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

__attribute__((weak)) void uFog::usage() {
}

const MtDTI& uFog::getDTI() const {
    return uFog::DTI;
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

__attribute__((weak)) void uFog::move() {
    DDON_STUB("uFog::move")
    /* stub */
}

void uFog::moveAfter() {
    // Approximate from the ELF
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
            if (mpModel == nullptr) {
                if (mpImplicitSurface == nullptr) {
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
    // Approximate from the ELF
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

bool uFog::isValidDrawBySystem() const {
    return true;
}

void uFog::getDrawUnitState(u32& type, u32& priority) const {
    type = 5;
    priority = 0;
}

__attribute__((weak)) void uFog::copyRegion(cDraw* pdraw, const MtRect& dst_rect, const MtRect& src_rect, const MtSize& src_size) {
    DDON_STUB("uFog::copyRegion")
    /* stub */
}

__attribute__((weak)) void uFog::drawDepth(cDraw* pdraw) {
    DDON_STUB("uFog::drawDepth")
    /* stub */
}

__attribute__((weak)) void uFog::drawModel(cDraw* pdraw) {
    DDON_STUB("uFog::drawModel")
    /* stub */
}

__attribute__((weak)) void uFog::drawImplicitSurface(cDraw* pdraw) {
    DDON_STUB("uFog::drawImplicitSurface")
    /* stub */
}

inline uFog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFog::MyDTI uFog::DTI("uFog", &::cUnit::DTI, 448ul, 0u, 1u);

MtObject* uFog::MyDTI::newInstance() const {
    return nullptr;
}

