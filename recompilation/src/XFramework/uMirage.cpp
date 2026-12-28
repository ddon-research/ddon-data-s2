// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uMirage.h"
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
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nGUI.h"
#include "rModel.h"
#include "rTexture.h"
#include "sRender.h"
#include "sResource.h"
#include "sScene.h"
#include "sUnit.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uMirage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMirage::MyDTI uMirage::DTI("uMirage", &::cUnit::DTI, 320ul, 0u, 0u);

MtObject* uMirage::MyDTI::newInstance() const {
    return new (16u) uMirage;
}

void uMirage::usage() {
}

uMirage::uMirage() : mNear(5000.0f), mFar(100000.0f), mMinAltitude(-50.0f), mMinThresholdAltitude(50.0f), mMaxThresholdAltitude(450.0f), mMaxAltitude(500.0f), mNoise(true), mpNoiseTexture(nullptr), mNoiseOffset(MtVector3::Zero), mNoiseDir(-MtVector4::AxisY), mCurrentOffset(MtVector3::Zero), mNoiseSpeed(0.005f), mNoiseScale(1.0f), mBias(0.02f), mBlurDispersion(5.0f), mRefraction(false), mRefractConst(-0.05f), mpRefractionMap(nullptr), mpRefractionDepthMap(nullptr), mpSectioningDepthMap(nullptr), mpBlurTemp(nullptr), mQuality(HI_QUALITY), mType(NONE), mDepthBlend(false), mDepth(200.0f), mpHeatDepth(nullptr), mpHeatModel(nullptr), mHeatHeight(100.0f), mHeatModelScl(1.0f, 1.0f, 1.0f), mHeatModelRot(0.0f, 0.0f, 0.0f), mHeatModelPos(0.0f, 0.0f, 0.0f), mDebug(false) {
    setDraw(true);
    setDrawMode(1);
    mpNoiseTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "system\\filter\\VolumeNoise", 1));
}

uMirage::~uMirage() {
    if (mpRefractionMap != nullptr) {
        mpRefractionMap->release();
        mpRefractionMap = nullptr;
    }
    if (mpRefractionDepthMap != nullptr) {
        mpRefractionDepthMap->release();
        mpRefractionDepthMap = nullptr;
    }
    if (mpSectioningDepthMap != nullptr) {
        mpSectioningDepthMap->release();
        mpSectioningDepthMap = nullptr;
    }
    if (mpBlurTemp != nullptr) {
        mpBlurTemp->release();
        mpBlurTemp = nullptr;
    }
    if (mpHeatDepth != nullptr) {
        mpHeatDepth->release();
        mpHeatDepth = nullptr;
    }
    if (mpNoiseTexture != nullptr) {
        mpNoiseTexture->release();
        mpNoiseTexture = nullptr;
    }
    if (mpHeatModel != nullptr) {
        mpHeatModel->release();
        mpHeatModel = nullptr;
    }
}

void uMirage::move() {
    if (mNoise && mpNoiseTexture != nullptr) {
        if (fabsf(mNoiseSpeed) > 0.0f) {
                        MtVector3 dir = MtVector3(mNoiseDir.x, mNoiseDir.y, mNoiseDir.z) * mNoiseSpeed * getDeltaTime();
                        mCurrentOffset = mCurrentOffset + dir;
        } else {
            mCurrentOffset = mNoiseOffset;
        }
        if (mCurrentOffset.x > 1.0f) {
            mCurrentOffset.x = -1.0f;
        } else if (mCurrentOffset.x < -1.0f) {
            mCurrentOffset.x = 1.0f;
        }
        if (mCurrentOffset.y > 1.0f) {
            mCurrentOffset.y = -1.0f;
        } else if (mCurrentOffset.y < -1.0f) {
            mCurrentOffset.y = 1.0f;
        }
        if (mCurrentOffset.z > 1.0f) {
            mCurrentOffset.z = -1.0f;
        } else if (mCurrentOffset.z < -1.0f) {
            mCurrentOffset.z = 1.0f;
        }
    }
}

