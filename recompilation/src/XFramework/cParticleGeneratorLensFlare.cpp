// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLensFlare.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sEffect.h"
#include "sPrimitive.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nEffect { MtVector3 getCameraPos(cDraw* pDraw); }
using f32 = float;
using s32 = int;
namespace nEffect { s32 calcCullingRate(const rEffectList::EFL_PARAM_CULLING& CullingParam, f32 CameraDist, const MtVector3& CameraDir, const MtVector3& ParticleDir, s32 Transparency); }
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus); }

inline cParticleGeneratorLensFlare::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLensFlare::MyDTI cParticleGeneratorLensFlare::DTI("cParticleGeneratorLensFlare", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLensFlare::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLensFlare;
}

void* cParticleGeneratorLensFlare::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLensFlare::DTI)->memAlloc(sz, align, cParticleGeneratorLensFlare::DTI.mID);
}

cParticleGeneratorLensFlare::cParticleGeneratorLensFlare() {
}

cParticleGeneratorLensFlare::~cParticleGeneratorLensFlare() {
}

bool cParticleGeneratorLensFlare::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpParticleParam) + 64)) != 0) {
            return constructParticleMapping(224u, static_cast<u32>((((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpParticleParam) + 64)) * 8) + 15) & 0xFF0));
        }
    }
    return false;
}

void cParticleGeneratorLensFlare::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_LENS_FLARE* pLensFlareParam = static_cast<rEffectList::EFL_PARTICLE_LENS_FLARE*>(mpParticleParam);
    mParticleRotOrder = pLensFlareParam->RotOrder;
    mParticleRotAxisType = pLensFlareParam->RotAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = DRAW_TYPE_LENS_FLARE;
}

