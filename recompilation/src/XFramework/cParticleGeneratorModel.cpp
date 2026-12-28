// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "nDrawMaterial.h"
#include "nEffect.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "rModel.h"
#include "sEffect.h"
#include "sPrimitive.h"
#include "sUnit.h"
#include "uBaseModel.h"
#include "uEffect.h"
#include "uSynchroEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus); }

inline cParticleGeneratorModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorModel::MyDTI cParticleGeneratorModel::DTI("cParticleGeneratorModel", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorModel::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorModel;
}

void* cParticleGeneratorModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorModel::DTI)->memAlloc(sz, align, cParticleGeneratorModel::DTI.mID);
}

cParticleGeneratorModel::cParticleGeneratorModel() {
}

cParticleGeneratorModel::~cParticleGeneratorModel() {
}

bool cParticleGeneratorModel::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (!cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
    u32 size = 0;
    if (pModelParam->TexScrollParamOffset != 0) {
        size = 32;
        if (pModelParam->SubTexScrollNum != 0) {
            size += pModelParam->SubTexScrollNum * 32;
        }
    }
    return constructParticleMapping(320u, size);
}

void cParticleGeneratorModel::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
    mParticleRotOrder = pModelParam->RotOrder;
    mParticleDirAxisType = pModelParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    if (mSynchroUnitFlag) {
        mDrawType = DRAW_TYPE_NONE;
    } else {
        mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_MODEL : DRAW_TYPE_MODEL;
        if ((pModelParam->ShadowCastGroup & 1) != 0) {
            mDrawMode |= nDraw::MODE_SHADOW0_CAST;
        }
        if ((mParticleStatus & cParticle::PTCL_STATUS_SYMMETRY) != 0) {
            mPrimAttribute |= nPrim::Material::ATTR_SYMMETRY;
        }
    }
    mSubPosDistCoef = pModelParam->SubPosDistCoef;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
}

bool cParticleGeneratorModel::allocMemory() {
    if ((mSynchroUnitFlag & 1u) == 0) {
        rModel* pModel = mpResourceInfo->mpModel;
        u32 materialNum = pModel->mMaterialNum;
        if (materialNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                if (!(sEffect::mpInstance)->isValidMaterial(pModel->getMaterial(i0_3))) {
                    return false;
                } else {
                    if ((i0_3 + 1u) < materialNum) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return initParticleMoveParam(0u);
}

void cParticleGeneratorModel::applyWorldOffset(const MtVector3& Offset) {
    this->cParticleGenerator::applyWorldOffset(Offset);
    applyParticleWorldOffsetLoop(Offset);
}

void cParticleGeneratorModel::updateConst() {
    this->cParticleGenerator::updateConst();
    updateConstParticleMatrixLoop();
}

__attribute__((weak)) void cParticleGeneratorModel::update() {
    DDON_STUB("cParticleGeneratorModel::update")
    /* stub */
}

uSynchroModel* cParticleGeneratorModel::getSynchroModel(cModelParticle* pModel) {
    if (pModel->updateSynchroEnable()) {
        return static_cast<uSynchroModel*>(pModel->getSynchroUnit());
    }
    uSynchroModel* pSynchroModel = new (16u) uSynchroModel(mpOwner);
    if (pSynchroModel != nullptr) {
        if ((mpOwner->getStatus() & uBaseEffect::STATUS_EVENT) != 0) {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectModelEventMoveLine(), pSynchroModel, mpOwner);
        } else {
            sUnit::getInstance()->addBottom(sEffect::getInstance()->getEffectModelMoveLine(), pSynchroModel, mpOwner);
        }
        rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
        pSynchroModel->setModel(mpResourceInfo->getModel());
        pSynchroModel->setLightGroup(pModelParam->LightGroupFlag);
        pSynchroModel->setMaxLightNum(sPrimitive::getInstance()->getPrimModelLtNum());
        if ((mParticleStatus & cParticle::PTCL_STATUS_SYMMETRY) != 0) {
            pSynchroModel->setSymmetryFlag(true);
        }
        pModel->setSynchroUnit(pSynchroModel);
        pModel->enableStatus(cParticle::PTCL_STATUS_UPDATE_PARTS_NO | cParticle::PTCL_STATUS_UPDATE_MATERIAL);
        return pSynchroModel;
    }
    return nullptr;
}

void cParticleGeneratorModel::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 30) {
        drawParticleCullingModelLoop(pDraw, Transparency);
    } else {
        if (mDrawType == 5) {
            drawParticleModelLoop(pDraw, Transparency);
        }
    }
}