__attribute__((weak)) void uMirage::draw(cDraw* p_draw) {
    DDON_STUB("uMirage::draw")
    /* stub */
}

__attribute__((weak)) void uMirage::drawHeat(cDraw* p_draw, nDraw::PASS_TYPE type, u32 priority) {
    DDON_STUB("uMirage::drawHeat")
    /* stub */
}

void uMirage::drawSectioning(cDraw* p_draw, nDraw::PASS_TYPE type, u32 priority) {
    if (mpRefractionMap == nullptr || mpRefractionDepthMap == nullptr || mpSectioningDepthMap == nullptr) {
        return;
    }
    MtRect vp = p_draw->getViewport();
    MtSize sz = p_draw->getRenderTargetSize();
    vp.l = static_cast<s32>(static_cast<f32>(vp.l * mpRefractionMap->getWidth()) / sz.w);
    vp.t = static_cast<s32>(static_cast<f32>(vp.t * mpRefractionMap->getHeight()) / sz.h);
    vp.r = static_cast<s32>(static_cast<f32>(vp.r * mpRefractionMap->getWidth()) / sz.w);
    vp.b = static_cast<s32>(static_cast<f32>(vp.b * mpRefractionMap->getHeight()) / sz.h);
    p_draw->setDrawPass(type, false);
    p_draw->setDrawPriority(priority);
    p_draw->beginBranch(nDraw::MODE_REFRACTION, "Mirage Section");
    p_draw->setDrawPass(nDraw::PASS_BEGIN, false);
    p_draw->setDrawPriority(1);
    sScene::getInstance()->setFogState(p_draw, 1);
    p_draw->setRenderTarget(mpSectioningDepthMap->getRenderTargetView(0), mpRefractionDepthMap->mpDSView[0], 0, 0);
    p_draw->clear(63, MtColorF(1.0f, 0.0f, 0.0f, 1.0f), 1.0f, 0);
    p_draw->setViewport(vp);
    p_draw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    p_draw->setBlendState(389, MtColor::White);
    p_draw->setRasterizerState(449);
    p_draw->setDepthStencilState(444, 0);
    p_draw->setInputLayout(0x02aa4063, 0);
    p_draw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    p_draw->setTechnique(0xa401cb45, 1, 0);
    p_draw->beginDraw();
    MirageVertex* vertices = static_cast<MirageVertex*>(p_draw->drawUP(4, sizeof(MirageVertex)));
    if (vertices != nullptr) {
        vertices[0].position = MtFloat3(-1.0f, 1.0f, mNear);
        vertices[0].texcoord0 = MtFloat2::Zero;
        vertices[1].position = MtFloat3(-1.0f, -1.0f, mNear);
        vertices[1].texcoord0 = MtFloat2::Zero;
        vertices[2].position = MtFloat3(1.0f, 1.0f, mNear);
        vertices[2].texcoord0 = MtFloat2::Zero;
        vertices[3].position = MtFloat3(1.0f, -1.0f, mNear);
        vertices[3].texcoord0 = MtFloat2::Zero;
    }
    p_draw->endDraw();
    p_draw->setRenderTarget(mpRefractionMap->getRenderTargetView(0), mpRefractionDepthMap->mpDSView[0], 0, 0);
    p_draw->clear(63, MtColorF::One, 1.0f, 0);
    p_draw->setViewport(vp);
    p_draw->setFunction(0xce45a5e2, 0x9df);
    p_draw->setTexture(0x797843ce, mpSectioningDepthMap);
    sUnit::getInstance()->draw(p_draw);
    p_draw->setDrawPass(nDraw::PASS_FILTER, false);
    p_draw->setDrawPriority(1);
    if (mType == BLURRED) {
        drawBlur(p_draw, mpRefractionMap);
    }
    p_draw->endBranch();
}

