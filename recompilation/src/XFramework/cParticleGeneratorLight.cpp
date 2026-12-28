// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorLight.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "nEffect.h"
#include "rEffectList.h"
#include "sEffect.h"
#include "sUnit.h"
#include "uEffect.h"
#include "uEffectLight.h"
#include "uLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

inline cParticleGeneratorLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorLight::MyDTI cParticleGeneratorLight::DTI("cParticleGeneratorLight", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorLight::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorLight;
}

void* cParticleGeneratorLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorLight::DTI)->memAlloc(sz, align, cParticleGeneratorLight::DTI.mID);
}

cParticleGeneratorLight::cParticleGeneratorLight() {
}

cParticleGeneratorLight::~cParticleGeneratorLight() {
}

bool cParticleGeneratorLight::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (!cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return false;
    }
    u32 size = static_cast<const rEffectList::EFL_PARTICLE_LIGHT*>(mpParticleParam)->LightType == 1 ? 112 : 0;
    return constructParticleMapping(208, size);
}

void cParticleGeneratorLight::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_LIGHT* pLightParam = static_cast<rEffectList::EFL_PARTICLE_LIGHT*>(mpParticleParam);
    if (pLightParam->LightType == rEffectList::LIGHT_TYPE_SPOT) {
        rEffectList::EFL_PARTICLE_SPOT_LIGHT* pSpotLightParam = static_cast<rEffectList::EFL_PARTICLE_SPOT_LIGHT*>(pLightParam);
        mParticleRotOrder = pSpotLightParam->RotOrder;
        mParticleRotAxisType = pSpotLightParam->RotAxisType;
        mParticleDirAxisType = pSpotLightParam->DirAxisType;
        if (mParticleDirAxisType != 6) {
            mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
        }
    }
    mDrawType = DRAW_TYPE_LIGHT;
    initColor(pLightParam->ColorFlag, pLightParam->Color);
}

void cParticleGeneratorLight::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorLight::updateConst() {
    cParticleGenerator::updateConst();
    if (static_cast<rEffectList::EFL_PARTICLE_LIGHT*>(mpParticleParam)->LightType == rEffectList::LIGHT_TYPE_SPOT) {
        for (cLightParticle* pLight = static_cast<cLightParticle*>(mpMoveTopParticle); pLight != nullptr; pLight = static_cast<cLightParticle*>(pLight->getNext())) {
            static_cast<cParticleSpotLight*>(const_cast<void*>(pLight->calcOffset(mParticleSize)))->initDir(getParticleMoveCommon(pLight)->mCurDir.normalize());
        }
    }
}

__attribute__((weak)) void cParticleGeneratorLight::update() {
    DDON_STUB("cParticleGeneratorLight::update")
    /* stub */
}

uLight* cParticleGeneratorLight::getSynchroLight(cLightParticle* pLight) {
    if (pLight->updateSynchroEnable()) {
        return static_cast<uLight*>(pLight->getSynchroUnit());
    }
    uLight* pSynchroLight;
    if (pLight->getLightType() == rEffectList::LIGHT_TYPE_SPOT) {
        pSynchroLight = new (16u) uSynchroSpotLight(mpOwner);
    } else {
        pSynchroLight = new (16u) uSynchroPointLight(mpOwner);
        if (pSynchroLight != nullptr) {
            static_cast<uSynchroPointLight*>(pSynchroLight)->setIsRevisionEffectColor(mpOwner->isEffectSt());
        }
    }
    if (pSynchroLight != nullptr) {
        if ((mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) != 0) {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectLightEventMoveLine(), pSynchroLight, mpOwner);
        } else {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectLightMoveLine(), pSynchroLight, mpOwner);
        }
        pSynchroLight->setShadowAtten(static_cast<rEffectList::EFL_PARTICLE_LIGHT*>(mpParticleParam)->LightMask);
        pLight->setSynchroUnit(pSynchroLight);
    }
    return pSynchroLight;
}

void cParticleGeneratorLight::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
}