__attribute__((weak)) void cParticleGeneratorModel::drawParticleModelLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorModel::drawParticleModelLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorModel::drawParticleCullingModelLoop(cDraw* pDraw, s32 Transparency) {
    DDON_STUB("cParticleGeneratorModel::drawParticleCullingModelLoop")
    /* stub */
}

bool cParticleGeneratorModel::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    if (!cParticleGenerator::initParticle(pParticle, Param)) {
        return false;
    }
    rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
    cModelParticle* pModel = static_cast<cModelParticle*>(pParticle);
    nEffect::KEYFRAME_INDEX* pIndex;
    initParticleAnimParam(pModel);
    pParticle->initMaterial(pModelParam->BlendState, 0u, mPrimAttribute);
    pParticle->enableStatus(cParticle::PTCL_STATUS_UPDATE_PARTS_NO | cParticle::PTCL_STATUS_UPDATE_MATERIAL);
    pModel->initShadowCastGroup(pModelParam->ShadowCastGroup);
    pModel->setEnvMapPower(pModelParam->EnvMapPower);
    initParticleIntensity(pParticle);
    pIndex = pModelParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getParticleRandFix8();
        color = ::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pModel->initSrcColorKeyframeRate(keyframeRate);
    } else {
        color = calcSrcColor();
    }
    pModel->initSrcColor(color);
    pModel->initColor(calcLifeColor(color, Param.mLifeRate));
    initParticleScale(pParticle, 0.0f);
    MtVector3 modelScale;
    MtVector3 modelScaleAdd;
    initParticleModelScale(pParticle, modelScale, modelScaleAdd, pModelParam->ModelScale, pModelParam->ModelScaleAdd, pModelParam->KeyframeModelScaleParamOffset);
    pModel->initModelScale(modelScale, modelScaleAdd);
    if (pModelParam->ModelScaleAddCoefFlag) {
        pParticle->enableStatus(cParticle::PTCL_STATUS_CURVE_MODEL_SCALE_ADD);
    }
    initParticleRot(pModel, pModelParam->Rot, pModelParam->RotAdd, pModelParam->KeyframeRotParamOffset);
    pModel->initDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
    if (pModelParam->TexScrollParamOffset != 0) {
        initParticleModelTexScroll(pModel);
    } else {
        pModel->initTexScrollWorkOffset(0u);
        pModel->initSubTexScrollWorkOffset(0u, 0u, 0u);
    }
    if (mParticleCullingOffset != 0) {
        getParticleCulling(pParticle)->init(pModelParam->getCullingParam(), calcParticleMatrix(pParticle->getFlag(), pModel->getCurRot(), pModel->getCurDir(), pParticle->getCurScale()));
    }
    if (getColorCorrectType() != 0) {
        MtColor color = pModel->getCurColor();
        u32 intensity = pParticle->getCurIntIntensity();
        mpOwner->correctColorIntensity(this, &color, 1u, &intensity);
        pModel->initColor(color);
        pParticle->initIntIntensity(intensity);
    }
    setVolumeBlendRate(pParticle);
    return pParticle->isEnable();
}

