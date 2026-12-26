// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "sEffectExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtLogisticMap.h"
#include "../../MT/MtMath.h"
#include "../../generated/shared/MtMathUtil.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cEfcHandle.h"
#include "cEffectOnce.h"
#include "../../XFramework/cParticleManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/cWind.h"
#include "cZoneCategoryEffectExt.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerEffect.h"
#include "cZoneListenerMulti.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "../../XFramework/nCollision.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/rEffect2D.h"
#include "../../XFramework/rEffectList.h"
#include "rEffectProvider.h"
#include "rOutlineParamList.h"
#include "rTbl2.h"
#include "../../XFramework/rTexture.h"
#include "rWepCateResTbl.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/sZone.h"
#include "../../XFramework/uBaseEffect.h"
#include "../../XFramework/uCamera.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEfCam.h"
#include "../../XFramework/uEffect.h"
#include "../../XFramework/uEffect2D.h"
#include "uEffect2DExt.h"
#include "uEffectExt.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uShlBase.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void setMatFromAngle(MtMatrix* pMat, const MtVector3& Angle, u32 Order);

const MtDTI& cVfxLightInfluence::getDTI() const {
    return cVfxLightInfluence::DTI;
}

void cVfxLightInfluence::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mLightIntensity", &mLightIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom1", &mCustom1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom2", &mCustom2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom3", &mCustom3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom4", &mCustom4, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustom6", &mCustom6, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnv1", &mEnv1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnv2", &mEnv2, 0u, 0u);
}

MtObject* cVfxLightInfluence::MyDTI::newInstance() const {
    return new (16u) cVfxLightInfluence;
}

const MtDTI& rVfxLightInfluence::getDTI() const {
    return rVfxLightInfluence::DTI;
}

bool rVfxLightInfluence::loadData(MtDataReader& in, cVfxLightInfluence* pData) {
    nDDOIO::readData(in, pData->mLightIntensity);
    nDDOIO::readData(in, pData->mCustom1);
    nDDOIO::readData(in, pData->mCustom2);
    nDDOIO::readData(in, pData->mCustom3);
    nDDOIO::readData(in, pData->mCustom4);
    nDDOIO::readData(in, pData->mCustom6);
    nDDOIO::readData(in, pData->mEnv1);
    nDDOIO::readData(in, pData->mEnv2);
    return true;
}

MT_CTSTR rVfxLightInfluence::getExt() const {
    return "eli";
}

u32 rVfxLightInfluence::getDataVersion() const {
    return 3;
}

MtObject* rVfxLightInfluence::MyDTI::newInstance() const {
    return new (16u) rVfxLightInfluence;
}

const MtDTI& sEffectExt::getDTI() const {
    return sEffectExt::DTI;
}

void* sEffectExt::operator new(size_t sz, u32 align) {
    return sEffectExt::getAllocator()->memAlloc(sz, align, sEffectExt::DTI.getID());
}

sEffectExt::sEffectExt() {
    mbHitWorld = true;
    mUnitCount = 0;
    mpCameraEffect = nullptr;
    mpEffect2D = nullptr;
    mpEffect = nullptr;
    mColorUpdateCount = 0;
    mCustomIntensityScale = 0.85f;
    mCount = 1;
    mGroupCount = 1;
    mpEventEffectHandle = nullptr;
    mpInvalidHandle = nullptr;
    for (u32 i = 0; i < COMMON_EPV_TYPE_NUM; i++) {
        mpCommonEPV[i] = nullptr;
    }
    mZoneEffectUnitLayoutArray.setAutoDelete(true);
    mZoneEpvArray.setAutoDelete(true);
    mArrowHandleId = 0;
    for (u32 i = 0; i < 16; i++) {
        mpArrowEffectHandle[i] = nullptr;
    }
    mUseZoneCheckPos = false;
    mZoneCheckPos = MtVector3::Zero;
    mprOutlineParamList = nullptr;
    setDefaultSizeAdjustType(2);
    setAdhesionDivideMax(64);
    setCollisionParamType(2);
    setCollisionParamFilter(0x2000080cu);
    setLifeRateCurveFlag(true);
    setMultiColorCorrectFilterDrawPriority(27000);
    cWind* pWind = getWind();
    pWind->setDirPitch(MtRangeF::Zero, 0.0f, 0.0f, 0.01f, 3.96f);
    pWind->setDirYaw(MtRangeF::Zero, 0.0f, 0.0f, 0.01f, 3.96f);
    pWind->setSpeed(MtRangeF::Zero, 0.0f, 0.0f, 0.01f, 3.96f);
    mTimeFilter = TIME_FILTER_NONE;
    mRemoveEffectBeforeEventFlag = false;
    mpCommonELI = nullptr;
    setDefaultScreenSize(MtSize(1280, 720));
    mNowCost = 0;
    mLimitCost = 10000;
    DDO_EFFECT_EXT_BOUNDARY_DISTANCE = 5000.0f;
    EFFECT_PROCESS_REDUSE_LIMIT_RFPS = 20.0f;
    EFFECT_PROCESS_REDUSE_UNDER_RFPS = 35.0f;
    EFFECT_PROCESS_REDUSE_JUDGE_INTERVAL = 30.0f;
    EFFECT_PROCESS_PROGRESS_FRAME = 20.0f;
    mProcessReduseCount = 30.0f;
    mNoProcessReduceFlag = false;
    for (u32 i = 0; i < 16; i++) {
        mpProcReduceEffectHandle[i] = nullptr;
    }
    mGroundHitTiltLimit = 45;
    mIsGroundHitTiltLimitEnable = false;
    mSuperErosionDispOffDistance = 1400.0f;
    mOthersTransparencyPercentage = 100.0f;
    mRestrainIntensityParcentage = 100.0f;
}

__attribute__((noinline)) sEffectExt::~sEffectExt() {
    DDON_STUB("sEffectExt::~sEffectExt")
    /* stub */
}

void sEffectExt::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mbHitWorld", &mbHitWorld, 0u, 0u);
    this->sEffect::createProperty(s);
}

__attribute__((weak)) void sEffectExt::move() {
    DDON_STUB("sEffectExt::move")
    /* stub */
}

MOVE_LINE sEffectExt::getEffectMoveLine() const {
    return LINE_24;
}

MOVE_LINE sEffectExt::getEffectEventMoveLine() const {
    return LINE_21;
}

MOVE_LINE sEffectExt::getEffectToolUnitMoveLine() const {
    return LINE_28;
}

MOVE_LINE sEffectExt::getEffectToolUnitEventMoveLine() const {
    return LINE_28;
}

MOVE_LINE sEffectExt::getEffectModelMoveLine() const {
    return LINE_22;
}

MOVE_LINE sEffectExt::getEffectModelEventMoveLine() const {
    return LINE_22;
}

MOVE_LINE sEffectExt::getEffectMultiFilterMoveLine() const {
    return LINE_27;
}

MOVE_LINE sEffectExt::getEffectFilterMoveLine() const {
    return LINE_27;
}

MOVE_LINE sEffectExt::getEffectFilterEventMoveLine() const {
    return LINE_27;
}

u64 sEffectExt::getEffectFilterUnitGroupBit() const {
    return 0x600008000080000;
}

MOVE_LINE sEffectExt::getEffectLightMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectLightEventMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectAdhesionMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectAdhesionEventMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectForceMoveLine() const {
    return LINE_23;
}

MOVE_LINE sEffectExt::getEffectForceEventMoveLine() const {
    return LINE_23;
}

uEffect* sEffectExt::newEffect() {
    return new (16u) uEffectExt;
}

uEffect2D* sEffectExt::newEffect2D() {
    return new (16u) uEffect2DExt;
}

__attribute__((weak)) cEfcHandle* sEffectExt::setEffect(rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, const sEffectExt::EfcParam& param, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setEffect")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::setEffect(rEffectProvider* pEPV, s32 IndexNo, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setEffect")
    /* stub */
}

void sEffectExt::setTypeEffect(rEffectProvider* pEPV, u32 effectType, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, MtTypedArray<cEfcHandle>* pEffects) {
    if (pEPV != nullptr) {
        rEffectProvider::INFO_EFFECT* pEfcInfo = pEPV->getEffectInfo();
        u32 effectIndexSize = pEfcInfo->getEffectIndexNum();
        for (u32 indexNo = 0; indexNo < effectIndexSize; indexNo++) {
            rEffectProvider::EffectIndex* pEfcIndex = pEfcInfo->getEffectIndex(indexNo);
            if (pEfcIndex != nullptr) {
                u32 effectElementSize = pEfcIndex->getEffectElementNum();
                for (u32 elementNo = 0; elementNo < effectElementSize; elementNo++) {
                    rEffectProvider::EffectElement* pEfcElement = pEfcIndex->getEffectElement(elementNo);
                    if (pEfcElement != nullptr) {
                        if (pEfcElement->getEffectType() == effectType) {
                            cEfcHandle* pHandle = setEffect(pEPV, indexNo, elementNo, param, pOrigin);
                            if (pEffects != nullptr && pHandle != nullptr) {
                                pEffects->add(pHandle);
                            }
                        }
                    }
                }
            }
        }
    }
}