void cParticleGeneratorLensFlare::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorLensFlare::draw(cDraw* pDraw, s32 Transparency, u8*) {
    rEffectList::EFL_PARTICLE_LENS_FLARE* pLensFlareParam = static_cast<rEffectList::EFL_PARTICLE_LENS_FLARE*>(mpParticleParam);
    rEffectList::EFL_PARAM_CULLING cullingParam;
    if (!setCullingParam(&cullingParam, &pLensFlareParam->CullingParam)) {
        return;
    }
    cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), mpOwner);
    s32 otDepth = setPrimEnv(pDraw, pPrim);
    u32 skipMask = getLODSkipMask(pDraw);
    setBaseMap(pPrim);
    rEffectList::EFL_PARAM_LENS_FLARE* pLensFlareIndexTop = pLensFlareParam->getLensFlareIndex();
    f32 screenAttenuateDist = static_cast<f32>(pLensFlareParam->ScreenAttenuateDist);
    f32 occlusionScale = pLensFlareParam->OcclusionScale;
    f32 intensityScaleDist = pLensFlareParam->IntensityScaleDist;
    f32 intensityScaleMin = pLensFlareParam->IntensityScaleMin;
    f32 intensityScaleMax = pLensFlareParam->IntensityScaleMax;
    u32 lensFlareNum = pLensFlareParam->LensFlareNum;
    rEffectAnim* pAnim = mpResourceInfo->mpAnim;
    f32 inpRate = mTimeInterpolationRate;
    s32 intInpRate = mIntTimeInterpolationRate;
    MtColor* pOldColor;
    MtColor* pCurColor;
    MtColor primColor;
    cLensFlare* pLensFlare = static_cast<cLensFlare*>(mpMoveTopParticle->skip(skipMask));
    cParticle* pNext;
    MtRect scrnRect = pDraw->getViewport();
    f32 scrnW = static_cast<f32>(scrnRect.w());
    f32 scrnH = static_cast<f32>(scrnRect.h());
    f32 scaleWH;
    const MtSize& resolution = sEffect::getInstance()->getDefaultScreenSize();
    if (resolution.wh == MtSize(scrnRect.w(), scrnRect.h()).wh) {
        scaleWH = 1.0f;
    } else {
        const f32 t0 = scrnW / static_cast<f32>(resolution.w);
        const f32 t1 = scrnH / static_cast<f32>(resolution.h);
        scaleWH = t1 < t0 ? t1 : t0;
    }
    const f32 scrnOfs = 0.0f;
    f32 viewScale = sEffect::getInstance()->getLensFlareScale(pDraw->getDrawView());
    MtVector3 camPos = ::nEffect::getCameraPos(pDraw);
    MtVector4 scrnPos;
    MtVector3 pos;
    MtVector3 camDir;
    f32 scrnX;
    f32 scrnY;
    f32 scrnDistX;
    f32 scrnDistY;
    f32 camDist;
    s32 alphaRate;
    while (pLensFlare != nullptr) {
        pNext = pLensFlare->prefetchNext2(skipMask);
        pos = pLensFlare->interpolatePos(inpRate);
        camDir = camPos - pos;
        camDist = camDir.length();
        if (!(camDist < 1.1920929e-07f)) {
            camDir = camDir * (1.0f / camDist);
        }
        scrnPos = pDraw->getSVPosition(pos);
        if (scrnPos.w >= 0.0f) {
            if (scrnPos.x < 0.0f) {
                scrnDistX = -scrnPos.x;
            } else if (scrnPos.x > scrnW) {
                scrnDistX = scrnPos.x - scrnW;
            } else {
                scrnDistX = 0.0f;
            }
            if (scrnPos.y < 0.0f) {
                scrnDistY = -scrnPos.y;
            } else if (scrnPos.y > scrnH) {
                scrnDistY = scrnPos.y - scrnH;
            } else {
                scrnDistY = 0.0f;
            }
            alphaRate = Transparency;
            if (scrnDistX > 0.0f || scrnDistY > 0.0f) {
                if (scrnDistX > 0.0f) {
                    if (scrnDistX < screenAttenuateDist) {
                        alphaRate = (alphaRate * static_cast<s32>((1.0f - scrnDistX / screenAttenuateDist) * 256.0f)) >> 8;
                    } else {
                        alphaRate = 0;
                    }
                }
                if (scrnDistY > 0.0f) {
                    if (scrnDistY < screenAttenuateDist) {
                        alphaRate = (alphaRate * static_cast<s32>((1.0f - scrnDistY / screenAttenuateDist) * 256.0f)) >> 8;
                    } else {
                        alphaRate = 0;
                    }
                }
            }
            if (alphaRate != 0) {
                alphaRate = ::nEffect::calcCullingRate(cullingParam, camDist, camDir, pLensFlare->interpolateDir(inpRate), alphaRate);
                if (alphaRate != 0) {
                    alphaRate = (alphaRate * pLensFlare->interpolateLifeRate(inpRate)) >> 8;
                    if (alphaRate != 0) {
                        MtColor* t0 = reinterpret_cast<MtColor*>(reinterpret_cast<u8*>(pLensFlare) + mParticleSize);
                        if (pLensFlare->getCurDataIndex() == 0) {
                            pCurColor = t0;
                            pOldColor = t0 + lensFlareNum;
                        } else {
                            pCurColor = t0 + lensFlareNum;
                            pOldColor = t0;
                        }
                        f32 scrnRevPosX = scrnW - scrnPos.x;
                        f32 scrnRevPosY = scrnH - scrnPos.y;
                        f32 scale = scaleWH * (viewScale * pLensFlare->interpolateScale(inpRate));
                        u32 intensity = pLensFlare->interpolateIntensity(intInpRate);
                        if ((cullingParam.CullingFlag & rEffectList::CULLING_FLAG_OCCLUSION) != 0) {
                            pPrim->setLensFlare(pos, cullingParam.OcclusionRadius, occlusionScale, intensityScaleDist, intensityScaleMin, intensityScaleMax);
                            for (u32 lctr = 0; lctr < lensFlareNum; lctr++) {
                                primColor = MtColor::lerp(pOldColor[lctr], pCurColor[lctr], intInpRate);
                                const s32 t1 = (primColor.a * alphaRate) >> 8;
                                primColor.a = t1;
                                if (static_cast<u8>(t1) != 0) {
                                    rEffectList::EFL_PARAM_LENS_FLARE* pLensFlareIndex = &pLensFlareIndexTop[lctr];
                                    rEffectAnim::SEQ_PAT* pSeqPat = pAnim->getSeqPat(pLensFlareIndex->SeqNo, pLensFlareIndex->PatNo);
                                    f32 placeRate = pLensFlareIndex->PlaceRate;
                                    scrnX = scrnPos.x * (1.0f - placeRate) + scrnRevPosX * placeRate;
                                    scrnY = scrnPos.y * (1.0f - placeRate) + scrnRevPosY * placeRate;
                                    nPrim::Material material = uBaseEffect::addPrimMaterialAttribute(pLensFlare->getMaterial(), pLensFlareIndex->AnimFlag);
                                    const u32 t2 = pLensFlareIndex->OcclusionFactor;
                                    pPrim->drawLensFlare(scrnX, scrnY, scrnOfs, pLensFlareIndex->getPatCenter(), nPrim::Rect(pSeqPat->Rect), primColor, scale * pLensFlareIndex->Scale, material, static_cast<s16>((camDist * pLensFlareIndex->AngleCoef + pLensFlareIndex->Angle) * 651.898621f), otDepth, intensity, t2);
                                }
                            }
                        } else {
                            for (u32 lctr = 0; lctr < lensFlareNum; lctr++) {
                                primColor = MtColor::lerp(pOldColor[lctr], pCurColor[lctr], intInpRate);
                                const s32 t1 = (primColor.a * alphaRate) >> 8;
                                primColor.a = t1;
                                if (static_cast<u8>(t1) != 0) {
                                    rEffectList::EFL_PARAM_LENS_FLARE* pLensFlareIndex = &pLensFlareIndexTop[lctr];
                                    rEffectAnim::SEQ_PAT* pSeqPat = pAnim->getSeqPat(pLensFlareIndex->SeqNo, pLensFlareIndex->PatNo);
                                    f32 placeRate = pLensFlareIndex->PlaceRate;
                                    scrnX = scrnPos.x * (1.0f - placeRate) + scrnRevPosX * placeRate;
                                    scrnY = scrnPos.y * (1.0f - placeRate) + scrnRevPosY * placeRate;
                                    nPrim::Material material = uBaseEffect::addPrimMaterialAttribute(pLensFlare->getMaterial(), pLensFlareIndex->AnimFlag);
                                    pPrim->draw2DSpriteEx(scrnX, scrnY, scrnOfs, pLensFlareIndex->getPatCenter(), nPrim::Rect(pSeqPat->Rect), primColor, scale * pLensFlareIndex->Scale, material, static_cast<s16>((camDist * pLensFlareIndex->AngleCoef + pLensFlareIndex->Angle) * 651.898621f), otDepth, intensity);
                                }
                            }
                        }
                    }
                }
            }
        }
        pLensFlare = static_cast<cLensFlare*>(pNext);
    }
}

