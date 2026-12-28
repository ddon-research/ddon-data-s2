// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorForce.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cUnit.h"
#include "rEffectList.h"
#include "rGrassWind.h"
#include "sEffect.h"
#include "sUnit.h"
#include "uEffect.h"
#include "uGrassEffect.h"
#include "uGrassWind.h"
#include "uSynchroEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cParticleGeneratorForce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorForce::MyDTI cParticleGeneratorForce::DTI("cParticleGeneratorForce", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorForce::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorForce;
}

void* cParticleGeneratorForce::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorForce::DTI)->memAlloc(sz, align, cParticleGeneratorForce::DTI.mID);
}

cParticleGeneratorForce::cParticleGeneratorForce() {
}

cParticleGeneratorForce::~cParticleGeneratorForce() {
}

bool cParticleGeneratorForce::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        rEffectList::EFL_PARTICLE_FORCE* pForceParam = static_cast<rEffectList::EFL_PARTICLE_FORCE*>(mpParticleParam);
        if (pForceParam->GrassWindType == 2) {
            return constructParticleMapping(144u, pForceParam->DelayOfsNum * 48u);
        } else {
            if (pForceParam->GrassWindType == 1) {
                return constructParticleMapping(144u, 80u);
            } else {
                return constructParticleMapping(144u, 0u);
            }
        }
    } else {
        return false;
    }
}

void cParticleGeneratorForce::initParam() {
    cParticleGenerator::initParam();
    if (static_cast<rEffectList::EFL_PARTICLE_FORCE_COMMON*>(mpParticleParam)->GrassWindType == rEffectList::GRASS_WIND_TYPE_DIR) {
        rEffectList::EFL_PARTICLE_DIR_FORCE* pDirForceParam = static_cast<rEffectList::EFL_PARTICLE_DIR_FORCE*>(mpParticleParam);
        mParticleRotOrder = pDirForceParam->RotOrder;
        mParticleRotAxisType = pDirForceParam->RotAxisType;
        mParticleDirAxisType = pDirForceParam->DirAxisType;
        if (mParticleDirAxisType != 6) {
            mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
        }
    }
    mDrawType = DRAW_TYPE_NONE;
}

void cParticleGeneratorForce::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorForce::updateConst() {
    cParticleGenerator::updateConst();
    if (static_cast<rEffectList::EFL_PARTICLE_FORCE_COMMON*>(mpParticleParam)->GrassWindType == rEffectList::GRASS_WIND_TYPE_DIR) {
        for (cForceParticle* pForce = static_cast<cForceParticle*>(mpMoveTopParticle); pForce != nullptr; pForce = static_cast<cForceParticle*>(pForce->getNext())) {
            static_cast<cParticleDirForce*>(const_cast<void*>(pForce->calcOffset(mParticleSize)))->initDir(getParticleMoveCommon(pForce)->mCurDir.normalize());
        }
    }
}