void cParticleGeneratorModel::initParticleAnimParam(cModelParticle* pModel) {
    rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
    nEffect::KEYFRAME_INDEX* pIndex = pModelParam->getKeyframePatNoParam();
    rEffectList::EFL_PARAM_PAT_ANIM* pPatAnimParam = pModelParam->getPatAnimParam();
    cParticleAnimParam param;
    if (mpResourceInfo->getAnim() != nullptr && pPatAnimParam != nullptr) {
        u32 animFlag = pPatAnimParam->AnimFlag;
        f32 patNo;
        f32 patSpeed;
        f32 keyframeRate = 0.0f;
        if (pIndex != nullptr && (pModelParam->ModelPatAnimFlag & 0x10) != 0) {
            keyframeRate = getParticleRandF();
            if (pModelParam->KeyframePatSpeedParamFlag) {
                patNo = static_cast<f32>(pPatAnimParam->getPatNo(getParticleRand()));
                patSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), keyframeRate);
                if (patSpeed < 0.0f) {
                    patSpeed = 0.0f;
                }
                if (pIndex->InitOnlyFlag == 0) {
                    pModel->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_PAT_NO);
                    animFlag |= 1;
                }
            } else {
                patNo = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), keyframeRate);
                if (patNo < 0.0f) {
                    patNo = 0.0f;
                } else if (patNo > pPatAnimParam->PatNoMax) {
                    patNo = pPatAnimParam->PatNoMax;
                }
                if (pIndex->InitOnlyFlag == 0) {
                    pModel->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_PAT_NO);
                    animFlag |= 0x8001;
                }
                patSpeed = pPatAnimParam->PatSpeed;
            }
        } else {
            patNo = static_cast<f32>(pPatAnimParam->getPatNo(getParticleRand()));
            patSpeed = pPatAnimParam->PatSpeed;
        }
        param.mAnimFlag = animFlag;
        param.mSeqNo = pPatAnimParam->getSeqNo(getParticleRand());
        param.mPatNoRate = patNo;
        param.mPatSpeed = patSpeed;
        param.mKeyframeRate = keyframeRate;
    } else {
        param.mAnimFlag = 0;
        param.mSeqNo = 0;
        param.mPatNoRate = 0.0f;
        param.mPatSpeed = 0.0f;
        param.mKeyframeRate = 0.0f;
    }
    bool initAnimFlag = pModel->initAnim(mpResourceInfo->getAnim(), param, pModelParam->ModelPatAnimFlag);
    u32 animFlag = pModelParam->AnimFlag;
    if ((animFlag & 0x10) != 0) {
        animFlag |= (getParticleRand() & 1) << 2;
    }
    pModel->initModelAnimFlag(animFlag);
    f32 partsNo;
    f32 partsSpeed;
    if (pIndex != nullptr && (pModelParam->ModelPatAnimFlag & 0x10) == 0) {
        f32 keyframeRate = getParticleRandF();
        if (pModelParam->KeyframePatSpeedParamFlag) {
            partsNo = static_cast<f32>(pModelParam->getPartsNo(getParticleRand()));
            if (pIndex->InitOnlyFlag == 0) {
                partsSpeed = keyframeRate;
                pModel->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_PARTS_SPEED | cParticle::PTCL_STATUS_CALC_PARTS_NO | cParticle::PTCL_STATUS_INIT_PARTS_NO);
            } else if ((animFlag & 1) != 0) {
                partsSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), keyframeRate);
                pModel->enableStatus(cParticle::PTCL_STATUS_CALC_PARTS_NO | cParticle::PTCL_STATUS_INIT_PARTS_NO);
            } else {
                partsSpeed = 0.0f;
            }
        } else {
            partsNo = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), keyframeRate);
            if (partsNo < 0.0f) {
                partsNo = 0.0f;
            } else if (partsNo > pModelParam->PartsNoMax) {
                partsNo = pModelParam->PartsNoMax;
            }
            if (pIndex->InitOnlyFlag == 0) {
                partsSpeed = keyframeRate;
                pModel->enableStatus(cParticle::PTCL_STATUS_KEYFRAME_PARTS_NO);
            } else if ((animFlag & 1) != 0) {
                partsSpeed = pModelParam->AnimSpeed;
                pModel->enableStatus(cParticle::PTCL_STATUS_CALC_PARTS_NO | cParticle::PTCL_STATUS_INIT_PARTS_NO);
            } else {
                partsSpeed = 0.0f;
            }
        }
    } else {
        partsNo = static_cast<f32>(pModelParam->getPartsNo(getParticleRand()));
        if ((animFlag & 1) != 0) {
            partsSpeed = pModelParam->AnimSpeed;
            pModel->enableStatus(cParticle::PTCL_STATUS_CALC_PARTS_NO | cParticle::PTCL_STATUS_INIT_PARTS_NO);
        } else {
            partsSpeed = 0.0f;
        }
    }
    pModel->initPartsNo(partsNo, partsSpeed, mpResourceInfo->getModel()->getPrimitiveIndexFromParts(static_cast<u32>(partsNo)));
    if (!initAnimFlag || (pModel->getStatus() & (cParticle::PTCL_STATUS_KEYFRAME_PARTS_NO | cParticle::PTCL_STATUS_CALC_PARTS_NO)) != 0) {
        pModel->setAnimEnableFlag(true);
    } else {
        pModel->setAnimEnableFlag(false);
    }
}