bool cParticleGeneratorLensFlare::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_LENS_FLARE* pLensFlareParam = static_cast<rEffectList::EFL_PARTICLE_LENS_FLARE*>(mpParticleParam);
    cLensFlare* pLensFlare = static_cast<cLensFlare*>(pParticle);
    pParticle->initMaterial(pLensFlareParam->BlendState, 0, mPrimAttribute);
    initParticleIntensity(pParticle);
    pLensFlare->mLifeRate[0] = pLensFlare->mLifeRate[1] = Param.mLifeRate;
    nEffect::KEYFRAME_INDEX* pIndex = pLensFlareParam->getKeyframeRotParam();
    MtVector3 rot;
    if (pIndex != nullptr) {
        MtFloat3 keyframeRate(getParticleRandF(), getParticleRandF(), getParticleRandF());
        rot = ::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate, nullptr);
        if (!pIndex->InitOnlyFlag) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_ROT);
        }
        pLensFlare->initRotKeyframeRate(keyframeRate);
    } else {
        rot.x = pLensFlareParam->Rot[0].calcRange(getParticleRandF());
        rot.y = pLensFlareParam->Rot[1].calcRange(getParticleRandF());
        rot.z = pLensFlareParam->Rot[2].calcRange(getParticleRandF());
    }
    pLensFlare->initDir(uEffect::calcDir(rot, mParticleRotOrder, mParticleRotAxisType), getWorldMatrix());
    initParticleScale(pParticle, 0.0f);
    rEffectList::EFL_PARAM_LENS_FLARE* pLensFlareIndex = pLensFlareParam->getLensFlareIndex();
    MtColor* pColor = reinterpret_cast<MtColor*>(reinterpret_cast<u8*>(pParticle) + mParticleSize);
    u32 lensFlareNum = pLensFlareParam->LensFlareNum;
    for (u32 ctr = 0; ctr < lensFlareNum; ctr++) {
        pColor[ctr] = pLensFlareIndex[ctr].Color;
    }
    if (mColorCorrectType != 0) {
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, pColor, lensFlareNum, &intensity);
        pParticle->initIntIntensity(intensity);
    }
    for (u32 ctr = 0; ctr < lensFlareNum; ctr++) {
        pColor[lensFlareNum + ctr] = pColor[ctr];
    }
    return pParticle->isEnable();
}