void cParticleGeneratorForce::update() {
    f32 inpRate = mTimeInterpolationRate;
    cForceParticle* pForce = static_cast<cForceParticle*>(mpMoveTopParticle);
    while (pForce != nullptr) {
        pForce->prefetch1();
        if (pForce->updateSynchroEnable()) {
            switch (pForce->getGrassWindType()) {
            case rEffectList::GRASS_WIND_TYPE_POINT: {
                uSynchroGrassWindPoint* pSynchroGrassWindPoint = static_cast<uSynchroGrassWindPoint*>(pForce->getSynchroUnit());
                pSynchroGrassWindPoint->setPoint(pForce->interpolatePos(inpRate));
                pSynchroGrassWindPoint->setGroup(pForce->getGrassWindGroup());
                break;
            }
            case rEffectList::GRASS_WIND_TYPE_DIR: {
                uSynchroGrassWindDirection* pSynchroGrassWindDirection = static_cast<uSynchroGrassWindDirection*>(pForce->getSynchroUnit());
                cParticleDirForce* pDirForce = reinterpret_cast<cParticleDirForce*>(getParticlePosBuff(pForce));
                u32 curDataIndex = pForce->getCurDataIndex();
                MtMatrix wmat = calcParticleMatrix(pForce->getFlag(), pDirForce->interpolateRot(curDataIndex, inpRate), pDirForce->interpolateDir(curDataIndex, inpRate), pForce->interpolateScale(inpRate));
                MtVector3 axis;
                switch (mParticleRotAxisType) {
                case 0:
                    axis = MtVector3::AxisX;
                    break;
                case 1:
                    axis = MtVector3(-1.0f, 0.0f, 0.0f);
                    break;
                case 2:
                    axis = MtVector3::AxisY;
                    break;
                case 3:
                    axis = MtVector3(0.0f, -1.0f, 0.0f);
                    break;
                case 4:
                case 6:
                    axis = MtVector3::AxisZ;
                    break;
                case 5:
                    axis = MtVector3(0.0f, 0.0f, -1.0f);
                    break;
                default:
                    axis = MtVector3::Zero;
                    break;
                }
                pSynchroGrassWindDirection->setDirection(axis.transformNormal(wmat));
                pSynchroGrassWindDirection->setGroup(pForce->getGrassWindGroup());
                break;
            }
            case rEffectList::GRASS_WIND_TYPE_LINE: {
                uSynchroGrassWindLine* pSynchroGrassWindLine = static_cast<uSynchroGrassWindLine*>(pForce->getSynchroUnit());
                u32 ofsNum = pForce->getGrassDelayOfsNum();
                u32 ofsMax = ofsNum - 1;
                MtVector3* pOldOfsArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pForce));
                MtVector3* pCurOfsArray = pOldOfsArray;
                if (pForce->getCurDataIndex() != 0) {
                    pCurOfsArray += ofsNum;
                } else {
                    pOldOfsArray += ofsNum;
                }
                const MtVector3 oldPos = pForce->getOldPos();
                const MtVector3 curPos = pForce->getCurPos();
                pSynchroGrassWindLine->setHeadPoint(MtVector3::lerp(oldPos + pOldOfsArray[0], curPos + pCurOfsArray[0], inpRate));
                pSynchroGrassWindLine->setTailPoint(MtVector3::lerp(oldPos + pOldOfsArray[ofsMax], curPos + pCurOfsArray[ofsMax], inpRate));
                pSynchroGrassWindLine->setGroup(pForce->getGrassWindGroup());
                break;
            }
            }
        }
        pForce = static_cast<cForceParticle*>(pForce->getNext());
    }
}

bool cParticleGeneratorForce::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_FORCE* pForceParam = static_cast<rEffectList::EFL_PARTICLE_FORCE*>(mpParticleParam);
    cForceParticle* pForce = static_cast<cForceParticle*>(pParticle);
    pForce->initForce(pForceParam);
    cUnit* pSynchroUnit = nullptr;
    switch (pForce->getGrassWindType()) {
    case rEffectList::GRASS_WIND_TYPE_POINT:
        pSynchroUnit = new (16u) uSynchroGrassWindPoint(mpOwner);
        break;
    case rEffectList::GRASS_WIND_TYPE_DIR:
        pSynchroUnit = new (16u) uSynchroGrassWindDirection(mpOwner);
        break;
    case rEffectList::GRASS_WIND_TYPE_LINE:
        pSynchroUnit = new (16u) uSynchroGrassWindLine(mpOwner);
        break;
    }
    if (pSynchroUnit == nullptr) {
        return false;
    }
    uGrassWind* pGrassWind = static_cast<uGrassWind*>(pSynchroUnit);
    if ((mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) != 0) {
        sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectForceEventMoveLine(), pSynchroUnit, mpOwner);
    } else {
        sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectForceMoveLine(), pSynchroUnit, mpOwner);
    }
    pGrassWind->setResource(static_cast<rGrassWind*>(mpResourceInfo->getForce()));
    pParticle->setSynchroUnit(pSynchroUnit);
    switch (pForce->getGrassWindType()) {
    case rEffectList::GRASS_WIND_TYPE_DIR: {
        rEffectList::EFL_PARTICLE_DIR_FORCE* pDirForceParam = static_cast<rEffectList::EFL_PARTICLE_DIR_FORCE*>(static_cast<rEffectList::EFL_PARTICLE_FORCE_COMMON*>(pForceParam));
        cParticleDirForce* pDirForce = static_cast<cParticleDirForce*>(const_cast<void*>(pParticle->calcOffset(mParticleSize)));
        MtVector3 rot, rotAdd;
        initParticleRot(pParticle, rot, rotAdd, pDirForceParam->Rot, pDirForceParam->RotAdd, pDirForceParam->KeyframeRotParamOffset);
        pDirForce->initRot(rot, rotAdd);
        pDirForce->initDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
        break;
    }
    case rEffectList::GRASS_WIND_TYPE_LINE: {
        u32 ofsNum = pForce->getGrassDelayOfsNum();
        MtVector3* pOfsArray = static_cast<MtVector3*>(const_cast<void*>(pParticle->calcOffset(mParticleSize)));
        MtVector3* pPosArray = pOfsArray + ofsNum * 2;
        MtVector3 pos = pParticle->getCurPos();
        for (u32 ctr = 0; ctr < ofsNum; ctr++) {
            pOfsArray[ctr] = pOfsArray[ofsNum + ctr] = MtVector3::Zero;
            pPosArray[ctr] = pos;
        }
        break;
    }
    }
    return pParticle->isEnable();
}