__attribute__((weak)) void cParticleGeneratorModel::initParticleModelTexScroll(cModelParticle* pModel) {
    DDON_STUB("cParticleGeneratorModel::initParticleModelTexScroll")
    /* stub */
}

bool cParticleGeneratorModel::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        if (moveParticleModel(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cModelParticle* pModel = static_cast<cModelParticle*>(mpMoveTopParticle); pModel != nullptr; pModel = static_cast<cModelParticle*>(pModel->getNext())) {
            mpOwner->correctColorIntensity(this, pModel->getCurColorPtr(), 1, pModel->getCurIntIntensityPtr());
            pModel->enableStatus(cParticle::PTCL_STATUS_UPDATE_MATERIAL);
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleModelCullingLoop();
    }
    return true;
}

bool cParticleGeneratorModel::moveParticleModel(cParticle* pParticle) {
    cModelParticle* pModel = static_cast<cModelParticle*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pModel)) {
            return false;
        }
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam)->getKeyframeColorParam();
        pModel->setSrcColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pModel->getSrcColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pModel->setCurColor(calcLifeColor(pModel->getSrcColor(), getParticleLifeCommon(pParticle)->mLifeRate));
    } else {
        pModel->updateCurColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_MODEL_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam)->getKeyframeModelScaleParam();
        pModel->setCurModelScale(::nEffect::calcKeyframeVector3(pIndex, getKeyframeTimer(pIndex, pParticle), pModel->getModelScaleKeyframeRate(), nullptr));
    } else {
        pModel->updateModelScale();
        if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CURVE_MODEL_SCALE_ADD) != 0) {
            pModel->updateModelScaleAdd(static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam)->ModelScaleAddCoef);
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
        moveParticleRot(pModel, static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam)->KeyframeRotParamOffset, static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam)->RotAddCoef);
    }
    pModel->setCurDir(getParticleMoveCommon(pParticle)->mCurDir.normalize());
    if (isConstUpdate()) {
        pModel->setOldDir(pModel->getCurDir());
    }
    if (pModel->isTexScroll()) {
        moveParticleModelTexScroll(pModel);
    }
    return true;
}

void cParticleGeneratorModel::moveParticleModelCullingLoop() {
    cModelParticle* pModel = static_cast<cModelParticle*>(mpMoveTopParticle);
    while (pModel != nullptr) {
        pModel->prefetch3();
        MtMatrix wmat = calcParticleMatrix(pModel->getFlag(), pModel->getCurRot(), pModel->getCurDir(), pModel->getCurModelScale());
        getParticleCulling(pModel)->move(pModel->getCurDataIndex(), wmat);
        pModel = static_cast<cModelParticle*>(pModel->getNext());
    }
}