bool cParticleGeneratorLensFlare::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle) {
        pParticle->prefetch2();
        if (moveParticleLensFlare(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        ++mParticleMoveNum;
    }
    if (mColorCorrectType != 0) {
        rEffectList::EFL_PARTICLE_LENS_FLARE* pLensFlareParam = static_cast<rEffectList::EFL_PARTICLE_LENS_FLARE*>(mpParticleParam);
        rEffectList::EFL_PARAM_LENS_FLARE* pLensFlareIndex = pLensFlareParam->getLensFlareIndex();
        u32 lensFlareNum = pLensFlareParam->LensFlareNum;
        cLensFlare* pLensFlare = static_cast<cLensFlare*>(mpMoveTopParticle);
        while (pLensFlare) {
            MtColor* pColor = reinterpret_cast<MtColor*>(reinterpret_cast<u8*>(pLensFlare) + mParticleSize);
            if (pLensFlare->getCurDataIndex() != 0) {
                pColor += lensFlareNum;
            }
            for (u32 ctr = 0; ctr < lensFlareNum; ++ctr) {
                pColor[ctr] = pLensFlareIndex[ctr].Color;
            }
            mpOwner->correctColorIntensity(this, pColor, lensFlareNum, pLensFlare->getCurIntIntensityPtr());
            pLensFlare = static_cast<cLensFlare*>(pLensFlare->getNext());
        }
    }
    return true;
}

bool cParticleGeneratorLensFlare::moveParticleLensFlare(cParticle* pParticle) {
    cLensFlare* pLensFlare = static_cast<cLensFlare*>(pParticle);
    moveParticleIntensity(pParticle);
    pLensFlare->setCurLifeRate(getParticleLifeCommon(pParticle)->mLifeRate);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_ROT) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_LENS_FLARE*>(mpParticleParam)->getKeyframeRotParam();
        MtVector3 rot = ::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pParticle), pLensFlare->getRotKeyframeRate(), nullptr);
        pLensFlare->setCurLocalDir(uEffect::calcDir(rot, mParticleRotOrder, mParticleRotAxisType));
    }
    pLensFlare->updateCurDir(getWorldMatrix());
    return true;
}

const MtDTI& cParticleGeneratorLensFlare::getDTI() const {
    return cParticleGeneratorLensFlare::DTI;
}