bool cParticleGeneratorForce::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticleForce(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    return true;
}

bool cParticleGeneratorForce::moveParticleForce(cParticle* pParticle) {
    if (!pParticle->updateSynchroEnable()) {
        return false;
    }
    cForceParticle* pForce = static_cast<cForceParticle*>(pParticle);
    switch (pForce->getGrassWindType()) {
    case rEffectList::GRASS_WIND_TYPE_DIR: {
        cParticleDirForce* pDirForce = static_cast<cParticleDirForce*>(const_cast<void*>(pParticle->calcOffset(mParticleSize)));
        u32 curDataIndex = pParticle->getCurDataIndex();
        u32 oldDataIndex = pParticle->getOldDataIndex();
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
            MtVector3 curRot = pDirForce->getRot(curDataIndex);
            MtVector3 rotAdd = pDirForce->getRotAdd();
            moveParticleRot(pParticle, curRot, pDirForce->getRot(oldDataIndex), rotAdd, static_cast<rEffectList::EFL_PARTICLE_DIR_FORCE*>(mpParticleParam)->KeyframeRotParamOffset, 1.0f);
            pDirForce->setRot(curRot, curDataIndex);
            pDirForce->setRotAdd(rotAdd);
        }
        pDirForce->setDir(getParticleMoveCommon(pParticle)->mCurDir.normalize(), curDataIndex);
        if (isConstUpdate()) {
            pDirForce->setDir(pDirForce->getDir(curDataIndex), oldDataIndex);
        }
        break;
    }
    case rEffectList::GRASS_WIND_TYPE_LINE: {
        u32 ofsNum = pForce->getGrassDelayOfsNum();
        MtVector3* pOfsArray = static_cast<MtVector3*>(const_cast<void*>(pParticle->calcOffset(mParticleSize)));
        MtVector3* pPosArray = pOfsArray + ofsNum * 2;
        MtVector3 pos = pParticle->getCurPos();
        u32 ctr;
        for (ctr = ofsNum - 1; ctr > 0; ctr--) {
            pPosArray[ctr] = pPosArray[ctr - 1];
        }
        pPosArray[0] = pos;
        if (pParticle->getCurDataIndex() != 0) {
            pOfsArray += ofsNum;
        }
        for (ctr = 0; ctr < ofsNum; ctr++) {
            pOfsArray[ctr] = pPosArray[ctr] - pos;
        }
        break;
    }
    }
    return true;
}

const MtDTI& cParticleGeneratorForce::getDTI() const {
    return cParticleGeneratorForce::DTI;
}