MtUI* uMirage::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uMirage::createProperty(MtPropertyList& prop_list) {
    this->cUnit::createProperty(prop_list);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mMinAltitude", &mMinAltitude, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mMinThresholdAltitude", &mMinThresholdAltitude, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mMaxThresholdAltitude", &mMaxThresholdAltitude, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mMaxAltitude", &mMaxAltitude, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNear", &mNear, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFar", &mFar, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mRefraction", &mRefraction, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mQuality", reinterpret_cast<MT_MFUNC>(&::uMirage::getQuality), reinterpret_cast<MT_MFUNC>(&::uMirage::setQuality), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    prop_list << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mType", reinterpret_cast<MT_MFUNC>(&::uMirage::getType), reinterpret_cast<MT_MFUNC>(&::uMirage::setType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    prop_list << MtProperty(static_cast<MtObject*>(this), "mBlurDispersion", &mBlurDispersion, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mRefractConst", &mRefractConst, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mHeatHeight", &mHeatHeight, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpHeatModel", "resource", reinterpret_cast<MT_MFUNC>(&::uMirage::getHeatModel), reinterpret_cast<MT_MFUNC>(&::uMirage::setHeatModel), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    prop_list << MtProperty(static_cast<MtObject*>(this), "mHeatModelScl", &mHeatModelScl, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mHeatModelRot", &mHeatModelRot, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mHeatModelPos", &mHeatModelPos, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNoise", &mNoise, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpNoiseTexture", "resource", static_cast<void*>(&mpNoiseTexture), 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNoiseOffset", &mNoiseOffset, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNoiseDir", &mNoiseDir, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNoiseSpeed", &mNoiseSpeed, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNoiseScale", &mNoiseScale, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mBias", &mBias, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDepthBlend", &mDepthBlend, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDepth", &mDepth, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpRefractionMap", reinterpret_cast<MtObject* *>(&mpRefractionMap), 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mpHeatDepth", reinterpret_cast<MtObject* *>(&mpHeatDepth), 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mCurrentOffset", &mCurrentOffset, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDebug", &mDebug, 2u, 0u);
}

static auto ddon_emit_0x01b631e0 __attribute__((used)) = &uMirage::getQuality;

void uMirage::setQuality(u32 qual) {
    if (static_cast<unsigned int>(mQuality) != qual) {
        u32 type = mType;
        mQuality = static_cast<eRefractionMapQuality>(qual);
        if (type != 0) {
            mType = NONE;
            if (mpRefractionMap != nullptr) {
                mpRefractionMap->release();
                mpRefractionMap = nullptr;
            }
            if (mpRefractionDepthMap != nullptr) {
                mpRefractionDepthMap->release();
                mpRefractionDepthMap = nullptr;
            }
            if (mpSectioningDepthMap != nullptr) {
                mpSectioningDepthMap->release();
                mpSectioningDepthMap = nullptr;
            }
            if (mpBlurTemp != nullptr) {
                mpBlurTemp->release();
                mpBlurTemp = nullptr;
            }
            if (mpHeatDepth != nullptr) {
                mpHeatDepth->release();
                mpHeatDepth = nullptr;
            }
        }
        setType(type);
    }
}

static auto ddon_emit_0x01b631f0 __attribute__((used)) = &uMirage::getType;

__attribute__((weak)) void uMirage::setType(u32 type) {
    DDON_STUB("uMirage::setType")
    /* stub */
}

static auto ddon_emit_0x01b63200 __attribute__((used)) = &uMirage::getHeatModel;

void uMirage::setHeatModel(rModel* p_model) {
    if (mpHeatModel != nullptr) {
        mpHeatModel->release();
        mpHeatModel = nullptr;
    }
    mpHeatModel = p_model;
    if (p_model == nullptr) {
        return;
    }
    p_model->addRef();
}

__attribute__((weak)) void uMirage::drawBlur(cDraw* p_draw, nDraw::Texture* p_tex) {
    DDON_STUB("uMirage::drawBlur")
    /* stub */
}

const MtDTI& uMirage::getDTI() const {
    return uMirage::DTI;
}

