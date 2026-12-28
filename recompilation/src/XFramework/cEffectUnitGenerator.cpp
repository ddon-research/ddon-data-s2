// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cEffectUnitGenerator.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "rEffectList.h"
#include "sUnit.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEffectUnitGenerator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEffectUnitGenerator::MyDTI cEffectUnitGenerator::DTI("cEffectUnitGenerator", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cEffectUnitGenerator::MyDTI::newInstance() const {
    return new (16u) cEffectUnitGenerator;
}

void* cEffectUnitGenerator::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cEffectUnitGenerator::DTI)->memAlloc(sz, align, cEffectUnitGenerator::DTI.mID);
}

cEffectUnitGenerator::cEffectUnitGenerator() {
}

cEffectUnitGenerator::~cEffectUnitGenerator() {
}

bool cEffectUnitGenerator::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    mpOwner = pOwner;
    rEffectList* pEffectList = pOwner->getEffectList();
    mManagerNo = ManagerNo;
    mListNo = ListNo;
    mJointIndex = 0;
    mpResourceInfo = pEffectList->getUnitResourceInfo();
    if (mpResourceInfo == nullptr) {
        return false;
    }
    if (!mpResourceInfo->checkCreate()) {
        return false;
    }
    mpGeneratorParam = pEffectList->getUnitGeneratorParam();
    mpMoveParam = pEffectList->getUnitMoveParam();
    mGeneratorType = pEffectList->getUnitGeneratorType();
    mParticleType = rEffectList::PARTICLE_TYPE_NUM;
    mLifeType = rEffectList::LIFE_TYPE_NUM;
    mMoveType = mWorkMoveType = pEffectList->getUnitMoveType();
    mParticleSize = sizeof(cParticle);
    mParticleMoveSize = getParticleMoveSize(mMoveType);
    return true;
}

void cEffectUnitGenerator::finish(bool Mode) {
    cParticleManager::finish(Mode);
    const u32 t0 = mGeneratorOptionFlag;
    if ((t0 & 1) != 0 && Mode) {
        mStatus |= 0x20000000;
    }
    if ((t0 & 2) != 0 && !Mode) {
        mRno = 6;
    } else {
        mStatus |= 0x80000000;
        mRno = 5;
    }
}

bool cEffectUnitGenerator::move() {
    updateDataIndex();
    updateWorldMatrix();
    u32 setNum;
    if (mGeneratorType == rEffectList::GENERATOR_TYPE_LOOP) {
        setNum = updateLoopGenerator();
    } else {
        setNum = updateSingleGenerator();
    }
    if (mpPath != nullptr) {
        movePath(false);
    }
    if (setNum != 0) {
        if (mpOwner->isCreateChildUnit()) {
            f32 setRateCoef = 1.0f / setNum;
            for (u32 setCtr = 0; setCtr < setNum; setCtr++) {
                uEffect* pEffect = mpOwner->openEffect();
                if (pEffect == nullptr) {
                    continue;
                }
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(mpOwner->getMoveLine())), pEffect, mpOwner);
                pEffect->setRandCtr(mStartRandCtr + mSetParticleTotal);
                pEffect->setDeltaTimeCoef(mpOwner->getDeltaTimeCoef());
                pEffect->setScale(mpOwner->getScale());
                pEffect->setParticleScale(mpOwner->getParticleScale());
                pEffect->setParticle3DScale(mpOwner->getParticle3DScale());
                pEffect->setLoopFrame(mpOwner->getLoopNum() - mpOwner->getLoopCtr() - 1 + mpOwner->getChildLoopFrame());
                pEffect->setLifeFrame(mpOwner->getChildLifeFrame());
                pEffect->setWaitFrame(mpOwner->getChildWaitFrame());
                pEffect->setParticleVolume(mpOwner->getParticleVolume());
                pEffect->setFilterVolume(mpOwner->getFilterVolume());
                pEffect->setLifeFrameVolume(mpOwner->getLifeFrameVolume());
                pEffect->setTextureOmitMode((mpOwner->getStatus() & uBaseEffect::STATUS_TEX_OMIT) != 0);
                if (mpOwner->getParent() != nullptr && (mpResourceInfo->getRangeStrip() != nullptr || mpResourceInfo->getPathStrip() != nullptr)) {
                                    if (mAxisType == 6) {
                    pEffect->setAxisType(6);
                        pEffect->setQuatParentOfs(mpJoint->getQuat(), mpOwner->getParent(), mpJoint->getParentNo(), mpJoint->getOfs(), mpJoint->getOrder());
                    } else {
                        pEffect->setDirParentOfs(mpOwner->getDir(), mpOwner->getParent(), mpJoint->getParentNo(), mpJoint->getOfs(), mpJoint->getOrder(), mAxisType);
                    }
                } else {
                                    if (mAxisType == 6) {
                    pEffect->setAxisType(6);
                    pEffect->setQuatPos(mpJoint->getQuat(), mpOwner->getPos(), mpJoint->getOrder());
                    } else {
                        pEffect->setDirPos(mpOwner->getDir(), mpOwner->getPos(), mpJoint->getOrder(), mAxisType);
                    }
                }
                pEffect->setResourceParam(mpOwner->getEffectList(), mpOwner->getGroupFlag(), mpOwner->getMaterialFlag(), mpOwner, mEachFrameMode ? mStartRandCtr + mSetFrameTotal : mStartRandCtr + mSetParticleTotal, setRateCoef * setCtr);
                pEffect->setDrawMode(pEffect->getDrawMode() | mDrawMode);
                pEffect->setDrawView(mpOwner->getDrawView());
                pEffect->setKillNo(mpOwner->getKillNo());
                pEffect->setChildUnitLevel(mpOwner);
                mSetParticleTotal++;
            }
            mSetFrameTotal++;
        }
    } else if (mpOwner->getChildUnitMoveNum() == 0) {
        if ((mStatus & (MAN_STATUS_FINISH | MAN_STATUS_PARTICLE_MOVE)) == (MAN_STATUS_FINISH | MAN_STATUS_PARTICLE_MOVE)) {
            stopRequest();
            return false;
        }
    }
    return true;
}

void cEffectUnitGenerator::initChildUnitParticle(cParticle* pParticle, cParticleMoveCommon* pParticleMove, f32 SetRate, uEffect* pChild) {
    cParticleGenerator::ParticleParam param(SetRate, pChild);
    if (!initParticlePos(pParticle, pParticleMove, param)) {
        pParticle->addFlag(1);
    }
    initParticleMove(pParticle, pParticleMove, param);
}

void cEffectUnitGenerator::moveChildUnitParticle(cParticle* pParticle, cParticleMoveCommon* pParticleMove) {
    if (moveParticleMove(pParticle, pParticleMove, false)) {
        return;
    }
    pParticle->mFlag = pParticle->mFlag | 1u;
}

const MtDTI& cEffectUnitGenerator::getDTI() const {
    return cEffectUnitGenerator::DTI;
}

bool cEffectUnitGenerator::setParticleBuff(u8* pBuff) {
    return true;
}

u32 cEffectUnitGenerator::getParticleNum() const {
    return 0;
}