void sEffectExt::setTypeEffect(rEffectProvider* pEPV, s32 indexNo, u32 effectType, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, MtTypedArray<cEfcHandle>* pEffects) {
    // Approximate from the ELF
    if (pEPV != nullptr) {
        if (indexNo > -1) {
            if (indexNo < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEPV) + 136))) {
                if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) != 0) {
                    u32 effectElementSize = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 16);
                    if (effectElementSize != 0) {
                        s32 v0_2 = indexNo;
                        unsigned long v0_3 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 16ul;
                        unsigned long v0_8 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 8ul;
                        int i0_9 = 0;
                        unsigned int v1_2;
                        unsigned long v1_3;
                        unsigned long v1_8;
                        for (;;) {
                            if (i0_9 <= -1) {
                                v1_2 = v0_2;
                                v1_3 = v0_3;
                                v1_8 = v0_8;
                            } else {
                                if (i0_9 >= static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3) + 0))) {
                                    v1_2 = v0_2;
                                    v1_3 = v0_3;
                                    v1_8 = v0_8;
                                } else {
                                    if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 0)) + (static_cast<long>(i0_9) * 304)) == 0) {
                                        v1_2 = v0_2;
                                        v1_3 = v0_3;
                                        v1_8 = v0_8;
                                    } else {
                                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_8) + 0)) + (static_cast<long>(i0_9) * 304)) + 88)) != effectType) {
                                            v1_2 = v0_2;
                                            v1_3 = v0_3;
                                            v1_8 = v0_8;
                                        } else {
                                            cEfcHandle* t0 = setEffect(pEPV, v0_2, i0_9, param, pOrigin);
                                            if (pEffects == nullptr) {
                                                v1_2 = v0_2;
                                                v1_3 = v0_3;
                                            } else {
                                                if (t0 == nullptr) {
                                                    v1_2 = v0_2;
                                                    v1_3 = v0_3;
                                                } else {
                                                    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8);
                                                    unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 12);
                                                    if (t1 < t2) {
                                                        pEffects->mLength = t1 + 1u;
                                                        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(t1) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24))) + 0) = reinterpret_cast<unsigned long>(t0);
                                                    } else {
                                                        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                                                        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                                                        memcpy(t3, reinterpret_cast<const void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24)), static_cast<size_t>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8)) * 8);
                                                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEffects) + 24)));
                                                        pEffects->mpArray = static_cast<MtObject* *>(t3);
                                                        pEffects->mBufsiz = t2 + 32u;
                                                        unsigned int t4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pEffects) + 8);
                                                        pEffects->mLength = t4 + 1u;
                                                        pEffects->mpArray[t4] = static_cast<MtObject*>(t0);
                                                    }
                                                    v1_2 = v0_2;
                                                    v1_3 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 16ul;
                                                }
                                            }
                                            v1_8 = ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pEPV) + 128)) + (static_cast<long>(indexNo) * 24)) + 8ul;
                                        }
                                    }
                                }
                            }
                            if (effectElementSize != static_cast<unsigned int>(i0_9 + 1)) {
                                v0_2 = v1_2;
                                v0_3 = v1_3;
                                v0_8 = v1_8;
                                i0_9 += 1;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

uEffectExt* sEffectExt::setEffectConst(rEffectList* pResource, uDDOModel* pParent, uDDOModel* pActor, u32 group, u32 material, u32 custom, MOVE_LINE MoveLine) {
    uEffectExt* pEffectUnit = static_cast<uEffectExt*>(newEffect());
    if (pEffectUnit != nullptr) {
        s32 jointNo = -1;
        MtVector3 ofsPos(MtVector3::Zero);
        MtQuaternion quat(MtQuaternion::Identity);
        pEffectUnit->setParam(pResource, group, material, quat, pParent, jointNo, ofsPos, 4);
        pEffectUnit->setParentActor(pActor, true, true);
        u64 u_group = sUnitExt::GPT_EFFECT;
        if (custom & rEffectProvider::EFC_CUSTOM_EVENT_OFF) {
            u_group |= sUnitExt::GROUP_STOP_EVENT;
        }
        if (custom & rEffectProvider::EFC_CUSTOM_SIMPLE_EVENT_OFF) {
            u_group |= sUnitExt::GROUP_STOP_FSM_EVENT;
        }
        if (custom & rEffectProvider::EFC_CUSTOM_NO_PAUSE) {
            u_group &= ~(sUnitExt::GROUP_PAUSE | sUnitExt::GROUP_STAGE_SETUP_WAIT);
        }
        sUnit::getInstance()->addBottom(MoveLine, pEffectUnit, u_group);
        pEffectUnit->setAngle(pEffectUnit->getAngle());
    }
    return pEffectUnit;
}

void sEffectExt::setEffectConstParam(uEffectExt* pEffectUnit, uDDOModel* pParent, u32 rotType, s32 jointNo, const MtVector3& ofsPos, const MtVector3& ofsDir, u32 AxisType, u32 Order, bool isRotConst) {
    if (pEffectUnit == nullptr) {
        return;
    }
    pEffectUnit->setParentNo(jointNo);
    pEffectUnit->setOfs(ofsPos);
    if (isRotConst) {
        MtVector3 SetDir = ofsDir * 3.14159274f * (1.0f / 180.0f);
        pEffectUnit->setOrder(Order);
        pEffectUnit->setAngle(SetDir);
        pEffectUnit->setRelationType(rEffectList::RELATION_TYPE_FULL);
    } else if (ofsDir != MtVector3::Zero) {
        MtQuaternion Quat = getParentQuat(rotType, jointNo, pParent);
        Quat = calcQuat(ofsDir, Quat, Order);
        pEffectUnit->setQuat(Quat);
        pEffectUnit->setRelationType(rEffectList::RELATION_TYPE_POS);
    } else {
        pEffectUnit->setRelationType(rEffectList::RELATION_TYPE_FULL);
    }
}

uEffectExt* sEffectExt::setEffectStayQuat(rEffectList* pResource, uDDOModel* pParent, const MtQuaternion& Quat, const MtVector3& Pos, uDDOModel* pActor, u32 group, u32 material, u32 custom, MOVE_LINE MoveLine) {
    uEffectExt* pEffectUnit = static_cast<uEffectExt*>(newEffect());
    if (pEffectUnit != nullptr) {
        pEffectUnit->setParam(pResource, group, material, Quat, Pos, 4);
        pEffectUnit->setParentActor(pActor, true, true);
        u64 u_group = sUnitExt::GPT_EFFECT;
        if (custom & rEffectProvider::EFC_CUSTOM_EVENT_OFF) {
            u_group |= sUnitExt::GROUP_STOP_EVENT;
        }
        if (custom & rEffectProvider::EFC_CUSTOM_SIMPLE_EVENT_OFF) {
            u_group |= sUnitExt::GROUP_STOP_FSM_EVENT;
        }
        if (custom & rEffectProvider::EFC_CUSTOM_NO_PAUSE) {
            u_group &= ~(sUnitExt::GROUP_PAUSE | sUnitExt::GROUP_STAGE_SETUP_WAIT);
        }
        sUnit::getInstance()->addBottom(MoveLine, pEffectUnit, u_group);
        pEffectUnit->setAngle(pEffectUnit->getAngle());
    }
    return pEffectUnit;
}

uEffectExt* sEffectExt::setEffectStayDir(rEffectList* pResource, uDDOModel* pParent, const MtVector3& Dir, const MtVector3& Pos, u32 AxisType, u32 Order, uDDOModel* pActor, u32 group, u32 material, u32 custom, MOVE_LINE MoveLine) {
    uEffectExt* pEffectUnit = static_cast<uEffectExt*>(newEffect());
    if (pEffectUnit != nullptr) {
        pEffectUnit->setParam(pResource, group, material, Dir, Pos, Order, AxisType);
        pEffectUnit->setParentActor(pActor, true, true);
        u64 u_group = sUnitExt::GPT_EFFECT;
        if (custom & rEffectProvider::EFC_CUSTOM_EVENT_OFF) {
            u_group |= sUnitExt::GROUP_STOP_EVENT;
        }
        if (custom & rEffectProvider::EFC_CUSTOM_SIMPLE_EVENT_OFF) {
            u_group |= sUnitExt::GROUP_STOP_FSM_EVENT;
        }
        if (custom & rEffectProvider::EFC_CUSTOM_NO_PAUSE) {
            u_group &= ~(sUnitExt::GROUP_PAUSE | sUnitExt::GROUP_STAGE_SETUP_WAIT);
        }
        sUnit::getInstance()->addBottom(MoveLine, pEffectUnit, u_group);
        pEffectUnit->setAngle(pEffectUnit->getAngle());
    }
    return pEffectUnit;
}

void sEffectExt::setDeadEffect(uDDOModel* pDie, MtTypedArray<cEfcHandle>* pEffects) {
    if (pDie == nullptr) {
        return;
    }
    EfcParam param;
    param.setParent(pDie, -1);
    MtTypedArray<cEfcHandle> tmpEffects;
    MtTypedArray<cEfcHandle>* pHandleArray = &tmpEffects;
    if (pEffects != nullptr) {
        pHandleArray = pEffects;
    }
    for (s32 i = 3; i >= 0; i--) {
        u32 EpvType = EPV_TYPE_OVERRIDE_TBL[i];
        rEffectProvider* pResource = getEpvResourceFromDDOModel(pDie, EpvType);
        if (pResource != nullptr) {
            setTypeEffect(pResource, rEffectProvider::EFC_TYPE_DEAD, param, pDie, pHandleArray);
            if (pHandleArray->mLength != 0) {
                break;
            }
        }
    }
}

__attribute__((weak)) void sEffectExt::setDamageEffect(const cDamageEffInfo* const dei) {
    DDON_STUB("sEffectExt::setDamageEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setArrowEffect(uDDOModel* pDmg, sEffectExt::EfcParam& paramOrg) {
    DDON_STUB("sEffectExt::setArrowEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::requestVisibleArrow(uDDOModel* pModel, bool isVisible) {
    DDON_STUB("sEffectExt::requestVisibleArrow")
    /* stub */
}

void sEffectExt::setFootSmokeEffect(uDDOModel* pParent, u32 jointId, MtTypedArray<cEfcHandle>* pEffects) {
    static const u32 EFFECT_TYPE[4] = {
        rEffectProvider::EFC_TYPE_FOOT_SMOKE_FR,
        rEffectProvider::EFC_TYPE_FOOT_SMOKE_FL,
        rEffectProvider::EFC_TYPE_FOOT_SMOKE_BR,
        rEffectProvider::EFC_TYPE_FOOT_SMOKE_BL,
    };
    if (pParent == nullptr) {
        return;
    }
    MtTypedArray<cEfcHandle> tmpEffects;
    MtTypedArray<cEfcHandle>* pHandleArray = &tmpEffects;
    if (pEffects != nullptr) {
        pHandleArray = pEffects;
    }
    EfcParam param;
    param.setParent(pParent, -1);
    for (s32 i = 3; i >= 0; i--) {
        u32 EpvType = EPV_TYPE_OVERRIDE_TBL[i];
        rEffectProvider* pResource = getEpvResourceFromDDOModel(pParent, EpvType);
        if (pResource != nullptr) {
            setTypeEffect(pResource, EFFECT_TYPE[jointId], param, pParent, pHandleArray);
            if (pHandleArray->mLength != 0) {
                return;
            }
        }
    }
    setTypeEffect(getCommonEPV(COMMON_EPV_TYPE_00), EFFECT_TYPE[jointId], param, pParent, pHandleArray);
}

__attribute__((weak)) bool sEffectExt::setWaterRippleEffect(uDDOModel* pParent, const MtVector3& pos, f32 heightMin, f32 heightMax, bool runFlag) {
    DDON_STUB("sEffectExt::setWaterRippleEffect")
    return {};
}

void sEffectExt::setScrEffect(rEffectProvider* pResource, MtVector3& pos, s32 indexNo, MtTypedArray<cEfcHandle>* pEffects) {
    if (pResource != nullptr) {
        EfcParam param;
        param.setOptionFlag(EfcParam::EFC_OPTION_WORLD_ABSOLUTE_POS);
        param.setPos(pos);
        setTypeEffect(pResource, indexNo, 20u, param, nullptr, pEffects);
    }
}

void sEffectExt::setEnchantEffect(uDDOModel* pUsePlayer, uDDOModel* pTargetWeapon, u32 elemType, bool isSub, MtTypedArray<cEfcHandle>* pEffects) {
    if (pUsePlayer != nullptr && pTargetWeapon != nullptr) {
        EfcParam param;
        param.setParent(pTargetWeapon, -1);
        setEnchantEffect(pUsePlayer, param, elemType, isSub, pEffects);
    }
}

void sEffectExt::setEnchantEffect(uDDOModel* pUsePlayer, u32 elemType, bool isSub, u32 jointNo, MtTypedArray<cEfcHandle>* pEffects) {
    if (pUsePlayer != nullptr) {
        EfcParam param;
        param.setParent(pUsePlayer, jointNo);
        setEnchantEffect(pUsePlayer, param, elemType, isSub, pEffects);
    }
}

__attribute__((weak)) void sEffectExt::setEnchantEffect(uDDOModel* pUsePlayer, sEffectExt::EfcParam& pEfcParam, u32 elemType, bool isSub, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setEnchantEffect")
    /* stub */
}

void sEffectExt::setWeaponAfterImageEffect(uDDOModel* pParent, uDDOModel* pWeapon, s32 jointNo, u32 elemType, MtTypedArray<cEfcHandle>* pEffects) {
    if (pParent != nullptr && pWeapon != nullptr) {
        EfcParam param;
        param.setParent(pWeapon, jointNo);
        param.setMaterialFlag(elemType);
        param.setLocalPos(pWeapon, jointNo, MtVector3(pWeapon->getWorldMatrix(jointNo).m[3]));
        rEffectProvider* pResource = static_cast<cpEffectProvider*>(
            pParent->getRootComponent()->find(cpEffectProvider::DTI, true, true))->getResource(cpEffectProvider::EPV_TYPE_MWEAPON);
        if (pResource != nullptr) {
            cEfcHandle* pHandle = setEffect(pResource, 1, 0, param, pWeapon);
            if (pHandle != nullptr) {
                pEffects->add(pHandle);
            }
        }
    }
}

__attribute__((weak)) void sEffectExt::setTouchDownSmokeEffect(uDDOModel* pParent) {
    DDON_STUB("sEffectExt::setTouchDownSmokeEffect")
    /* stub */
}

void sEffectExt::setSequenceGeneralEffect(uDDOModel* pParent, u32 skillId, u32 efcType, MtTypedArray<cEfcHandle>* pEffects) {
    if (pParent == nullptr) {
        return;
    }
    MtTypedArray<cEfcHandle> tmpEffects;
    MtTypedArray<cEfcHandle>* pHandleArray = &tmpEffects;
    if (pEffects != nullptr) {
        pHandleArray = pEffects;
    }
    EfcParam param;
    param.setParent(pParent, -1);
    if (skillId == 0) {
        for (s32 i = 3; i >= 0; i--) {
            u32 EpvType = EPV_TYPE_OVERRIDE_TBL[i];
            rEffectProvider* pResource = getEpvResourceFromDDOModel(pParent, EpvType);
            if (pResource != nullptr) {
                setTypeEffect(pResource, efcType, param, pParent, pHandleArray);
                if (pHandleArray->mLength != 0) {
                    break;
                }
            }
        }
    } else {
        u32 EpvId = 0;
        if (pParent->cast(uHuman::DTI) != nullptr) {
            uHuman* pHuman = static_cast<uHuman*>(pParent);
            EpvId = pHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(skillId));
        }
        rEffectProvider* pResource = getEpvResourceFromDDOModel(pParent, EpvId);
        if (pResource != nullptr) {
            setTypeEffect(pResource, efcType, param, pParent, pHandleArray);
        }
    }
}

__attribute__((weak)) void sEffectExt::setErosionPartsEffect(uDDOModel* pParent, u32 PartsNo, bool isBreak, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setErosionPartsEffect")
    /* stub */
}

void sEffectExt::setErosionPartsBreakEffect(uDDOModel* pParent, u32 PartsNo, MtTypedArray<cEfcHandle>* pEffects) {
    setErosionPartsEffect(pParent, PartsNo, true, pEffects);
}

void sEffectExt::setErosionPartsRegenerateEffect(uDDOModel* pParent, u32 PartsNo, MtTypedArray<cEfcHandle>* pEffects) {
    setErosionPartsEffect(pParent, PartsNo, false, pEffects);
}

s32 sEffectExt::getErosionScalesEpvIndex(rEffectProvider* pEpv) {
    s32 RetIndex = -1;
    if (pEpv != nullptr) {
        rEffectProvider::INFO_EFFECT* pEpvInfo = pEpv->getEffectInfo();
        u32 EpvIndexNum = pEpvInfo->getEffectIndexNum();
        for (u32 Idx = 0; Idx < EpvIndexNum && RetIndex == -1; Idx++) {
            rEffectProvider::EffectIndex* pEpvIndex = pEpvInfo->getEffectIndex(Idx);
            if (pEpvIndex != nullptr) {
                u32 EpvElementNum = pEpvIndex->getEffectElementNum();
                for (u32 Elm = 0; Elm < EpvElementNum; Elm++) {
                    rEffectProvider::EffectElement* pEpvElement = pEpvIndex->getEffectElement(Elm);
                    if (pEpvElement->getEffectType() == rEffectProvider::EFC_TYPE_SCALES_EROSION) {
                        RetIndex = Idx;
                        break;
                    }
                }
            }
        }
    }
    return RetIndex;
}

s32 sEffectExt::getErosionSuperCameraEpvIndex(rEffectProvider* pEpv) {
    s32 RetIndex = -1;
    if (pEpv != nullptr) {
        rEffectProvider::INFO_EFFECT* pEpvInfo = pEpv->getEffectInfo();
        u32 EpvIndexNum = pEpvInfo->getEffectIndexNum();
        for (u32 Idx = 0; Idx < EpvIndexNum && RetIndex == -1; Idx++) {
            rEffectProvider::EffectIndex* pEpvIndex = pEpvInfo->getEffectIndex(Idx);
            if (pEpvIndex != nullptr) {
                u32 EpvElementNum = pEpvIndex->getEffectElementNum();
                for (u32 Elm = 0; Elm < EpvElementNum; Elm++) {
                    rEffectProvider::EffectElement* pEpvElement = pEpvIndex->getEffectElement(Elm);
                    if (pEpvElement->getEffectType() == rEffectProvider::EFC_TYPE_SUPER_EROSION_CAM) {
                        RetIndex = Idx;
                        break;
                    }
                }
            }
        }
    }
    return RetIndex;
}

cEfcHandle* sEffectExt::setCommonEffect(s32 IndexNo, s32 ElementNo, const sEffectExt::EfcParam& param, uDDOModel* pOrigin, u32 comType) {
    if (mpCommonEPV[comType] != nullptr) {
        return setEffect(mpCommonEPV[comType], IndexNo, ElementNo, param, pOrigin);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) cEfcHandle* sEffectExt::setE2DEffect(rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setE2DEffect")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::setOcdEffect(uDDOModel* pParent, s32 jointNo, u32 OcdUID, bool isEnd, MtTypedArray<cEfcHandle>* pEffects) {
    DDON_STUB("sEffectExt::setOcdEffect")
    /* stub */
}

void sEffectExt::setPartsbreakEffect(uDDOModel* pTarget, u32 PartsNo, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    if (PartsNo == 0) {
        return;
    }
    setInheritanceTypeEffect(pTarget, (PartsNo <= 9u) ? (PartsNo + 74u) : 75u, pEfcParam, pEffects);
}

void sEffectExt::setPartsrevivalEffect(uDDOModel* pTarget, u32 PartsNo, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    if (PartsNo == 0) {
        return;
    }
    setInheritanceTypeEffect(pTarget, (PartsNo <= 9u) ? (PartsNo + 83u) : 84u, pEfcParam, pEffects);
}

void sEffectExt::setAlwaysEffect(uDDOModel* pParent, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    setInheritanceTypeEffect(pParent, 16u, pEfcParam, pEffects);
}

void sEffectExt::setInheritanceTypeEffect(uDDOModel* pTarget, u32 EffectType, sEffectExt::EfcParam& pEfcParam, MtTypedArray<cEfcHandle>* pEffects) {
    MtTypedArray<cEfcHandle> tmpEffects;
    MtTypedArray<cEfcHandle>* pHandleArray = &tmpEffects;
    if (pEffects != nullptr) {
        pHandleArray = pEffects;
    }
    for (s32 i = 3; i >= 0; i--) {
        u32 EpvType = EPV_TYPE_OVERRIDE_TBL[i];
        rEffectProvider* pResource = getEpvResourceFromDDOModel(pTarget, EpvType);
        if (pResource != nullptr) {
            setTypeEffect(pResource, EffectType, pEfcParam, pTarget, pHandleArray);
            if (pHandleArray->mLength != 0) {
                break;
            }
        }
    }
}

__attribute__((weak)) u32 sEffectExt::convertEpvMaterialGroupToElementType(u32 mateGrp) {
    DDON_STUB("sEffectExt::convertEpvMaterialGroupToElementType")
    return {};
}

__attribute__((weak)) void sEffectExt::getEffect(cEfcHandle* pHandle, MtTypedArray<uEffectExt>* pArray) {
    DDON_STUB("sEffectExt::getEffect")
    /* stub */
}

void sEffectExt::getEffect2D(cEfcHandle* pHandle, MtTypedArray<uEffect2DExt>* pArray) {
    if (pHandle != nullptr) {
        if (pHandle->UnitType == 1) {
            if (mpEffect2D != nullptr) {
                u64 v0_1 = pHandle->getUniqueID();
                uEffect2DExt* v0_0 = mpEffect2D;
                uEffect2DExt* v1_1;
                for (;;) {
                    if (v0_1 == v0_0->mUniqueID) {
                        if (v0_0 != nullptr) {
                            long unsigned int v1_0 = pHandle->GroupID[0];
                            v1_1 = v0_0;
                            for (;;) {
                                if (v1_0 != v1_1->mGroupID) {
                                    if (v1_1->mpGroupNext != nullptr) {
                                        v1_1 = v1_1->mpGroupNext;
                                    } else {
                                        break;
                                    }
                                } else {
                                    if (v1_1 != nullptr) {
                                        u32 t0 = pArray->mLength;
                                        u32 t1 = pArray->mBufsiz;
                                        if (t0 < t1) {
                                            pArray->mLength = t0 + 1u;
                                            pArray->mpArray[t0] = static_cast<MtObject*>(v1_1);
                                        } else {
                                            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                                            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                                            memcpy(t2, static_cast<const void*>(pArray->mpArray), static_cast<size_t>(pArray->mLength) * 8);
                                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(pArray->mpArray));
                                            pArray->mpArray = static_cast<MtObject* *>(t2);
                                            pArray->mBufsiz = t1 + 32u;
                                            u32 t3 = pArray->mLength;
                                            pArray->mLength = t3 + 1u;
                                            pArray->mpArray[t3] = static_cast<MtObject*>(v1_1);
                                        }
                                    }
                                    return;
                                }
                            }
                        }
                    }
                    if (v0_0->mpNext != nullptr) {
                        v0_0 = v0_0->mpNext;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void sEffectExt::getCameraEffect(cEfcHandle* pHandle, MtTypedArray<uEfCam>* pArray) {
    DDON_STUB("sEffectExt::getCameraEffect")
    /* stub */
}

void sEffectExt::endEffect(cEfcHandle* pHandle, u32 endType) {
    if (pHandle != nullptr && pHandle->isKindOf(cEfcHandle::DTI)) {
        switch (pHandle->getUnitType()) {
            case 0:
                removeEffect(pHandle, endType);
                pHandle->setOwner(nullptr);
                break;
            case 1:
                removeEffect2D(pHandle, endType);
                pHandle->setOwner(nullptr);
                break;
            case 3:
                removeCameraEffect(pHandle, endType);
                pHandle->setOwner(nullptr);
                break;
        }
    }
}

void sEffectExt::endEffect(MtTypedArray<cEfcHandle>* pEffects, u32 endType) {
    u32 v3_0;
    if (pEffects->mLength == 0) {
        v3_0 = 0;
    } else {
        unsigned int i0_3 = 0;
        const MtDTI* v1_0;
        for (;;) {
            MtObject* v1_9 = pEffects->mpArray[i0_3];
            if (v1_9 != nullptr) {
                const MtDTI& t0 = v1_9->getDTI();
                MT_CTSTR v1_1 = cEfcHandle::DTI.mName;
                v1_0 = &t0;
                for (;;) {
                    if (v1_1 != v1_0->mName) {
                        if (v1_0->mpParent != nullptr) {
                            v1_0 = v1_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        cEfcHandle* pHandle = static_cast<cEfcHandle*>(v1_9);
                        if (pHandle->getUnitType() != 3) {
                            if (pHandle->getUnitType() == 1) {
                                removeEffect2D(pHandle, 0u, endType);
                                pHandle->mpOwner = nullptr;
                            } else {
                                if (pHandle->getUnitType() == 0) {
                                    removeEffect(pHandle, endType);
                                    pHandle->mpOwner = nullptr;
                                }
                            }
                        } else {
                            removeCameraEffect(pHandle, endType);
                            pHandle->mpOwner = nullptr;
                        }
                        break;
                    }
                }
            }
            if ((i0_3 + 1u) < pEffects->mLength) {
                i0_3 += 1u;
            } else {
                v3_0 = pEffects->mLength;
                break;
            }
        }
    }
    if (pEffects->mAutoDelete) {
        u32 v7_0;
        if (v3_0 != 0) {
            u32 v4_0 = v3_0;
            unsigned int i4_3 = 0;
            u32 v5_0;
            for (;;) {
                if (pEffects->mpArray[i4_3] == nullptr) {
                    v5_0 = v4_0;
                } else {
                    delete pEffects->mpArray[i4_3];
                    v5_0 = pEffects->mLength;
                }
                if ((i4_3 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_3 += 1u;
                } else {
                    break;
                }
            }
            v7_0 = v5_0;
        } else {
            v7_0 = 0;
        }
        memset(static_cast<void*>(pEffects->mpArray), 0, static_cast<size_t>(v7_0) * 8);
    }
    pEffects->mLength = 0;
}

bool sEffectExt::isInvalidHandle(cEfcHandle* pHandle) {
    bool b1_3;
    if (pHandle != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        cEfcHandle* v1_0;
        if (mpInvalidHandle != nullptr) {
            for (cEfcHandle* v0_0 = mpInvalidHandle;;) {
                if (pHandle == v0_0) {
                    v1_0 = v0_0;
                    b1_3 = true;
                    break;
                } else {
                    if (v0_0->mpNext != nullptr) {
                        v0_0 = v0_0->mpNext;
                    } else {
                        v1_0 = v0_0->mpNext;
                        b1_3 = false;
                        break;
                    }
                }
            }
        } else {
            v1_0 = mpInvalidHandle;
            b1_3 = false;
        }
    } else {
        return false;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return b1_3;
}

void sEffectExt::setHandleOwner(cEfcHandle* pHandle, cUnit* pOwner) {
    if (pHandle == nullptr) {
        return;
    }
    pHandle->mpOwner = pOwner;
}

__attribute__((weak)) void sEffectExt::createCommonResource() {
    DDON_STUB("sEffectExt::createCommonResource")
    /* stub */
}

__attribute__((weak)) void sEffectExt::releaseCommonResource() {
    DDON_STUB("sEffectExt::releaseCommonResource")
    /* stub */
}

s32 sEffectExt::addEfcZone(rZone* pZone, u32 type, const MtVector3& pos) {
    if (type >= ZONE_TYPE_MAX) {
        return cZoneLayout::INVALID_HANDLE;
    }
    s32 handle = mZoneStack[type].addZone(pZone, pos);
    if (type == ZONE_TYPE_EFFECT_GENERATE) {
        cZoneEffectUnitLayout* p_layout = new (16) cZoneEffectUnitLayout;
        if (p_layout != nullptr) {
            p_layout->initZoneEffectUnitLayout(handle);
            mZoneEffectUnitLayoutArray.add(p_layout);
        }
    }
    return handle;
}

void sEffectExt::releaseEfcZone(u32 handle, u32 type) {
    if (type < 3) {
        mZoneStack[type].releaseZone(handle);
        if (type == 2) {
            for (s32 i = mZoneEffectUnitLayoutArray.length(); i-- > 0;) {
                cZoneEffectUnitLayout* p_layout = mZoneEffectUnitLayoutArray[i];
                if (p_layout != nullptr && p_layout->mHandle == handle) {
                    mZoneEffectUnitLayoutArray.erase(i);
                    break;
                }
            }
        }
    }
}

void sEffectExt::releaseEfcZoneAll() {
    mZoneStack[0].releaseZoneAll();
    mZoneStack[1].releaseZoneAll();
    mZoneStack[2].releaseZoneAll();
    if (mZoneEffectUnitLayoutArray.mAutoDelete) {
        u32 v3_0;
        if (mZoneEffectUnitLayoutArray.mLength != 0) {
            u32 v0_0 = mZoneEffectUnitLayoutArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mZoneEffectUnitLayoutArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mZoneEffectUnitLayoutArray.mpArray[i0_3];
                    v1_0 = mZoneEffectUnitLayoutArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mZoneEffectUnitLayoutArray.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mZoneEffectUnitLayoutArray.mLength = 0;
}

cZoneMultiStack* sEffectExt::getEfcZoneStack(u32 type) {
    if (type <= 2u) {
        return &mZoneStack[type];
    } else {
        return nullptr;
    }
}

void sEffectExt::addZoneEffectProvider(rEffectProvider* pEpv, u32 handle) {
    lock();
    cZoneEpvStack* p_stack = new (16u) cZoneEpvStack();
    if (p_stack != nullptr) {
        p_stack->mpEpv = pEpv;
        p_stack->mHandle = handle;
        mZoneEpvArray.add(p_stack);
    }
    unlock();
}

void sEffectExt::eraseZoneEffectProvider(u32 handle) {
    lock();
    u32 num = mZoneEpvArray.length();
    for (u32 i = 0; i < num; i++) {
        cZoneEpvStack* p_stack = mZoneEpvArray[i];
        if (p_stack != nullptr && p_stack->mHandle == handle) {
            mZoneEpvArray.erase(i);
            break;
        }
    }
    unlock();
}

void sEffectExt::updateZoneEffectUnit() {
    if (sArea::getInstance() != nullptr) {
        cArea* cA = sArea::getInstance()->getArea(2);
        if (cA != nullptr) {
            if (cA->getDTI() != aStage::DTI) {
                return;
            }
        }
    }
    for (u32 i = 0; i < mZoneEffectUnitLayoutArray.length(); i++) {
        cZoneEffectUnitLayout* p_unit_layout = mZoneEffectUnitLayoutArray[i];
        if (p_unit_layout == nullptr) {
            continue;
        }
        p_unit_layout->updateZoneEffectUnitLayout();
    }
    if (mTimeFilter == 0 || sZone::getInstance() == nullptr) {
        return;
    }
    MtVector3 ckPos;
    if (!getZoneCheckPos(ckPos)) {
        return;
    }
    cZoneMultiStack& stack = mZoneStack[2];
    cZoneMultiListener listener;
    listener.setMyPos(ckPos);
    listener.setCallbackFunc(&mEFLZoneListner, &cZoneListenerEffectEFL::notified);
    mEFLZoneListner.resetParam();
    listener.moveMultiListener(&stack);
    u32 hit_handle = cZoneLayout::INVALID_HANDLE;
    u32 hit_num = listener.getLastHitNum();
    for (u32 i = 0; i < hit_num; i++) {
        if (listener.getLastHit(i) == mEFLZoneListner.getLayoutElement()) {
            hit_handle = listener.getLastHitHandle(i);
            break;
        }
    }
    for (u32 i = 0; i < mZoneEffectUnitLayoutArray.length(); i++) {
        cZoneEffectUnitLayout* p_unit_layout = mZoneEffectUnitLayoutArray[i];
        if (p_unit_layout == nullptr) {
            continue;
        }
        s32 zone_num = p_unit_layout->mZoneLayoutNum;
        for (s32 zoneIndex = 0; zoneIndex < zone_num; zoneIndex++) {
            cZoneEffectUnit* p_z_ef_unit = p_unit_layout->mpZoneEffectUnit[zoneIndex];
            if (zoneIndex == mEFLZoneListner.getLayoutIndex() && p_unit_layout->mHandle == hit_handle) {
                rEffectProvider* p_epv = getZoneEffectProvider(hit_handle);
                for (u32 handleIndex = 0; handleIndex < 32; handleIndex++) {
                    cZCEFLControl::cResourceSet* pResourceSet = mEFLZoneListner.getResourceSet(handleIndex);
                    if (pResourceSet == nullptr) {
                        continue;
                    }
                    u32 type = pResourceSet->getResourceType();
                    u32 index = pResourceSet->getIndexNo();
                    u32 element = pResourceSet->getElementNo();
                    switch (type) {
                        case 1:
                            if (mTimeFilter != 1) {
                                p_z_ef_unit->mpEffectHandle[handleIndex] = nullptr;
                                continue;
                            }
                            break;
                        case 2:
                            if (mTimeFilter != 2) {
                                p_z_ef_unit->mpEffectHandle[handleIndex] = nullptr;
                                continue;
                            }
                            break;
                    }
                    if (p_z_ef_unit->mpEffectHandle[handleIndex] == nullptr) {
                        EfcParam param;
                        cEfcHandle* pHandle = setEffect(p_epv, index, element, param, nullptr);
                        p_z_ef_unit->mpEffectHandle[handleIndex] = pHandle;
                        p_z_ef_unit->mResourceType = type;
                    }
                }
            } else {
                for (u32 handleIndex = 0; handleIndex < 32; handleIndex++) {
                    if (p_z_ef_unit->mpEffectHandle[handleIndex] != nullptr) {
                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(p_z_ef_unit->mpEffectHandle[handleIndex], 4);
                        p_z_ef_unit->mpEffectHandle[handleIndex] = nullptr;
                    }
                }
            }
        }
    }
}

bool sEffectExt::getZoneCheckPos(MtVector3& ckPos) {
    if (mUseZoneCheckPos) {
        ckPos.x = mZoneCheckPos.x;
        ckPos.y = mZoneCheckPos.y;
        ckPos.z = mZoneCheckPos.z;
        ckPos.pad_ = 0.0f;
        return true;
    } else {
        if (sPlayerManager::getInstance() != nullptr) {
            if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                ckPos.x = sPlayerManager::getInstance()->getMyPlayer()->mPos.x;
                ckPos.y = sPlayerManager::getInstance()->getMyPlayer()->mPos.y;
                ckPos.z = sPlayerManager::getInstance()->getMyPlayer()->mPos.z;
                ckPos.pad_ = 0.0f;
                return true;
            }
        }
        return false;
    }
}

bool sEffectExt::updateColorUpdateCount() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mColorUpdateCount <= 7u) {
        mColorUpdateCount = mColorUpdateCount + 1u;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return true;
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return false;
    }
}

u32 sEffectExt::getEffectAttributeBit(sCollision::TriangleInfo* pTriangle) {
    if (pTriangle->HitHeightFieldHandle != 0xFFFFFFFFu) {
        nCollision::ScrMaterialInfo& t0 = sCollision::getInstance()->getSbcHeightFieldByHandle(pTriangle->HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(pTriangle->HitHeightFieldU), static_cast<u32>(pTriangle->HitHeightFieldV), pTriangle->HitHeightFieldTriID);
        if ((t0.attr[0] & 0x1F0000u) != 0) {
            return 2;
        } else {
            return (t0.attr[0] == 0) ? 0x80000u : 1u;
        }
    } else {
        if (pTriangle->pPartsInfo != nullptr) {
            if ((pTriangle->pMaterialInfo->attr[0] & 0x1F0000u) != 0) {
                return 2;
            } else {
                return (pTriangle->pMaterialInfo->attr[0] == 0) ? 0x80000u : 1u;
            }
        } else {
            if (pTriangle->pHitScrGeometry != nullptr) {
                u32 t1 = pTriangle->getBasicCollisionUserAttribute(0u);
                if ((t1 & 0x1F0000u) != 0) {
                    return 2;
                } else {
                    return (t1 == 0) ? 0x80000u : 1u;
                }
            } else {
                if (pTriangle->isHitDynamicSbc()) {
                    u32 t2 = pTriangle->getDynamicSbcUserAttribute(0u);
                    if ((t2 & 0x1F0000u) != 0) {
                        return 2;
                    } else {
                        return (t2 == 0) ? 0x80000u : 1u;
                    }
                } else {
                    return 2;
                }
            }
        }
    }
}

u32 sEffectExt::getCancelEfcAtrBit(u32 MaterialFlag, uDDOModel* pParent, rEffectProvider::EffectParam* pEfcParam, sCollision::TriangleInfo* pTriangle, bool isLandCheck) {
    u32 retFlag = (MaterialFlag & rEffectProvider::EFC_MATERIAL_GROUP_WATER) ? 1 : 0;
    if (pParent != nullptr) {
        if (pTriangle->hit_pos.y - getParentPos(pEfcParam->getPosType(), pEfcParam->getJointNo(), pParent).y > pEfcParam->getLandLength()) {
            retFlag |= rEffectProvider::EFC_MATERIAL_GROUP_WATER;
            if (isLandCheck) {
                retFlag |= rEffectProvider::EFC_MATERIAL_GROUP_DEFAULT;
            }
        }
    }
    if (MaterialFlag & (rEffectProvider::EFC_MATERIAL_GROUP_EN_FIRE | rEffectProvider::EFC_MATERIAL_GROUP_EN_ICE | rEffectProvider::EFC_MATERIAL_GROUP_EN_THUNDER | rEffectProvider::EFC_MATERIAL_GROUP_EN_HOLY | rEffectProvider::EFC_MATERIAL_GROUP_EN_DARK)) {
        retFlag |= rEffectProvider::EFC_MATERIAL_GROUP_EN_NONE;
    }
    return retFlag;
}

u32 sEffectExt::getEnchantAttributeBit(uDDOModel* pParent) {
    const u32 LINK_DATA_TABLE[5][2] = {
        {nObjCondition::OCD_ENCHANT_FIRE, 0x200000},
        {nObjCondition::OCD_ENCHANT_ICE, 0x400000},
        {nObjCondition::OCD_ENCHANT_THUNDER, 0x800000},
        {nObjCondition::OCD_ENCHANT_HOLY, 0x1000000},
        {nObjCondition::OCD_ENCHANT_DARK, 0x2000000},
    };
    u32 flag = 0;
    if (pParent != nullptr) {
        if (pParent->isHuman()) {
            uCharacter* pl = static_cast<uCharacter*>(pParent);
            cpOcdCtrl* pOcdCtrl = static_cast<cpOcdCtrl*>(pl->getRootComponent()->find(cpOcdCtrl::DTI, true, true));
            for (u32 i = 0; i < 5; i++) {
                if (pOcdCtrl->isOcdActive(LINK_DATA_TABLE[i][0])) {
                    flag |= LINK_DATA_TABLE[i][1];
                }
            }
            if (flag == 0) {
                flag |= 0x100000;
            }
        }
    }
    return flag;
}

const cOutlineParam* sEffectExt::getOutlineParam(sEffectExt::OUTLINE no) {
    if (mprOutlineParamList != nullptr) {
        return mprOutlineParamList->getParam(no);
    } else {
        return nullptr;
    }
}

void sEffectExt::epvSetTimer(cEfcHandle* pHandle, u32 timer) {
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mStatus = t0->mStatus | 64u;
            t0->mTimer = timer;
        }
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mStatus = t1->mStatus | 64u;
            t1->mTimer = timer;
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mStatus = t2->mStatus | 64u;
            t2->mTimer = timer;
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mStatus = t3->mStatus | 64u;
            t3->mTimer = timer;
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mStatus = t4->mStatus | 64u;
            t4->mTimer = timer;
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mStatus = t5->mStatus | 64u;
            t5->mTimer = timer;
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mStatus = t6->mStatus | 64u;
            t6->mTimer = timer;
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mStatus = t7->mStatus | 64u;
            t7->mTimer = timer;
        }
    }
}

void sEffectExt::epvSetTransparency(cEfcHandle* pHandle, f32 rate) {
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mCorrectColorParam.mTransparency = static_cast<unsigned int>(static_cast<long>(256.0f * rate));
        }
        long v0_9 = static_cast<long>(256.0f * rate);
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mCorrectColorParam.mTransparency = static_cast<unsigned int>(v0_9);
        }
    }
}

void sEffectExt::epvSetPos(cEfcHandle* pHandle, const MtVector3& pos) {
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mPos.x = pos.x;
            t0->mPos.y = pos.y;
            t0->mPos.z = pos.z;
            t0->mPos.pad_ = 0.0f;
        }
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mPos.x = pos.x;
            t1->mPos.y = pos.y;
            t1->mPos.z = pos.z;
            t1->mPos.pad_ = 0.0f;
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mPos.x = pos.x;
            t2->mPos.y = pos.y;
            t2->mPos.z = pos.z;
            t2->mPos.pad_ = 0.0f;
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mPos.x = pos.x;
            t3->mPos.y = pos.y;
            t3->mPos.z = pos.z;
            t3->mPos.pad_ = 0.0f;
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mPos.x = pos.x;
            t4->mPos.y = pos.y;
            t4->mPos.z = pos.z;
            t4->mPos.pad_ = 0.0f;
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mPos.x = pos.x;
            t5->mPos.y = pos.y;
            t5->mPos.z = pos.z;
            t5->mPos.pad_ = 0.0f;
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mPos.x = pos.x;
            t6->mPos.y = pos.y;
            t6->mPos.z = pos.z;
            t6->mPos.pad_ = 0.0f;
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mPos.x = pos.x;
            t7->mPos.y = pos.y;
            t7->mPos.z = pos.z;
            t7->mPos.pad_ = 0.0f;
        }
    }
}

void sEffectExt::epvSetScale(cEfcHandle* pHandle, const MtVector3& scale) {
    if (pHandle != nullptr) {
        uEffectExt* t0 = getEffect(pHandle, 0u);
        if (t0 != nullptr) {
            t0->mScale.x = scale.x;
            t0->mScale.y = scale.y;
            t0->mScale.z = scale.z;
            t0->mScale.pad_ = 0.0f;
        }
        uEffectExt* t1 = getEffect(pHandle, 1u);
        if (t1 != nullptr) {
            t1->mScale.x = scale.x;
            t1->mScale.y = scale.y;
            t1->mScale.z = scale.z;
            t1->mScale.pad_ = 0.0f;
        }
        uEffectExt* t2 = getEffect(pHandle, 2u);
        if (t2 != nullptr) {
            t2->mScale.x = scale.x;
            t2->mScale.y = scale.y;
            t2->mScale.z = scale.z;
            t2->mScale.pad_ = 0.0f;
        }
        uEffectExt* t3 = getEffect(pHandle, 3u);
        if (t3 != nullptr) {
            t3->mScale.x = scale.x;
            t3->mScale.y = scale.y;
            t3->mScale.z = scale.z;
            t3->mScale.pad_ = 0.0f;
        }
        uEffectExt* t4 = getEffect(pHandle, 4u);
        if (t4 != nullptr) {
            t4->mScale.x = scale.x;
            t4->mScale.y = scale.y;
            t4->mScale.z = scale.z;
            t4->mScale.pad_ = 0.0f;
        }
        uEffectExt* t5 = getEffect(pHandle, 5u);
        if (t5 != nullptr) {
            t5->mScale.x = scale.x;
            t5->mScale.y = scale.y;
            t5->mScale.z = scale.z;
            t5->mScale.pad_ = 0.0f;
        }
        uEffectExt* t6 = getEffect(pHandle, 6u);
        if (t6 != nullptr) {
            t6->mScale.x = scale.x;
            t6->mScale.y = scale.y;
            t6->mScale.z = scale.z;
            t6->mScale.pad_ = 0.0f;
        }
        uEffectExt* t7 = getEffect(pHandle, 7u);
        if (t7 != nullptr) {
            t7->mScale.x = scale.x;
            t7->mScale.y = scale.y;
            t7->mScale.z = scale.z;
            t7->mScale.pad_ = 0.0f;
        }
    }
}

void sEffectExt::epvSetTransparencyAll(cEfcHandle* pHandle, f32 rate) {
    // Approximate from the ELF
    if (pHandle != nullptr) {
        if (pHandle->getUnitType() != 0) {
            if (pHandle->getUnitType() == 1) {
                unsigned int i0_3 = 0;
                uEffect2DExt* v1_0;
                uEffect2DExt* v2_1;
                for (;;) {
                    if (pHandle->UnitType == 1) {
                        if (static_cast<sEffectExt*>(sEffect::getInstance())->mpEffect2D != nullptr) {
                            u64 v1_1 = pHandle->getUniqueID();
                            v1_0 = static_cast<sEffectExt*>(sEffect::getInstance())->mpEffect2D;
                            for (;;) {
                                if (v1_1 == v1_0->mUniqueID) {
                                    if (v1_0 != nullptr) {
                                        long unsigned int v2_0 = pHandle->GroupID[i0_3];
                                        v2_1 = v1_0;
                                        for (;;) {
                                            if (v2_0 == v2_1->mGroupID) {
                                                if (v2_1 != nullptr) {
                                                    v2_1->setAlphaRate(rate);
                                                }
                                                goto loop_76dafa_end;
                                            } else {
                                                if (v2_1->mpGroupNext != nullptr) {
                                                    v2_1 = v2_1->mpGroupNext;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }
                                if (v1_0->mpNext != nullptr) {
                                    v1_0 = v1_0->mpNext;
                                } else {
                                    break;
                                }
                            }
                            loop_76dafa_end:;
                        }
                    }
                    if ((i0_3 + 1u) != 8) {
                        i0_3 = i0_3 + 1u;
                    } else {
                        break;
                    }
                }
            } else {
                if (pHandle->getUnitType() == 3) {
                    unsigned int i7_8 = 0;
                    uEffectExt* v8_0;
                    uEffectExt* v9_1;
                    const MtDTI* v10_0;
                    uEffectExt* p_efc;
                    for (;;) {
                        if (pHandle->UnitType == 3) {
                            if (mpCameraEffect != nullptr) {
                                u64 v8_1 = pHandle->getUniqueID();
                                v8_0 = mpCameraEffect;
                                for (;;) {
                                    if (v8_1 == v8_0->mUniqueID) {
                                        if (v8_0 != nullptr) {
                                            long unsigned int v9_0 = pHandle->GroupID[i7_8];
                                            v9_1 = v8_0;
                                            for (;;) {
                                                if (v9_0 != v9_1->mGroupID) {
                                                    if (v9_1->mpGroupNext != nullptr) {
                                                        v9_1 = v9_1->mpGroupNext;
                                                    } else {
                                                        break;
                                                    }
                                                } else {
                                                    const MtDTI& t0 = v9_1->getDTI();
                                                    MT_CTSTR v10_1 = uEfCam::DTI.mName;
                                                    v10_0 = &t0;
                                                    p_efc = v9_1;
                                                    for (;;) {
                                                        if (v10_1 != v10_0->mName) {
                                                            if (v10_0->mpParent != nullptr) {
                                                                v10_0 = v10_0->mpParent;
                                                            } else {
                                                                goto loop_76dc0f_end;
                                                            }
                                                        } else {
                                                            if (p_efc != nullptr) {
                                                                p_efc->mTransparencyExt = rate;
                                                            }
                                                            goto loop_76dc0f_end;
                                                        }
                                                    }
                                                    goto loop_76dc0f_end;
                                                }
                                            }
                                        }
                                    }
                                    if (v8_0->mpNext != nullptr) {
                                        v8_0 = v8_0->mpNext;
                                    } else {
                                        break;
                                    }
                                }
                                loop_76dc0f_end:;
                            }
                        }
                        if ((i7_8 + 1u) != 8) {
                            i7_8 = i7_8 + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        } else {
            unsigned int i14_0 = 0;
            uEffectExt* v15_0;
            uEffectExt* v16_0;
            for (;;) {
                if (mpEffect != nullptr) {
                    u64 v15_1 = pHandle->getUniqueID();
                    v15_0 = mpEffect;
                    for (;;) {
                        if (v15_1 == v15_0->mUniqueID) {
                            if (v15_0 != nullptr) {
                                long unsigned int v16_1 = pHandle->GroupID[i14_0];
                                v16_0 = v15_0;
                                for (;;) {
                                    if (v16_1 == v16_0->mGroupID) {
                                        if (v16_0 != nullptr) {
                                            v16_0->mTransparencyExt = rate;
                                        }
                                        goto loop_76db70_end;
                                    } else {
                                        if (v16_0->mpGroupNext != nullptr) {
                                            v16_0 = v16_0->mpGroupNext;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (v15_0->mpNext != nullptr) {
                            v15_0 = v15_0->mpNext;
                        } else {
                            break;
                        }
                    }
                    loop_76db70_end:;
                }
                if ((i14_0 + 1u) != 8) {
                    i14_0 = i14_0 + 1u;
                } else {
                    break;
                }
            }
        }
    }
}

rEffectProvider* sEffectExt::getEpvResourceFromWeaponCategory(u32 wepCategory) {
    cWepCateResTbl* pRes = sGame::getInstance()->getWepCateResData(wepCategory);
    if (pRes != nullptr) {
        u64 resId = pRes->getEffcResId();
        if (resId != 0) {
            return static_cast<rEffectProvider*>(sArchiveManager::getInstance()->createRes(resId, 1u, false));
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

__attribute__((weak)) uEffectExt* sEffectExt::getEffect(cEfcHandle* pHandle, u32 no) {
    DDON_STUB("sEffectExt::getEffect")
    return nullptr;
}

uEffect2DExt* sEffectExt::getEffect2D(cEfcHandle* pHandle, u32 no) {
    if (pHandle == nullptr || pHandle->UnitType != 1) {
        return nullptr;
    }
    uEffect2DExt* pueTemp = mpEffect2D;
    while (pueTemp != nullptr) {
        if (pueTemp->mUniqueID == pHandle->getUniqueID()) {
            uEffect2DExt* pue = pueTemp;
            while (pue != nullptr) {
                if (pue->mGroupID == pHandle->getGroupID(no)) {
                    return pue;
                }
                pue = pue->mpGroupNext;
            }
        }
        pueTemp = pueTemp->mpNext;
    }
    return nullptr;
}

cEfcHandle* sEffectExt::addEffectUnit(const MtTypedArray<uEffectExt>& Array) {
    if (Array.length() == 0) {
        return nullptr;
    }
    lock();
    u64 UniqueID = mCount++;
    if (mpEffect == nullptr) {
        cEfcHandle* pHandle = new (16u) cEfcHandle;
        if (pHandle != nullptr) {
            pHandle->setUnitType(cEfcHandle::EFC_UNIT_TYPE_EFFECT);
            pHandle->setUniqueID(UniqueID);
            uEffectExt* pue;
            uEffectExt* pueBack = nullptr;
            for (u32 i = 0; i < Array.length(); i++) {
                pue = Array[i];
                if (pue == nullptr) {
                    pHandle->setGroupID(0xffffffffffffffffull, i);
                    continue;
                }
                if (!pue->isEnable()) {
                    pHandle->setGroupID(0xffffffffffffffffull, i);
                    continue;
                }
                pue->mUniqueID = UniqueID;
                pue->mGroupID = mGroupCount++;
                if (pueBack != nullptr) {
                    pueBack->mpGroupNext = pue;
                } else {
                    mpEffect = pue;
                }
                pHandle->setGroupID(pue->mGroupID, i);
                pue->mpHandle = pHandle;
                pue->setGroupNo(i);
                pueBack = pue;
            }
        }
        unlock();
        return pHandle;
    }
    uEffectExt* pueTemp = mpEffect;
    while (pueTemp != nullptr) {
        if (pueTemp->mpNext == nullptr) {
            cEfcHandle* pHandle = new (16u) cEfcHandle;
            if (pHandle != nullptr) {
                pHandle->setUnitType(cEfcHandle::EFC_UNIT_TYPE_EFFECT);
                pHandle->setUniqueID(UniqueID);
                uEffectExt* pue;
                uEffectExt* pueBack = nullptr;
                for (u32 i = 0; i < Array.length(); i++) {
                    pue = Array[i];
                    if (pue == nullptr) {
                        pHandle->setGroupID(0xffffffffffffffffull, i);
                        continue;
                    }
                    if (!pue->isEnable()) {
                        pHandle->setGroupID(0xffffffffffffffffull, i);
                        continue;
                    }
                    pue->mUniqueID = UniqueID;
                    pue->mGroupID = mGroupCount++;
                    if (pueBack != nullptr) {
                        pueBack->mpGroupNext = pue;
                    } else {
                        pueTemp->mpNext = pue;
                    }
                    pHandle->setGroupID(pue->mGroupID, i);
                    pue->mpHandle = pHandle;
                    pue->setGroupNo(i);
                    pueBack = pue;
                }
            }
            unlock();
            return pHandle;
        }
        pueTemp = pueTemp->mpNext;
    }
    return nullptr;
}

cEfcHandle* sEffectExt::addEffect2DUnit(const MtTypedArray<uEffect2DExt>& Array) {
    if (Array.length() == 0) {
        return nullptr;
    }
    lock();
    u64 UniqueID = mCount++;
    if (mpEffect2D == nullptr) {
        cEfcHandle* pHandle = new (16u) cEfcHandle;
        if (pHandle != nullptr) {
            pHandle->setUnitType(cEfcHandle::EFC_UNIT_TYPE_EFFECT2D);
            pHandle->setUniqueID(UniqueID);
            uEffect2DExt* pue;
            uEffect2DExt* pueBack = nullptr;
            for (u32 i = 0; i < Array.length(); i++) {
                pue = Array[i];
                if (pue == nullptr) {
                    pHandle->setGroupID(0xffffffffffffffffull, i);
                    continue;
                }
                if (!pue->isEnable()) {
                    pHandle->setGroupID(0xffffffffffffffffull, i);
                    continue;
                }
                pue->mUniqueID = UniqueID;
                pue->mGroupID = mGroupCount++;
                if (pueBack != nullptr) {
                    pueBack->mpGroupNext = pue;
                } else {
                    mpEffect2D = pue;
                }
                pHandle->setGroupID(pue->mGroupID, i);
                pue->mpHandle = pHandle;
                pue->setGroupNo(i);
                pueBack = pue;
            }
        }
        unlock();
        return pHandle;
    } else {
        uEffect2DExt* pueTemp = mpEffect2D;
        while (pueTemp != nullptr) {
            if (pueTemp->mpNext == nullptr) {
                break;
            }
            pueTemp = pueTemp->mpNext;
        }
        cEfcHandle* pHandle = new (16u) cEfcHandle;
        if (pHandle != nullptr) {
            pHandle->setUnitType(cEfcHandle::EFC_UNIT_TYPE_EFFECT2D);
            pHandle->setUniqueID(UniqueID);
            uEffect2DExt* pue;
            uEffect2DExt* pueBack = nullptr;
            for (u32 i = 0; i < Array.length(); i++) {
                pue = Array[i];
                if (pue == nullptr) {
                    pHandle->setGroupID(0xffffffffffffffffull, i);
                    continue;
                }
                if (!pue->isEnable()) {
                    pHandle->setGroupID(0xffffffffffffffffull, i);
                    continue;
                }
                pue->mUniqueID = UniqueID;
                pue->mGroupID = mGroupCount++;
                if (pueBack == nullptr) {
                    pueTemp->mpNext = pue;
                }
                pHandle->setGroupID(pue->mGroupID, i);
                pue->mpHandle = pHandle;
                pue->setGroupNo(i);
                pueBack = pue;
            }
        }
        unlock();
        return pHandle;
    }
}

cEfcHandle* sEffectExt::addCameraEffectUnit(const MtTypedArray<uEffectExt>& Array) {
    // Approximate from the ELF
    if (Array.mLength != 0) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        u64 UniqueID = mCount;
        mCount = UniqueID + 1ul;
        if (mpCameraEffect != nullptr) {
            uEffectExt* v0_0 = mpCameraEffect;
            uEffectExt* v1_7;
            for (;;) {
                if (v0_0 == nullptr) {
                    v1_7 = nullptr;
                    break;
                } else {
                    if (v0_0->mpNext != nullptr) {
                        v0_0 = v0_0->mpNext;
                    } else {
                        v1_7 = v0_0;
                        break;
                    }
                }
            }
            cEfcHandle* v2_3 = new (16u) cEfcHandle;
            if (v2_3 != nullptr) {
                v2_3->UnitType = 3;
                v2_3->UniqueID = UniqueID;
                u32 v2_0 = Array.mLength;
                if (v2_0 != 0) {
                    MtObject* * v2_7 = Array.mpArray;
                    unsigned int i2_2 = 0;
                    MtObject* v2_6 = nullptr;
                    MtObject* v3_3;
                    for (;;) {
                        MtObject* t0 = v2_7[i2_2];
                        if (t0 != nullptr) {
                            if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16)) & 7u) - 1u) <= 1u) {
                                uEffectExt* pueTemp = static_cast<uEffectExt*>(t0);
                                pueTemp->mUniqueID = UniqueID;
                                u64 t1 = mGroupCount;
                                mGroupCount = t1 + 1ul;
                                pueTemp->mGroupID = t1;
                                if (v2_6 == nullptr) {
                                    v1_7->mpNext = static_cast<uEffectExt*>(t0);
                                }
                                v2_3->GroupID[i2_2] = t1;
                                pueTemp->mpHandle = v2_3;
                                pueTemp->mGroupNo = static_cast<unsigned char>(i2_2);
                                v3_3 = t0;
                            } else {
                                v2_3->GroupID[i2_2] = 0xFFFFFFFFFFFFFFFFul;
                                v3_3 = v2_6;
                            }
                        } else {
                            v2_3->GroupID[i2_2] = 0xFFFFFFFFFFFFFFFFul;
                            v3_3 = v2_6;
                        }
                        if ((i2_2 + 1u) < v2_0) {
                            i2_2 = i2_2 + 1u;
                            v2_6 = v3_3;
                        } else {
                            break;
                        }
                    }
                }
            }
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return v2_3;
        } else {
            cEfcHandle* v5_3 = new (16u) cEfcHandle;
            if (v5_3 == nullptr) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return v5_3;
            } else {
                v5_3->UnitType = 3;
                v5_3->UniqueID = UniqueID;
                u32 v5_0 = Array.mLength;
                if (v5_0 == 0) {
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    return v5_3;
                } else {
                    MtObject* * v5_7 = Array.mpArray;
                    unsigned int i5_2 = 0;
                    MtObject* v5_6 = nullptr;
                    MtObject* v6_3;
                    for (;;) {
                        MtObject* t2 = v5_7[i5_2];
                        if (t2 != nullptr) {
                            if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2) + 16)) & 7u) - 1u) <= 1u) {
                                uEffectExt* pueTemp = static_cast<uEffectExt*>(t2);
                                pueTemp->mUniqueID = UniqueID;
                                u64 t3 = mGroupCount;
                                mGroupCount = t3 + 1ul;
                                pueTemp->mGroupID = t3;
                                if (v5_6 == nullptr) {
                                    mpCameraEffect = static_cast<uEffectExt*>(t2);
                                }
                                v5_3->GroupID[i5_2] = t3;
                                pueTemp->mpHandle = v5_3;
                                pueTemp->mGroupNo = static_cast<unsigned char>(i5_2);
                                v6_3 = t2;
                            } else {
                                v5_3->GroupID[i5_2] = 0xFFFFFFFFFFFFFFFFul;
                                v6_3 = v5_6;
                            }
                        } else {
                            v5_3->GroupID[i5_2] = 0xFFFFFFFFFFFFFFFFul;
                            v6_3 = v5_6;
                        }
                        if ((i5_2 + 1u) < v5_0) {
                            i5_2 = i5_2 + 1u;
                            v5_6 = v6_3;
                        } else {
                            break;
                        }
                    }
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    return v5_3;
                }
            }
        }
    } else {
        return nullptr;
    }
}

void sEffectExt::removeEffect(cEfcHandle* pHandle, u32 no, u32 endType) {
    if (pHandle == nullptr) {
        return;
    }
    if (pHandle->UnitType != 0) {
        return;
    }
    if (pHandle->UniqueID == ~0ull) {
        return;
    }
    if (pHandle->getGroupID(no) == ~0ull) {
        return;
    }
    lock();
    uEffectExt* pueTemp = mpEffect;
    uEffectExt* pueBack = nullptr;
    while (pueTemp != nullptr) {
        if (pueTemp->mUniqueID == pHandle->getUniqueID()) {
            uEffectExt* pue = pueTemp;
            uEffectExt* puePrev = nullptr;
            while (pue != nullptr) {
                if (pue->mGroupID == pHandle->getGroupID(no)) {
                    if (puePrev == nullptr) {
                        if (pue->mpGroupNext == nullptr) {
                            if (pueBack == nullptr) {
                                mpEffect = pue->mpNext;
                            } else {
                                pueBack->mpNext = pue->mpNext;
                            }
                            removeEventEffectHandle(pHandle);
                            addInvalidHandle(pHandle);
                        } else {
                            if (pueBack == nullptr) {
                                mpEffect = pue->mpGroupNext;
                            } else {
                                pueBack->mpNext = pue->mpGroupNext;
                            }
                            pue->mpGroupNext->mpNext = pue->mpNext;
                        }
                    } else {
                        puePrev->mpGroupNext = pue->mpGroupNext;
                    }
                    pue->mUniqueID = ~0ull;
                    pue->mGroupID = ~0ull;
                    pue->mpNext = nullptr;
                    pue->mpGroupNext = nullptr;
                    pue->mpHandle = nullptr;
                    u32 type = endType;
                    if (type == 4) {
                        type = pue->mUnitEndType == 2 ? 2 : 1;
                    }
                    switch (type) {
                    default:
                        if (pue->getParent() != nullptr && !pue->getParent()->isEnable()) {
                            pue->setParent(nullptr, -1);
                            pue->setParentActor(nullptr, true, true);
                        }
                        pue->doFinish();
                        break;
                    case 2:
                        pue->kill();
                        break;
                    case 3:
                        pue->doKeepHoldOff();
                        break;
                    }
                    unlock();
                    return;
                }
                puePrev = pue;
                pue = pue->mpGroupNext;
            }
        }
        pueBack = pueTemp;
        pueTemp = pueTemp->mpNext;
    }
    unlock();
}

void sEffectExt::removeEffect2D(cEfcHandle* pHandle, u32 no, u32 endType) {
    if (pHandle != nullptr) {
        if (pHandle->UnitType == 1) {
            if (pHandle->UniqueID != 0xFFFFFFFFFFFFFFFFul) {
                if (pHandle->GroupID[no] == 0xFFFFFFFFFFFFFFFFul) {
                    return;
                } else {
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                            goto region_76bf1e;
                        }
                    }
                    if (pHandle->mRefCount != 0) {
                        pHandle->mRefCount = pHandle->mRefCount - 1u;
                        if (pHandle->mRefCount != 0) {
                            goto region_76bef7;
                        }
                    }
                    if (mpEffect2D != nullptr) {
                        u64 v2_0 = pHandle->getUniqueID();
                        uEffect2DExt* pueBack = nullptr;
                        uEffect2DExt* pueTemp = mpEffect2D;
                        uEffect2DExt* v3_3;
                        uEffect2DExt* v4_1;
                        uEffect2DExt* v3_1;
                        for (;;) {
                            if (v2_0 == pueTemp->mUniqueID) {
                                if (pueTemp != nullptr) {
                                    long unsigned int v3_2 = pHandle->GroupID[no];
                                    v3_1 = nullptr;
                                    v3_3 = pueTemp;
                                    for (;;) {
                                        if (v3_2 != v3_3->mGroupID) {
                                            if (v3_3->mpGroupNext != nullptr) {
                                                v3_1 = v3_3;
                                                v3_3 = v3_3->mpGroupNext;
                                            } else {
                                                break;
                                            }
                                        } else {
                                            v4_1 = v3_3->mpGroupNext;
                                            if (v3_1 != nullptr) {
                                                v3_1->mpGroupNext = v4_1;
                                                goto region_76bfd2;
                                            } else {
                                                if (v4_1 != nullptr) {
                                                    if (pueBack != nullptr) {
                                                        pueBack->mpNext = v4_1;
                                                    } else {
                                                        mpEffect2D = v4_1;
                                                    }
                                                    goto region_76bf71;
                                                } else {
                                                    if (pueBack != nullptr) {
                                                        pueBack->mpNext = v3_3->mpNext;
                                                    } else {
                                                        mpEffect2D = v3_3->mpNext;
                                                    }
                                                    goto region_76bf88;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            if (pueTemp->mpNext != nullptr) {
                                pueBack = pueTemp;
                                pueTemp = pueTemp->mpNext;
                            } else {
                                goto region_76bef7;
                            }
                        }
                        region_76bf71:;
                        v4_1->mpNext = v3_3->mpNext;
                        goto region_76bfd9;
                        region_76bf88:;
                        cEfcHandle* v6_0;
                        v6_0 = nullptr;
                        for (cEfcHandle* v6_1 = mpEventEffectHandle;;) {
                            if (v6_1 == nullptr) {
                                goto region_76bfc7;
                            } else {
                                if (pHandle == v6_1) {
                                    if (v6_0 != nullptr) {
                                        v6_0->mpNext = pHandle->mpNext;
                                    } else {
                                        mpEventEffectHandle = pHandle->mpNext;
                                    }
                                    break;
                                } else {
                                    v6_0 = v6_1;
                                    v6_1 = v6_1->mpNext;
                                }
                            }
                        }
                        pHandle->mpNext = nullptr;
                        region_76bfc7:;
                        addInvalidHandle(pHandle);
                        region_76bfd2:;
                        region_76bfd9:;
                        v3_3->mUniqueID = 0xFFFFFFFFFFFFFFFFul;
                        v3_3->mGroupID = 0xFFFFFFFFFFFFFFFFul;
                        v3_3->mpNext = nullptr;
                        v3_3->mpGroupNext = nullptr;
                        v3_3->mpHandle = nullptr;
                        if (endType == 2) {
                            goto region_76c026;
                        } else {
                            if (endType == 4) {
                                if (v3_3->mUnitEndType == 2) {
                                    goto region_76c026;
                                }
                            }
                        }
                        if (v3_3->mpParent != nullptr) {
                            if (!v3_3->mpParent->isEnable()) {
                                v3_3->setParent(static_cast<uCoord*>(nullptr), -1);
                                v3_3->mpParentActor = nullptr;
                                v3_3->mHitStopMode = true;
                                v3_3->mWorkRateMode = true;
                            }
                        }
                        v3_3->doFinish();
                        goto region_76c07c;
                        region_76c026:;
                        v3_3->kill();
                        region_76c07c:;
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                                return;
                            }
                        }
                        return;
                    }
                    region_76bef7:;
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
                            return;
                        }
                    } else {
                        return;
                    }
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
    region_76bf1e:;
    abort();
}

void sEffectExt::removeCameraEffect(cEfcHandle* pHandle, u32 no, u32 endType) {
    if (pHandle == nullptr) {
        return;
    }
    if (pHandle->UnitType != 3) {
        return;
    }
    if (pHandle->UniqueID == ~0ull) {
        return;
    }
    if (pHandle->getGroupID(no) == ~0ull) {
        return;
    }
    lock();
    uEffectExt* pueTemp = mpCameraEffect;
    uEffectExt* pueBack = nullptr;
    while (pueTemp != nullptr) {
        if (pueTemp->mUniqueID == pHandle->getUniqueID()) {
            uEffectExt* pue = pueTemp;
            uEffectExt* puePrev = nullptr;
            while (pue != nullptr) {
                if (pue->mGroupID == pHandle->getGroupID(no)) {
                    if (puePrev == nullptr) {
                        if (pue->mpGroupNext == nullptr) {
                            if (pueBack == nullptr) {
                                mpCameraEffect = pue->mpNext;
                            } else {
                                pueBack->mpNext = pue->mpNext;
                            }
                            removeEventEffectHandle(pHandle);
                            addInvalidHandle(pHandle);
                        } else {
                            if (pueBack == nullptr) {
                                mpCameraEffect = pue->mpGroupNext;
                            } else {
                                pueBack->mpNext = pue->mpGroupNext;
                            }
                            pue->mpGroupNext->mpNext = pue->mpNext;
                        }
                    } else {
                        puePrev->mpGroupNext = pue->mpGroupNext;
                    }
                    pue->mUniqueID = ~0ull;
                    pue->mGroupID = ~0ull;
                    pue->mpNext = nullptr;
                    pue->mpGroupNext = nullptr;
                    pue->mpHandle = nullptr;
                    u32 type = endType;
                    if (type == 4) {
                        type = pue->mUnitEndType == 2 ? 2 : 1;
                    }
                    switch (type) {
                    default:
                        if (pue->getParent() != nullptr && !pue->getParent()->isEnable()) {
                            pue->setParent(nullptr, -1);
                            pue->setParentActor(nullptr, true, true);
                        }
                        pue->doFinish();
                        break;
                    case 2:
                        pue->kill();
                        break;
                    }
                    unlock();
                    return;
                }
                puePrev = pue;
                pue = pue->mpGroupNext;
            }
        }
        pueBack = pueTemp;
        pueTemp = pueTemp->mpNext;
    }
    unlock();
}

void sEffectExt::removeEffect(cEfcHandle* pHandle, u32 endType) {
    if (pHandle == nullptr) {
        return;
    }
    removeEffect(pHandle, 0u, endType);
    removeEffect(pHandle, 1u, endType);
    removeEffect(pHandle, 2u, endType);
    removeEffect(pHandle, 3u, endType);
    removeEffect(pHandle, 4u, endType);
    removeEffect(pHandle, 5u, endType);
    removeEffect(pHandle, 6u, endType);
    removeEffect(pHandle, 7u, endType);
}

void sEffectExt::removeCameraEffect(cEfcHandle* pHandle, u32 endType) {
    if (pHandle == nullptr) {
        return;
    }
    removeCameraEffect(pHandle, 0u, endType);
    removeCameraEffect(pHandle, 1u, endType);
    removeCameraEffect(pHandle, 2u, endType);
    removeCameraEffect(pHandle, 3u, endType);
    removeCameraEffect(pHandle, 4u, endType);
    removeCameraEffect(pHandle, 5u, endType);
    removeCameraEffect(pHandle, 6u, endType);
    removeCameraEffect(pHandle, 7u, endType);
}

__attribute__((weak)) void sEffectExt::updateEfCamUnitList() {
    DDON_STUB("sEffectExt::updateEfCamUnitList")
    /* stub */
}

void sEffectExt::updateParentPtr() {
    const MtArray* pArray = sUnit::getInstance()->getGroupArray(sUnitExt::UG_EFFECT_UNIT);
    if (pArray != nullptr) {
        for (u32 i = 0; i < pArray->length(); i++) {
            MtObject* pUnit = pArray->at(i);
            if (pUnit != nullptr) {
                uEffectExt* pEffect = static_cast<uEffectExt*>(pUnit->cast(uEffectExt::DTI));
                if (pEffect != nullptr) {
                    pEffect->updateParentPtr();
                } else {
                    uEffect2DExt* pEffect2D = static_cast<uEffect2DExt*>(pUnit->cast(uEffect2DExt::DTI));
                    if (pEffect2D != nullptr) {
                        pEffect2D->updateParentPtr();
                    }
                }
            }
        }
    }
}

void sEffectExt::addInvalidHandle(cEfcHandle* pHandle) {
    cEfcHandle* v0_0;
    if (pHandle != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        if (mpInvalidHandle == nullptr) {
            mpInvalidHandle = pHandle;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            return;
        } else {
            v0_0 = mpInvalidHandle;
        }
    } else {
        return;
    }
    for (;;) {
        if (v0_0->mpNext != nullptr) {
            v0_0 = v0_0->mpNext;
        } else {
            break;
        }
    }
    v0_0->mpNext = pHandle;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sEffectExt::updateInvalidHandle() {
    // Approximate from the ELF
    cEfcHandle* v0_8;
    if (sMain::getInstance()->mSkip == 0) {
        if (!sMain::getInstance()->mPause) {
            if (mpInvalidHandle != nullptr) {
                v0_8 = mpInvalidHandle;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        if (mpInvalidHandle != nullptr) {
            v0_8 = mpInvalidHandle;
        } else {
            return;
        }
    }
    cEfcHandle* v1_1;
    cEfcHandle* v1_0;
    for (;;) {
        cEfcHandle* v1_7 = v0_8->mpNext;
        cUnit* t0 = v0_8->getOwner();
        if (t0 != nullptr) {
            if ((t0->mBeFlag - 1u) <= 1u) {
                if (sUnit::getInstance() != nullptr) {
                    if ((sUnit::getInstance()->mMoveLine[t0->mMoveLine].mPause & 1u) == 0) {
                        if (sUnit::getInstance()->isGroupMove(t0)) {
                            if (((t0->mBeFlag & 7u) != 2) || ((t0->mUnitAttr & 1u) != 1)) {
                                goto region_76a720;
                            } else {
                                v1_0 = nullptr;
                                v1_1 = mpInvalidHandle;
                            }
                        } else {
                            goto region_76a720;
                        }
                    } else {
                        goto region_76a720;
                    }
                } else {
                    if (((t0->mBeFlag & 7u) != 2) || ((t0->mUnitAttr & 1u) != 1)) {
                        goto region_76a720;
                    } else {
                        v1_0 = nullptr;
                        v1_1 = mpInvalidHandle;
                    }
                }
            } else {
                v1_0 = nullptr;
                v1_1 = mpInvalidHandle;
            }
        } else {
            v1_0 = nullptr;
            v1_1 = mpInvalidHandle;
        }
        for (;;) {
            if (v1_1 == nullptr) {
                break;
            } else {
                if (v0_8 == v1_1) {
                    cEfcHandle* t1 = v0_8->mpNext;
                    if (v1_0 != nullptr) {
                        v1_0->mpNext = t1;
                    } else {
                        mpInvalidHandle = t1;
                    }
                    v0_8->mpNext = nullptr;
                    delete v0_8;
                    break;
                } else {
                    v1_0 = v1_1;
                    v1_1 = v1_1->mpNext;
                }
            }
        }
        region_76a720:;
        if (v1_7 != nullptr) {
            v0_8 = v1_7;
        } else {
            break;
        }
    }
}

rVfxLightInfluence* sEffectExt::getCommonELI() {
    return mpCommonELI;
}

u32 sEffectExt::getGroundInfo(sCollision::TriangleInfo* pInfo, const MtVector3& pos, f32 len, bool enableOM) {
    MtLineSegment Seg;
    sCollision::Param HitParam(0x7fffffffu, 0x3fffffffu, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true);
    if (enableOM) {
        HitParam.setCollisionTarget(2u, 0xffffff04u, 1u, true);
    } else {
        HitParam.setCollisionTarget(2u, 0x20001014u, 1u, true);
    }
    Seg.p0 = pos;
    Seg.p1 = pos;
    Seg.p0.y += len;
    Seg.p1.y -= len;
    return static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(Seg, false, pInfo, HitParam);
}

MtQuaternion sEffectExt::calcQuat(const MtVector3& Angle, const MtQuaternion& Quat, u32 Order) {
    MtVector3 Rad = Angle;
    Rad.x = Angle.x * 0.0174532942f;
    Rad.y = Angle.y * 0.0174532942f;
    Rad.z = Angle.z * 0.0174532942f;
    MtMatrix Mat, Mat2, Mat3;
    Mat.identity();
    Mat2.identity();
    Mat3.identity();
    MtQuaternion Quat3 = MtQuaternion::Identity;
    ::setMatFromAngle(&Mat2, Rad, Order);
    Mat3.setRotateQuaternion(Quat);
    Mat.setMulMatrix(Mat2, Mat3);
    Quat3.setRotationMatrix(Mat);
    return Quat3;
}

__attribute__((weak)) cEfcHandle* sEffectExt::setEflEffectEPV(rEffectProvider::EffectElement* pEfcElement, const MtVector3& camPos, const sEffectExt::EfcParam& param, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setEflEffectEPV")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* sEffectExt::setE2dEffectEPV(rEffectProvider::EffectElement* pEfcElement, const MtVector3& camPos, const sEffectExt::EfcParam& param, uDDOModel* pOrigin) {
    DDON_STUB("sEffectExt::setE2dEffectEPV")
    return nullptr;
}

sEffectExt::cEfcCameraQuakeData sEffectExt::getCameraQuakeParam(u32 type) {
    cEfcCameraQuakeData Tbl[4] = { mECQ_N, mECQ_L, mECQ_M, mECQ_S };
    if (type >= 4) {
        return mECQ_N;
    }
    return Tbl[type];
}

__attribute__((weak)) void sEffectExt::processReduceFunc() {
    DDON_STUB("sEffectExt::processReduceFunc")
    /* stub */
}

__attribute__((weak)) uEffectExt* sEffectExt::getAbstractEffect(uEffectExt* AbstractUnit, MOVE_LINE ml, bool farFlag) {
    DDON_STUB("sEffectExt::getAbstractEffect")
    return nullptr;
}

__attribute__((weak)) void sEffectExt::processReduceStop() {
    DDON_STUB("sEffectExt::processReduceStop")
    /* stub */
}

__attribute__((weak)) MtVector3 sEffectExt::getOfsDir_setEffect(const sEffectExt::EfcParam& ProgEfcParam, const rEffectProvider::EffectParam* ResEfcParam, u32 SetType, u32 AxisType) {
    DDON_STUB("sEffectExt::getOfsDir_setEffect")
    __builtin_unreachable();
}

MtVector3 sEffectExt::getScale_setEffect(u32 SetType, u32 RelationType, const sEffectExt::EfcParam& ProgEfcParam, const rEffectProvider::EffectParam* ResEfcParam, const uDDOModel* pParent) {
    MtVector3 ret = ProgEfcParam.mScale;
    if (fabs(ret.x - 1.0f) < 1.1920929e-07f && fabs(ret.y - 1.0f) < 1.1920929e-07f && fabs(ret.z - 1.0f) < 1.1920929e-07f) {
        f32 tmpScale = ResEfcParam->getScale();
        f32 scaleAmp = ResEfcParam->getScaleAmp();
        tmpScale += scaleAmp * (MtRandom::getInstance().randomF32() * 2.0f - 1.0f);
        ret.x = tmpScale;
        ret.y = tmpScale;
        ret.z = tmpScale;
    }
    MtVector3 prtScale(1.0f, 1.0f, 1.0f);
    if (pParent != nullptr) {
        prtScale = pParent->getScale();
        if (prtScale.x == 0.0f || prtScale.y == 0.0f || prtScale.z == 0.0f) {
            prtScale.x = 1.0f;
            prtScale.y = 1.0f;
            prtScale.z = 1.0f;
        }
    }
    bool isParentScale = (ProgEfcParam.mOptionFlag & EfcParam::EFC_OPTION_PARENT_SCALE) != 0;
    if (!isParentScale && (RelationType & rEffectProvider::EFC_PRF_SCALE)) {
        isParentScale = true;
    }
    switch (SetType) {
    case rEffectProvider::EFC_SET_TYPE_CONST:
        if (!isParentScale) {
            ret = MtVector3(ret.x / prtScale.x, ret.y / prtScale.y, ret.z / prtScale.z);
        }
        break;
    case rEffectProvider::EFC_SET_TYPE_STAY:
        if (isParentScale) {
            ret = ret * prtScale;
        }
        break;
    }
    return ret;
}

u32 sEffectExt::getEffectDependerKind_setEffect_Sub(uDDOModel* pCheckModel) {
    if (pCheckModel != nullptr) {
        uDDOModel* v0_3 = pCheckModel;
        const MtDTI* v1_0;
        const MtDTI* v2_0;
        MT_CTSTR v2_1;
        uDDOModel* v4_3;
        for (;;) {
            bool t0 = v0_3->isMaster();
            if (v0_3->mIsPlayer && !!t0) {
                return 3;
            }
            if (!v0_3->mIsShlBase) {
                if ((!v0_3->mIsPlayer && !v0_3->mIsPawn) && !v0_3->mIsNpc) {
                    if (!v0_3->mIsEnemy && !v0_3->mIsHumanEnemy) {
                        if (v0_3->mIsOmModel) {
                            return 2;
                        } else {
                            const MtDTI& t2 = v0_3->getDTI();
                            MT_CTSTR v1_1 = uWeapon::DTI.mName;
                            v1_0 = &t2;
                            for (;;) {
                                if (v1_1 != v1_0->mName) {
                                    if (v1_0->mpParent != nullptr) {
                                        v1_0 = v1_0->mpParent;
                                    } else {
                                        return 0;
                                    }
                                } else {
                                    const MtDTI& t4 = v0_3->mpParent->getDTI();
                                    v2_1 = uDDOModel::DTI.mName;
                                    v2_0 = &t4;
                                    break;
                                }
                            }
                            for (;;) {
                                if (v2_1 != v2_0->mName) {
                                    if (v2_0->mpParent != nullptr) {
                                        v2_0 = v2_0->mpParent;
                                    } else {
                                        goto loop_771ee0_end;
                                    }
                                } else {
                                    v4_3 = static_cast<uDDOModel*>(v0_3->mpParent);
                                    break;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    return 4;
                }
            } else {
                v4_3 = static_cast<uShlBase*>(v0_3)->getOwner();
            }
            if (v4_3 != nullptr) {
                v0_3 = v4_3;
            } else {
                return 0;
            }
        }
        loop_771ee0_end:;
    }
    return 0;
}

__attribute__((weak)) MtQuaternion sEffectExt::getSetEffectQuat_setEffect(u32 SetType, uDDOModel* pParent, u32 RotType, u32 JointNo) {
    DDON_STUB("sEffectExt::getSetEffectQuat_setEffect")
    __builtin_unreachable();
}

void sEffectExt::getGroundInfoPos_setEffect(MtVector3* Pos, u32 SetType, MtVector3& OfsPos, u32 OptionFlag, MtQuaternion& Quat) {
    if (SetType == rEffectProvider::EFC_SET_TYPE_CONST || SetType == rEffectProvider::EFC_SET_TYPE_STAY) {
        if (OfsPos != MtVector3::Zero) {
            if (!(OptionFlag & EfcParam::EFC_OPTION_PARENT_OFSPOS_QUAT_OFF)) {
                MtMatrix Mat(MtMatrix::Identity);
                Mat.setRotateQuaternion(Quat);
                Mat.m[3] = MtVector4(*Pos, 1.0f);
                *Pos = OfsPos.transform(Mat);
            } else {
                *Pos += OfsPos;
            }
        }
    }
}

__attribute__((weak)) void sEffectExt::getGroundHitInfoTilt_setEffect(MtQuaternion* Quat, MtVector3* Dir, u32 SetType, bool LandDirEnable, u32 HitFlag, u32 AxisType, sCollision::TriangleInfo* Triangle) {
    DDON_STUB("sEffectExt::getGroundHitInfoTilt_setEffect")
    /* stub */
}

__attribute__((weak)) void sEffectExt::getDrawRotate_setEffect(MtQuaternion* Quat, MtVector3* Dir, u32 SetType, u32 AxisType, u32 Order, MtVector3& OfsDir) {
    DDON_STUB("sEffectExt::getDrawRotate_setEffect")
    /* stub */
}

__attribute__((weak)) uEffectExt* sEffectExt::setEffectSubstance_setEffect(u32 SetType, uDDOModel* pParent, rEffectList* pResource, uDDOModel* pOrigin, MtQuaternion& Quat, MtVector3& Dir, MtVector3& Pos, u32 AxisType, u32 Order, u32 GroupFlag, u32 MaterialFlag, u32 CustomFlag, MOVE_LINE MoveLine) {
    DDON_STUB("sEffectExt::setEffectSubstance_setEffect")
    return nullptr;
}

void sEffectExt::setEffectParamAfter_setEffect(u32 SetType, uEffectExt* pUnit, rEffectProvider::EffectParam* ResEfcParam, MtVector3& EfcScale, u32 LoopFrame, u32 CustomFlag, u32 relationFlag, bool IsQuakeCancel, u32 OptionFlag, u32 EffectDependerKind, const sEffectExt::EfcParam& pEfcParam) {
    switch (SetType) {
        case rEffectProvider::EFC_SET_TYPE_CONST:
        case rEffectProvider::EFC_SET_TYPE_STAY:
        case rEffectProvider::EFC_SET_TYPE_WORLD: {
            pUnit->setScale(EfcScale);
            pUnit->setDeltaTimeCoefEx(ResEfcParam->getDeltaTimeCoef());
            pUnit->setLightPriority(ResEfcParam->getLightPriority());
            u32 DdhDividMax = ResEfcParam->getAdhesionDivideMax();
            if (DdhDividMax != 0) {
                pUnit->setParticleAdhesionDivideMax(DdhDividMax);
            }
            break;
        }
        case rEffectProvider::EFC_SET_TYPE_CAMERA: {
            uEfCam* pCamEffectUnit = static_cast<uEfCam*>(pUnit->cast(uEfCam::DTI));
            if (pCamEffectUnit == nullptr) {
                if (pUnit != nullptr) {
                    pUnit->kill();
                }
                return;
            }
            pCamEffectUnit->setRepeatFlag((CustomFlag & rEffectProvider::EFC_CAM_CUSTOM_REPEAT) != 0);
            pCamEffectUnit->setYAngleFlag((CustomFlag & rEffectProvider::EFC_CAM_CUSTOM_Y_ANGLE) != 0);
            MtVector3 camOfs = ResEfcParam->getCamOfs();
            if (camOfs.z == 0.0f) {
                camOfs.z = 0.1f;
            }
            pCamEffectUnit->setCamOfs(camOfs);
            break;
        }
    }
    pUnit->setGeneralCorrectColor(ResEfcParam->getDefaultColor(), ResEfcParam->getDefaultColorRate(), ResEfcParam->getAlphaScale(), ResEfcParam->getDefaultColorMode());
    pUnit->setLoopFrame(LoopFrame);
    setEflEffectEPVSetupCustomFlag(SetType, pUnit, CustomFlag, relationFlag);
    pUnit->setQuakeCancel(IsQuakeCancel);
    pUnit->setQuakeType(ResEfcParam->getQuakeType());
    pUnit->setLanternCancel();
    pUnit->setUnitEndType(ResEfcParam->getEndType());
    pUnit->setParentTransparency((ResEfcParam->getParentRelationFlag() & 0x20) != 0);
    pUnit->setWeatherOnFlag(ResEfcParam->getWeatherOnBit());
    pUnit->setInDoorScrlEfcOn(ResEfcParam->getZoneOnBit());
    pUnit->setEventKillFlag((OptionFlag & EfcParam::EFC_OPTION_EVENT_KILL) != 0);
    setBoundaryDistance(pUnit);
    pUnit->setParentDrawModeDefault((ResEfcParam->getParentRelationFlag() & 0x40) != 0);
    pUnit->setEpvPos(ResEfcParam->getPosition());
    if (EffectDependerKind == 4 && (CustomFlag & rEffectProvider::EFC_CUSTOM_OTHERS_TRANS_OFF) == 0) {
        pUnit->setOthersTransparencyPercentage(mOthersTransparencyPercentage);
    }
    pUnit->mRDCFC.setDispCtrlFlag(pEfcParam.mDispCtrlFlag);
}

__attribute__((weak)) MtVector3 sEffectExt::calcGroundHitTiltLimit(MtVector3& Normal) {
    DDON_STUB("sEffectExt::calcGroundHitTiltLimit")
    __builtin_unreachable();
}

__attribute__((weak)) void sEffectExt::setSubPositionTgtGene(uEffectExt* pTargetUnit, MtVector3& setPos, u32 TargetGeneIdx) {
    DDON_STUB("sEffectExt::setSubPositionTgtGene")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setSubPositionAllGene(cEfcHandle* pTargetHandle, MtVector3& setPos) {
    DDON_STUB("sEffectExt::setSubPositionAllGene")
    /* stub */
}

__attribute__((weak)) void sEffectExt::setOthersTransparencyPercentage(sEffectExt::OPTION_OTHERS_EFC_TYPE type) {
    DDON_STUB("sEffectExt::setOthersTransparencyPercentage")
    /* stub */
}

__attribute__((weak)) void sEffectExt::addOnceRequestEffectTypeSuperErosionCamData(MtTypedArray<cEfcHandle>* pEffects, uEnemy* pEnemy) {
    DDON_STUB("sEffectExt::addOnceRequestEffectTypeSuperErosionCamData")
    /* stub */
}

__attribute__((weak)) void sEffectExt::relOnceRequestEffectTypeSuperErosionCamData(MtTypedArray<cEfcHandle>* pEffects, uEnemy* pEnemy) {
    DDON_STUB("sEffectExt::relOnceRequestEffectTypeSuperErosionCamData")
    /* stub */
}

bool sEffectExt::isDrawOnceRequestEffectTypeSuperErosionCamData(uEffectExt* pEffect) {
    if (pEffect != nullptr) {
        return mCRETSEC.isDraw(pEffect);
    } else {
        return false;
    }
}

MtObject* sEffectExt::MyDTI::newInstance() const {
    return new (16u) sEffectExt;
}

void sEffectExt::cStatusAilmentsTexture::createMap(const char* numPath) {
    release();
    char path[256] = {};
    strcat(path, "effect\\tex\\cm\\t_cm11_");
    strcat(path, numPath);
    createAlbedoMap(path);
    createNormalMap(path);
    createSpecularMap(path);
}

void sEffectExt::cStatusAilmentsTexture::createSpecularMap(char* defPath) {
    alignas(32) char path[256] = {};
    static const char t1[] = {0x5f, 0x4d, 0x4d, 0};
    strcat(path, defPath);
    memcpy(path + strlen(path), t1, sizeof(t1));
    if (strstr(path, "_03_") != nullptr) {
        rTexture* pTex = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(
            rTexture::DTI, path, sArchiveManager::ARC_LOAD_MODE_ONCE, false));
        if (pTex != nullptr) {
            setSpecularMap(pTex);
            pTex->release();
        }
    }
}

const MtDTI& sEffectExt::cZoneEpvStack::getDTI() const {
    return sEffectExt::cZoneEpvStack::DTI;
}

sEffectExt::cZoneEpvStack::~cZoneEpvStack() {
}

MtObject* sEffectExt::cZoneEpvStack::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cZoneEpvStack;
}

const MtDTI& sEffectExt::cZoneEffectUnitLayout::getDTI() const {
    return sEffectExt::cZoneEffectUnitLayout::DTI;
}

inline sEffectExt::cZoneEffectUnitLayout::cZoneEffectUnitLayout() {
    memset(static_cast<void*>(&mZoneLayoutNum), 0, 2052ul);
    mHandle = cZoneLayout::INVALID_HANDLE;
}

sEffectExt::cZoneEffectUnitLayout::~cZoneEffectUnitLayout() {
    for (unsigned int i0_3 = 0; i0_3 != 256; i0_3 = i0_3 + 1u) {
        if (mpZoneEffectUnit.elems[i0_3] != nullptr) {
            delete mpZoneEffectUnit.elems[i0_3];
            mpZoneEffectUnit.elems[i0_3] = nullptr;
        }
    }
    mZoneLayoutNum = 0;
    mHandle = cZoneLayout::INVALID_HANDLE;
}

__attribute__((weak)) void sEffectExt::cZoneEffectUnitLayout::initZoneEffectUnitLayout(u32 handle) {
    DDON_STUB("sEffectExt::cZoneEffectUnitLayout::initZoneEffectUnitLayout")
    /* stub */
}

__attribute__((weak)) void sEffectExt::cZoneEffectUnitLayout::updateZoneEffectUnitLayout() {
    DDON_STUB("sEffectExt::cZoneEffectUnitLayout::updateZoneEffectUnitLayout")
    /* stub */
}

MtObject* sEffectExt::cZoneEffectUnitLayout::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cZoneEffectUnitLayout;
}

const MtDTI& sEffectExt::cZoneEffectUnit::getDTI() const {
    return sEffectExt::cZoneEffectUnit::DTI;
}

sEffectExt::cZoneEffectUnit::~cZoneEffectUnit() {
    u32 i = 0;
    const MtDTI* v1_0;
    for (;;) {
        cEfcHandle* v1_9 = mpEffectHandle.elems[i];
        if (v1_9 != nullptr) {
            sEffect* v1_10 = sEffect::getInstance();
            const MtDTI& t0 = v1_9->getDTI();
            MT_CTSTR v1_1 = cEfcHandle::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    if (v1_9->getUnitType() != 3) {
                        if (v1_9->getUnitType() == 1) {
                            static_cast<sEffectExt*>(v1_10)->removeEffect2D(v1_9, 0u, 2u);
                            v1_9->mpOwner = nullptr;
                        } else {
                            if (v1_9->getUnitType() == 0) {
                                static_cast<sEffectExt*>(v1_10)->removeEffect(v1_9, 2u);
                                v1_9->mpOwner = nullptr;
                            }
                        }
                    } else {
                        static_cast<sEffectExt*>(v1_10)->removeCameraEffect(v1_9, 2u);
                        v1_9->mpOwner = nullptr;
                    }
                    break;
                }
            }
            mpEffectHandle.elems[i] = nullptr;
        }
        if ((i + 1u) != 32) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

MtObject* sEffectExt::cZoneEffectUnit::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cZoneEffectUnit;
}

const MtDTI& sEffectExt::cEfcCameraQuakeData::getDTI() const {
    return sEffectExt::cEfcCameraQuakeData::DTI;
}

MtObject* sEffectExt::cEfcCameraQuakeData::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cEfcCameraQuakeData;
}

const MtDTI& sEffectExt::cEfcCameraQuakeDataLarge::getDTI() const {
    return sEffectExt::cEfcCameraQuakeDataLarge::DTI;
}

MtObject* sEffectExt::cEfcCameraQuakeDataLarge::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cEfcCameraQuakeDataLarge;
}

const MtDTI& sEffectExt::cEfcCameraQuakeDataMiddle::getDTI() const {
    return sEffectExt::cEfcCameraQuakeDataMiddle::DTI;
}

MtObject* sEffectExt::cEfcCameraQuakeDataMiddle::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cEfcCameraQuakeDataMiddle;
}

const MtDTI& sEffectExt::cEfcCameraQuakeDataSmall::getDTI() const {
    return sEffectExt::cEfcCameraQuakeDataSmall::DTI;
}

MtObject* sEffectExt::cEfcCameraQuakeDataSmall::MyDTI::newInstance() const {
    return new (16u) sEffectExt::cEfcCameraQuakeDataSmall;
}

__attribute__((weak)) void sEffectExt::EfcParam::setLocalPos(uDDOModel* pParent, s32 jointNo, const MtVector3& pos) {
    DDON_STUB("sEffectExt::EfcParam::setLocalPos")
    /* stub */
}

inline sEffectExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::MyDTI sEffectExt::DTI("sEffectExt", &::sEffect::DTI, 2672ul, 0u, 0u);

inline sEffectExt::cEfcCameraQuakeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeData::MyDTI sEffectExt::cEfcCameraQuakeData::DTI("sEffectExt::cEfcCameraQuakeData", &::MtObject::DTI, 96ul, 0u, 0u);

inline sEffectExt::cEfcCameraQuakeDataLarge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeDataLarge::MyDTI sEffectExt::cEfcCameraQuakeDataLarge::DTI("sEffectExt::cEfcCameraQuakeDataLarge", &::sEffectExt::cEfcCameraQuakeData::DTI, 96ul, 0u, 0u);

inline sEffectExt::cEfcCameraQuakeDataMiddle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeDataMiddle::MyDTI sEffectExt::cEfcCameraQuakeDataMiddle::DTI("sEffectExt::cEfcCameraQuakeDataMiddle", &::sEffectExt::cEfcCameraQuakeData::DTI, 96ul, 0u, 0u);

inline sEffectExt::cEfcCameraQuakeDataSmall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cEfcCameraQuakeDataSmall::MyDTI sEffectExt::cEfcCameraQuakeDataSmall::DTI("sEffectExt::cEfcCameraQuakeDataSmall", &::sEffectExt::cEfcCameraQuakeData::DTI, 96ul, 0u, 0u);

inline sEffectExt::cZoneEpvStack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cZoneEpvStack::MyDTI sEffectExt::cZoneEpvStack::DTI("sEffectExt::cZoneEpvStack", &::MtObject::DTI, 24ul, 0u, 0u);

inline sEffectExt::cZoneEffectUnit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cZoneEffectUnit::MyDTI sEffectExt::cZoneEffectUnit::DTI("sEffectExt::cZoneEffectUnit", &::MtObject::DTI, 272ul, 0u, 0u);

inline sEffectExt::cZoneEffectUnitLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffectExt::cZoneEffectUnitLayout::MyDTI sEffectExt::cZoneEffectUnitLayout::DTI("sEffectExt::cZoneEffectUnitLayout", &::MtObject::DTI, 2064ul, 0u, 0u);

inline cVfxLightInfluence::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cVfxLightInfluence::MyDTI cVfxLightInfluence::DTI("cVfxLightInfluence", &::MtObject::DTI, 40ul, 0u, 0u);

inline rVfxLightInfluence::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rVfxLightInfluence::MyDTI rVfxLightInfluence::DTI("rVfxLightInfluence", &::rTbl2Base::DTI, 128ul, 0u, 0u);

template MtTypedArray<sEffectExt::cZoneEffectUnitLayout>::~MtTypedArray();

template MtTypedArray<sEffectExt::cZoneEpvStack>::~MtTypedArray();

template MtTypedArray<uEfCam>::~MtTypedArray();

template cVfxLightInfluence* rTbl2<cVfxLightInfluence>::getData(unsigned int);

template bool rTbl2<cVfxLightInfluence>::load(MtStream&);

template bool rTbl2<cVfxLightInfluence>::loadCore(MtDataReader&);

template const cVfxLightInfluence* rTbl2<cVfxLightInfluence>::getData(unsigned int) const;

template unsigned int rTbl2<cVfxLightInfluence>::getDataNum() const;

template rTbl2<cVfxLightInfluence>::~rTbl2();