bool cParticleGeneratorLight::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_LIGHT* pLightParam = static_cast<rEffectList::EFL_PARTICLE_LIGHT*>(mpParticleParam);
    cLightParticle* pLight = static_cast<cLightParticle*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    pLight->initLight(pLightParam);
    initParticleIntensity(pParticle);
    pIndex = pLightParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pLight->initSrcColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pLight->initSrcColor(color);
    pLight->initColor(calcLifeColor(color, Param.mLifeRate));
    f32 scale = initParticleScale(pParticle, 0.0f);
    f32 attStart = pLightParam->AttenuateStart.calcRange(getParticleRandF());
    f32 attEnd = pLightParam->AttenuateEnd.calcRange(getParticleRandF());
    f32 attStartAdd = pLightParam->AttenuateStartAdd.calcRange(getParticleRandF());
    f32 attEndAdd = pLightParam->AttenuateEndAdd.calcRange(getParticleRandF());
    pLight->initAttenuate(attStart, attStartAdd, attEnd, attEndAdd, scale * mParticleScale);
    if (attStartAdd != 0.0f || attEndAdd != 0.0f) {
        pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_ATT_DIST);
    }
    if (pLight->getLightType() == rEffectList::LIGHT_TYPE_SPOT) {
        rEffectList::EFL_PARTICLE_SPOT_LIGHT* pSpotLightParam = static_cast<rEffectList::EFL_PARTICLE_SPOT_LIGHT*>(pLightParam);
        cParticleSpotLight* pSpotLight = static_cast<cParticleSpotLight*>(const_cast<void*>(pParticle->calcOffset(mParticleSize)));
        MtVector3 rot, rotAdd;
        initParticleRot(pParticle, rot, rotAdd, pSpotLightParam->Rot, pSpotLightParam->RotAdd, pSpotLightParam->KeyframeRotParamOffset);
        pSpotLight->initRot(rot, rotAdd);
        pSpotLight->initDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
        f32 attCone = pSpotLightParam->AttenuateCone.calcRange(getParticleRandF());
        f32 attSpread = pSpotLightParam->AttenuateSpread.calcRange(getParticleRandF());
        f32 attConeAdd = pSpotLightParam->AttenuateConeAdd.calcRange(getParticleRandF());
        f32 attSpreadAdd = pSpotLightParam->AttenuateSpreadAdd.calcRange(getParticleRandF());
        pSpotLight->initAttenuate(attCone, attConeAdd, attSpread, attSpreadAdd);
        if (attConeAdd != 0.0f || attSpreadAdd != 0.0f) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_CALC_ATT_DIST_SPOT);
        }
    }
    return pParticle->isEnable();
}

bool cParticleGeneratorLight::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch2();
        if (moveParticleLight(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    return true;
}

bool cParticleGeneratorLight::moveParticleLight(cParticle* pParticle) {
    cLightParticle* pLight = static_cast<cLightParticle*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_LIGHT*>(mpParticleParam)->getKeyframeColorParam();
        pLight->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pLight->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pLight->setCurColor(calcLifeColor(pLight->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pLight->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_ATT_DIST) != 0) {
        if (!pLight->updateSrcAttenuate()) {
            return false;
        }
    }
    pLight->updateCurAttenuate(pParticle->getCurScale() * mParticleScale);
    if (pLight->getLightType() == rEffectList::LIGHT_TYPE_SPOT) {
        cParticleSpotLight* pSpotLight = static_cast<cParticleSpotLight*>(const_cast<void*>(pParticle->calcOffset(mParticleSize)));
        u32 curDataIndex = pParticle->getCurDataIndex();
        u32 oldDataIndex = pParticle->getOldDataIndex();
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
            MtVector3 curRot = pSpotLight->getRot(curDataIndex);
            MtVector3 rotAdd = pSpotLight->getRotAdd();
            moveParticleRot(pParticle, curRot, pSpotLight->getRot(oldDataIndex), rotAdd, static_cast<rEffectList::EFL_PARTICLE_SPOT_LIGHT*>(mpParticleParam)->KeyframeRotParamOffset, 1.0f);
            pSpotLight->setRot(curRot, curDataIndex);
            pSpotLight->setRotAdd(rotAdd);
        }
        pSpotLight->setDir(getParticleMoveCommon(pParticle)->mCurDir.normalize(), curDataIndex);
        if (isConstUpdate()) {
            pSpotLight->setDir(pSpotLight->getDir(curDataIndex), oldDataIndex);
        }
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_ATT_DIST_SPOT) != 0) {
            pSpotLight->updateAttenuate(curDataIndex);
        }
    }
    return true;
}

const MtDTI& cParticleGeneratorLight::getDTI() const {
    return cParticleGeneratorLight::DTI;
}