bool cParticleGeneratorModel::moveParticleAnim(cModelParticle* pModel) {
        rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
        u32 particleFlag = pModel->getFlag();
        if (pModel->isPatAnim()) {
            rEffectList::EFL_PARAM_PAT_ANIM* pPatAnimParam = pModelParam->getPatAnimParam();
            cEffectAnim* pAnim = pModel->getAnim();
            if ((particleFlag & cParticle::PTCL_FLAG_STOP_ANIM) != 0) {
                pModel->disableStatus(cParticle::PTCL_STATUS_KEYFRAME_PAT_NO);
                pAnim->stop();
            }
            if ((pModel->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PAT_NO) != 0) {
                nEffect::KEYFRAME_INDEX* pIndex = pModelParam->getKeyframePatNoParam();
                if (pModelParam->KeyframePatSpeedParamFlag) {
                    f32 patSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), pModel->getPatNoKeyframeRate());
                    if (patSpeed < 0.0f) {
                        patSpeed = 0.0f;
                    }
                    pAnim->setPatSpeedEx(patSpeed);
                    if (!pAnim->move()) {
                        return false;
                    }
                } else {
                    f32 patNoRate = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), pModel->getPatNoKeyframeRate());
                    if (patNoRate < 0.0f) {
                        patNoRate = 0.0f;
                    } else if (patNoRate > pPatAnimParam->PatNoMax) {
                        patNoRate = pPatAnimParam->PatNoMax;
                    }
                    if (!pAnim->move(patNoRate)) {
                        return false;
                    }
                }
            }
            if (!pAnim->move()) {
                return false;
            }
            pModel->updatePatNoRate();
        }
        if ((particleFlag & cParticle::PTCL_FLAG_STOP_ANIM) != 0) {
            pModel->disableStatus(cParticle::PTCL_STATUS_KEYFRAME_PARTS_NO | cParticle::PTCL_STATUS_KEYFRAME_PARTS_SPEED | cParticle::PTCL_STATUS_INIT_PARTS_NO | cParticle::PTCL_STATUS_CALC_PARTS_NO);
        }
        if ((pModel->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PARTS_NO) != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = pModelParam->getKeyframePatNoParam();
            f32 partsNo = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), pModel->getPartsSpeed());
            if (partsNo < 0.0f) {
                partsNo = 0.0f;
            } else if (partsNo > pModelParam->PartsNoMax) {
                partsNo = pModelParam->PartsNoMax;
            }
            pModel->setPartsNo(partsNo, mpResourceInfo->getModel()->getPrimitiveIndexFromParts(static_cast<u32>(partsNo)));
        } else if ((pModel->getStatus() & cParticle::PTCL_STATUS_INIT_PARTS_NO) != 0) {
            pModel->disableStatus(cParticle::PTCL_STATUS_INIT_PARTS_NO);
        } else {
            u32 partsNum = mpResourceInfo->getModel()->getPrimitiveNum();
            u32 animFlag = pModel->getModelAnimFlag();
            f32 partsNo = pModel->getPartsNo();
            f32 partsSpeed;
            if ((pModel->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PARTS_SPEED) != 0) {
                nEffect::KEYFRAME_INDEX* pIndex = pModelParam->getKeyframePatNoParam();
                partsSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), pModel->getPartsSpeed());
                if (partsSpeed < 0.0f) {
                    return true;
                }
            } else {
                partsSpeed = pModel->getPartsSpeed();
            }
            if (partsSpeed == 0.0f) {
                return true;
            }
            u32 partsNoU;
            if ((animFlag & rEffectAnim::ANIM_FLAG_REVERSE) != 0) {
                partsNo -= partsSpeed;
                if (partsNo < 0.0f) {
                    if ((animFlag & rEffectAnim::ANIM_FLAG_LOOP) != 0) {
                        partsNo += static_cast<f32>(partsNum);
                    } else if ((animFlag & rEffectAnim::ANIM_FLAG_FINISH) != 0) {
                        return false;
                    } else {
                        partsNo = 0.0f;
                        pModel->disableStatus(cParticle::PTCL_STATUS_CALC_PARTS_NO);
                    }
                }
                partsNoU = static_cast<u32>(partsNo);
                f32 param = partsNo - static_cast<f32>(static_cast<s32>(partsNo));
                if (param > 0.1f) {
                    partsNoU++;
                    if (partsNoU > partsNum - 1) {
                        partsNoU = 0;
                    }
                }
            } else {
                partsNo += partsSpeed;
                if (partsNo >= static_cast<f32>(partsNum)) {
                    if ((animFlag & rEffectAnim::ANIM_FLAG_LOOP) != 0) {
                        partsNo -= static_cast<f32>(partsNum);
                    } else if ((animFlag & rEffectAnim::ANIM_FLAG_FINISH) != 0) {
                        return false;
                    } else {
                        partsNo = static_cast<f32>(partsNum - 1);
                        pModel->disableStatus(cParticle::PTCL_STATUS_CALC_PARTS_NO);
                    }
                }
                partsNoU = static_cast<u32>(partsNo);
            }
            f32 partsNoOld = pModel->getPartsNo();
            if (partsNo != partsNoOld || static_cast<f32>(partsNoU) != partsNoOld) {
                pModel->setPartsNo(partsNo, mpResourceInfo->getModel()->getPrimitiveIndexFromParts(partsNoU));
            }
        }
        return true;
}

void cParticleGeneratorModel::moveParticleModelTexScroll(cModelParticle* pModel) {
    rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
    moveParticleTexScroll(pModel, pModelParam->TexScrollParamOffset != 0 ? reinterpret_cast<rEffectList::EFL_PARAM_TEX_SCROLL*>(reinterpret_cast<u8*>(pModelParam) + pModelParam->TexScrollParamOffset) : nullptr, pModel->getTexScrollWorkOffset());
    if (pModel->isSubTexScroll()) {
        u32 curDataIndex = pModel->getCurDataIndex();
        u32 oldDataIndex = pModel->getOldDataIndex();
        cTextureScroll* pSubTexScroll = reinterpret_cast<cTextureScroll*>(reinterpret_cast<u8*>(pModel) + pModel->getSubTexScrollWorkOffset());
        u32 num = pModel->getSubTexScrollWorkNum();
        for (u32 ctr = 0; ctr < num; ctr++) {
            if (pSubTexScroll->mStatus & cParticle::PTCL_STATUS_CALC_TEX_SCRL_U) {
                pSubTexScroll->mOffset[curDataIndex].x = pSubTexScroll->mOffset[oldDataIndex].x + pSubTexScroll->mSpeedU;
                pSubTexScroll->mSpeedU *= pSubTexScroll->mSpeedCoef;
                if (pSubTexScroll->mOffset[0].x > 2.0f && pSubTexScroll->mOffset[1].x > 2.0f) {
                    pSubTexScroll->mOffset[0].x -= 2.0f;
                    pSubTexScroll->mOffset[1].x -= 2.0f;
                } else if (pSubTexScroll->mOffset[0].x < -2.0f && pSubTexScroll->mOffset[1].x < -2.0f) {
                    pSubTexScroll->mOffset[0].x += 2.0f;
                    pSubTexScroll->mOffset[1].x += 2.0f;
                }
            }
            if (pSubTexScroll->mStatus & cParticle::PTCL_STATUS_CALC_TEX_SCRL_V) {
                pSubTexScroll->mOffset[curDataIndex].y = pSubTexScroll->mOffset[oldDataIndex].y + pSubTexScroll->mSpeedV;
                pSubTexScroll->mSpeedV *= pSubTexScroll->mSpeedCoef;
                if (pSubTexScroll->mOffset[0].y > 2.0f && pSubTexScroll->mOffset[1].y > 2.0f) {
                    pSubTexScroll->mOffset[0].y -= 2.0f;
                    pSubTexScroll->mOffset[1].y -= 2.0f;
                } else if (pSubTexScroll->mOffset[0].y < -2.0f && pSubTexScroll->mOffset[1].y < -2.0f) {
                    pSubTexScroll->mOffset[0].y += 2.0f;
                    pSubTexScroll->mOffset[1].y += 2.0f;
                }
            }
            pSubTexScroll++;
        }
    }
}

void cParticleGeneratorModel::setModelEnv(cDraw* pDraw, cPrim* pPrim) {
    rEffectList::EFL_PARTICLE_MODEL* pModelParam = static_cast<rEffectList::EFL_PARTICLE_MODEL*>(mpParticleParam);
    if (pModelParam->LevelCorrectionParamOffset) {
        rEffectList::EFL_PARAM_LEVEL_CORRECTION* pLevelCorrectionParam = pModelParam->getLevelCorrectionParam();
        pPrim->setLvCorrection(pLevelCorrectionParam->LevelMin, pLevelCorrectionParam->LevelMax, pLevelCorrectionParam->Attenuation, pLevelCorrectionParam->Color);
    }
    if (mLightGroupFlag) {
        pPrim->setLight(mpJoint->getWorldPos(), mLightGroupFlag);
    }
    cPrim::SmoothEdge smoothEdge;
    if (pModelParam->EdgeSmoothingType) {
        smoothEdge.type = pModelParam->EdgeSmoothingType;
        smoothEdge.min_v = pModelParam->EdgeSmoothingCoefStart;
        smoothEdge.max_v = pModelParam->EdgeSmoothingCoefStart < pModelParam->EdgeSmoothingCoefEnd ? pModelParam->EdgeSmoothingCoefEnd : pModelParam->EdgeSmoothingCoefStart;
    }
    pPrim->setModel(pDraw, mpResourceInfo->mpModel, MtSphere(mpJoint->getWorldPos(), pModelParam->ModelLightBoundaryRadius), pModelParam->LightGroupFlag, pModelParam->ShadowCastGroup, pModelParam->TransparentPriorityBias + mpOwner->getDrawDepthBias(), smoothEdge);
}

const MtDTI& cParticleGeneratorModel::getDTI() const {
    return cParticleGeneratorModel::DTI;
}

