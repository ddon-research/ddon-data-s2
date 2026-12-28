// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uShlBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitGeom.h"
#include "cHitNode.h"
#include "cObjHitCache.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpJob04.h"
#include "cpJob06.h"
#include "cpLockOn.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpVibration.h"
#include "cpWorkRate.h"
#include "cpjob10.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlBase.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rEffectProvider.h"
#include "../../XFramework/rModel.h"
#include "rObjCollision.h"
#include "rShlParamList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sAIPawnSys.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sControlManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sGeneralPoint.h"
#include "sPlayerManager.h"
#include "../../XFramework/sResource.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uShlStick.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamBase::DTI)->memFree(p_addr);
}

MtObject* uShlBase::MyDTI::newInstance() const {
    return new (16u) uShlBase;
}

MtObject* cShlParamBase::MyDTI::newInstance() const {
    return new (16u) cShlParamBase;
}

const cShlParamBase* uShlBase::getShlParam() const {
    return mpShlParam2;
}

uShlBase::uShlBase() : mRoutine(0), mInitWait(0.0f), mAtkAdjustUniqueId(0), mpParent(nullptr), mpOwner(nullptr), mShlId(nShlBase::SHL_ID_NONE), mOwnerSignal(0), mOwnerSignalWait(0.0f), mInitParamScale(1.0f), mprEpv(nullptr), mprSE(nullptr), mpEnchantOwner(nullptr), mElement(1), mTimer(0.0f), dieFrameRate(1.0f), mDamage(0.0f), mDamageCameraReqFrame(-1.0f), mDamageLimit(0.0f), mIsBreakSlaveSync(false), mInitPos(0.0f), mInterPos(MtVector3::Zero), mRotSpeed(0.0f), mLRotation(0.0f), mMoveMat(MtMatrix::Identity), mTargetUId(0), mLockOnIndex(-1), mTargetPos(0.0f), mpParentTarget(nullptr), mIsTargetParent(false), mParentJoint(-1), mParentLocalMat(MtMatrix::Identity), mMaterialFlag(0), mLandMaterialFlag(0), mWallEffAttr(0), mpEfcHandle(nullptr), mHitResultFlag(0), mHitEfctFlag(0), mHitPos(0.0f), mHitNormal(0.0f), mHitJoint(-1), mHitJointMat(MtMatrix::Identity), mHitRegionId(0), mpHitTarget(nullptr), mpHitTargetObjMdl(nullptr), mpAtkNode(nullptr), mpNoticeNode(nullptr), mIsCreateColOnce(false), mIsNoticeOnce(false), mNoticeTime(0.0f), mpOnlyTarget(nullptr), mpNoHitTarget(nullptr), mHitOption(0), mFriendCategory(1), mIsPlEmFlip(false), mIsEffectFinish(false), mIsRequestLoopStopSE(false), mIsCameraOff(false), mIsCameraOffNever(false), mIsInherit(false), mIsKillReq(false), mIsKillWait(false), mIsCreateDamageShl(false), mDamageShlIntervalTime(0.0f), mExCollisionFlag(0), mExCollisionPos(0.0f), mLookPos(0.0f), mAngleOffset(0.0f), mWorldOffset(0.0f), mParentPosOld(0.0f), mFree00(0), mCreateSeqNo(-1), mExtendDieDist(0.0f), mExtendCriDist(0.0f), mExtendDieTime(0.0f), mOwnerInitAct(0), mIsSkipShotEffect(false), mParamGroup(-1), mParamIndex(-1), mpShlParam2(nullptr), mpEfctParamTbl(nullptr), mpSEParamTbl(nullptr) {
    mIsShlBase = true;
    for (u32 i = 0; i < MAX_HIT_UNIT; i++) {
        mpHitUnits[i] = nullptr;
        mHitUnitTimer[i] = -1.0f;
        mHitCount[i] = 0;
    }
    for (u32 i = 0; i < 8u; i++) {
        mCheckInEfcCtrl[i].uId = 0xFFFFu;
        mCheckInEfcCtrl[i].clearTimer = 0.0f;
    }
    for (u32 i = 0; i < 8u; i++) {
        mCheckInSeCtrl[i].uId = 0xFFFFu;
        mCheckInSeCtrl[i].clearTimer = 0.0f;
    }
}

uShlBase::~uShlBase() {
}

__attribute__((weak)) void uShlBase::createComponent() {
    DDON_STUB("uShlBase::createComponent")
    /* stub */
}

void uShlBase::setupComponentPtr() {
    this->uDDOModel::setupComponentPtr();
}

__attribute__((weak)) void uShlBase::setup() {
    DDON_STUB("uShlBase::setup")
    /* stub */
}

void uShlBase::requestKill() {
    if (!isEnable()) {
        return;
    } else {
        if ((getShlParamBase()->shlOption & 16u) != 0) {
            if (!isMaster()) {
                if (mpCtrl == nullptr) {
                    mIsKillReq = true;
                }
                if (cContextInterface::isShlKillSync(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter)) {
                    mIsKillReq = true;
                }
                if (mpParent != nullptr) {
                    if (mpOwner != nullptr) {
                        return;
                    }
                }
            }
        }
    }
    mIsKillReq = true;
}

void uShlBase::setAngle(const MtVector3& main, const MtVector3& up, const MtVector3& up2, nShlBase::SHL_AXIS axis) {
    if (main.lengthSq() <= FLT_EPSILON) {
        return;
    }
    MtVector3 vec(main);
    if (axis & 0x1000) {
        vec = -main;
        axis = static_cast<nShlBase::SHL_AXIS>(axis & ~0x1000);
    }
    bool isCalc = true;
    switch (axis) {
    case nShlBase::SHL_AXIS_XY:
        isCalc = nDDOMath::calcRotateVectorXY(mMoveMat, vec, up, up2, MtVector3::Zero);
        break;
    case nShlBase::SHL_AXIS_XZ:
    case nShlBase::SHL_AXIS_ZX:
        isCalc = nDDOMath::calcRotateVectorXZ(mMoveMat, vec, up, up2, MtVector3::Zero);
        break;
    case nShlBase::SHL_AXIS_YX:
        isCalc = nDDOMath::calcRotateVectorYX(mMoveMat, vec, up, up2, MtVector3::Zero);
        break;
    case nShlBase::SHL_AXIS_YZ:
        isCalc = nDDOMath::calcRotateVectorYZ(mMoveMat, vec, up, up2, MtVector3::Zero);
        break;
    case nShlBase::SHL_AXIS_ZY:
        isCalc = nDDOMath::calcRotateVectorZY(mMoveMat, vec, up, up2, MtVector3::Zero);
        break;
    default:
        break;
    }
    if (isCalc == false) {
        mMoveMat = MtMatrix::Identity;
    }
    MtMatrix mat;
    mat.setRotateXYZ(mLRotation);
    mLRotation += mRotSpeed * getDeltaTime();
    mat = mat * mMoveMat;
    mQuat.setRotationMatrix(mat);
    setFinalQuat(mQuat, 3.14159274f);
}

void uShlBase::setCollision() {
    if (mpParent != nullptr) {
        if (mpOwner != nullptr) {
            goto region_cc43fe;
        }
    }
    if (mIsCreateColOnce) {
        getObjCollisionPtr()->killNode(0u, static_cast<u32>(mCreateSeqNo));
    }
    region_cc43fe:;
    if (mpOwner == nullptr) {
        return;
    } else {
        if (getObjCollisionPtr()->mpResource[0] == nullptr) {
            return;
        } else {
            if (!getObjCollisionPtr()->mpResource[0]->cResource::isUsage()) {
                return;
            } else {
                u32 t0 = getCollisionIndex();
                const s32* v2_0;
                const s32* v2_1;
                const s32* v2_2;
                if (t0 != 2) {
                    if (t0 == 1) {
                        v2_0 = &getShlParamBase()->at_1;
                        v2_1 = &getShlParamBase()->seq_1;
                        v2_2 = &getShlParamBase()->shared_uid_1;
                    } else {
                        v2_0 = &getShlParamBase()->at_0;
                        v2_1 = &getShlParamBase()->seq_0;
                        v2_2 = &getShlParamBase()->shared_uid_0;
                    }
                } else {
                    v2_0 = &getShlParamBase()->at_2;
                    v2_1 = &getShlParamBase()->seq_2;
                    v2_2 = &getShlParamBase()->shared_uid_2;
                }
                s32 v3_9 = *v2_1;
                if (v3_9 != -1) {
                    s32 v3_10 = *v2_2;
                    if ((*v2_0) != -1) {
                        if (mpAtkNode != nullptr) {
                            mpAtkNode->setAttackParamFromAttackNo(static_cast<u32>(*v2_0));
                        }
                    }
                    setCollisionSub(v3_9, 0, 0, v3_10);
                }
                return;
            }
        }
    }
}

void uShlBase::kill() {
    if (mpOwner != nullptr) {
        setFinishEfct();
    }
    if (mShotReqInfo.isNotifyDelete()) {
        if (mpOwner != nullptr) {
            mpOwner->notifyDeleteShell(mShotReqInfo.getWork());
        }
    }
    mLockOnTarget = nullptr;
    requestLoopStopSE();
    MtVector3 finishSePos(mPos);
    uCoord* pParent = uCoord::getParent();
    if (pParent != nullptr) {
        finishSePos = pParent->mPos;
    }
    requestSE(getShlParam()->seNoFinish, finishSePos);
    requestShlVibration(2);
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4);
        mpEfcHandle = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEnchantEfcHandle, 1);
    if (mprEpv != nullptr) {
        mprEpv->release();
        mprEpv = nullptr;
    }
    if (mprSE != nullptr) {
        mprSE->release();
        mprSE = nullptr;
    }
    mpAtkNode = nullptr;
    getObjCollisionPtr()->mGripAttackOnly.clear();
    uControl* pCtrl = getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->disconnectModel(false);
        pCtrl->kill();
    }
    uDDOModel::kill();
}

void uShlBase::setFinishEfct() {
    if (mprEpv != nullptr && getShlParamBase()->epvNoFinish >= 0) {
        if ((mpOwner == nullptr || mpOwner->mIsPlayer ||
             (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) == 0) &&
            !mIsEffectFinish) {
            sEffectExt::EfcParam param;
            if ((getShlParamBase()->efOption & cShlParamBase::EO_FINISH_CONST) != 0) {
                param.setParent((getShlParamBase()->efOption & cShlParamBase::EO_PARENT_OWNER) != 0 ? mpOwner : this, -1);
            } else {
                param.setPos(mPos);
                MtVector3 angle = getAngle();
                angle.x *= 57.2957763671875f;
                angle.y *= 57.2957763671875f;
                angle.z *= 57.2957763671875f;
                param.setAngle(angle);
            }
            uDDOModel* pOrigin = this;
            if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
                pOrigin = mpOwner;
            }
            param.setMaterialFlag(mMaterialFlag);
            param.setScale(mScale);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
                mprEpv, getShlParamBase()->epvIndex, getShlParamBase()->epvNoFinish, param, pOrigin);
            mIsEffectFinish = true;
        }
    }
}

void uShlBase::requestLoopStopSE() {
    rSoundRequest* v0_3 = getSeResource();
    s32 v0_0;
    s32 v0_4;
    unsigned int v1_0;
    sSound* v1_3;
    if (v0_3 != nullptr) {
        if (mIsRequestLoopStopSE) {
            return;
        } else {
            v0_0 = getShlParamBase()->seNoLoopStop;
            if ((getShlParamBase()->seOption & 64u) != 0) {
                requestSE(v0_0, static_cast<uCoord*>(mpOwner));
                goto region_cc4a72;
            } else {
                if (v0_0 <= -1) {
                    goto region_cc4a72;
                } else {
                    v0_4 = getShlParamBase()->seLoopJoint;
                    if (mpOwner != nullptr) {
                        if ((getShlParamBase()->getGroupParam()->seOption & 1u) != 0) {
                            if (mpOwner->mIsEnemy) {
                                v1_0 = v0_0 + 100;
                                v1_3 = sSound::getInstance();
                                goto region_cc4a65;
                            }
                        }
                    }
                }
            }
        }
    } else {
        return;
    }
    v1_0 = v0_0;
    v1_3 = sSound::getInstance();
    region_cc4a65:;
    static_cast<sSoundExt*>(v1_3)->requestSeEx(v0_3, v1_0, static_cast<MtObject*>(this), static_cast<const uCoord*>(this), v0_4);
    region_cc4a72:;
    mIsRequestLoopStopSE = true;
    if ((getShlParamBase()->seOption & 5u) != 0) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 100u, static_cast<MtObject*>(this), static_cast<const uCoord*>(this), -1);
    }
}

void uShlBase::requestSE(s32 reqNo, const MtVector3& pos) {
    if (this->mprSE == nullptr || reqNo < 0) {
        return;
    }
    if (this->mpOwner != nullptr && (this->getShlParam()->getGroupParam()->seOption & 1) != 0 && this->mpOwner->isEnemy()) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mprSE, static_cast<u32>(reqNo + 100), this, pos);
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mprSE, static_cast<u32>(reqNo), this, pos);
}

void uShlBase::requestShlVibration(u32 type) {
    s32 reqNo = -1;
    bool isDistance = false;
    switch (type) {
    case VIB_TYPE_SHOT:
        if (getShlParam()->padVibOption & cShlParamBase::SVO_MYPLAYER_ONLY_SHOT) {
            if (mpOwner == nullptr || !mpOwner->isMyPlayer()) {
                return;
            }
            if (mpOwner == nullptr) {
                return;
            }
        }
        reqNo = getShlParam()->padVib;
        if (getShlParam()->padVibOption & cShlParamBase::SVO_SHOT_VIB_DISTANCE) {
            isDistance = true;
        }
        break;
    case VIB_TYPE_HIT:
        if (getShlParam()->padVibOption & cShlParamBase::SVO_MYPLAYER_ONLY_HIT) {
            if (mpOwner == nullptr || !mpOwner->isMyPlayer()) {
                return;
            }
            if (mpOwner == nullptr) {
                return;
            }
        }
        reqNo = getShlParam()->padVibHit;
        if (getShlParam()->padVibOption & cShlParamBase::SVO_HIT_VIB_DISTANCE) {
            isDistance = true;
        }
        break;
    case VIB_TYPE_END:
        if (getShlParam()->padVibOption & cShlParamBase::SVO_MYPLAYER_ONLY_END) {
            if (mpOwner == nullptr || !mpOwner->isMyPlayer()) {
                return;
            }
            if (mpOwner == nullptr) {
                return;
            }
        }
        reqNo = getShlParam()->padVibEnd;
        if (getShlParam()->padVibOption & cShlParamBase::SVO_END_VIB_DISTANCE) {
            isDistance = true;
        }
        break;
    }
    if (reqNo >= 0) {
        if (mpOwner != nullptr && mpOwner->isCharacter()) {
            uCharacter* pChar = static_cast<uCharacter*>(mpOwner);
            if (pChar->mpVibration != nullptr) {
                if (pChar->isHuman()) {
                    if (isDistance) {
                        pChar->mpVibration->reqVibrationPos(0, reqNo, getWorldPos(), 255);
                    } else {
                        pChar->mpVibration->reqVibration(0, reqNo, 255);
                    }
                } else if (pChar->isEnemy()) {
                    if (getShlParam()->padVibOption & cShlParamBase::SVO_USE_PLAYER_RES) {
                        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
                        if (pPl != nullptr && pPl->mpVibration != nullptr) {
                            if (isDistance) {
                                pPl->mpVibration->reqVibrationPos(0, reqNo, getWorldPos(), 255);
                            } else {
                                pPl->mpVibration->reqVibration(0, reqNo, 255);
                            }
                        }
                    } else {
                        if (isDistance) {
                            pChar->mpVibration->reqVibrationPos(0, reqNo, getWorldPos(), 255);
                        } else {
                            pChar->mpVibration->reqVibration(0, reqNo, 255);
                        }
                    }
                }
            }
        }
    }
}

void uShlBase::requestCmnCastSE(s32 no) {
}

void uShlBase::updatePtr() {
    this->uDDOModel::updatePtr();
    if (mpParent != nullptr) {
        if (!mpParent->isEnable()) {
            mpParent = nullptr;
        }
    }
    if (mpOwner != nullptr) {
        if (!mpOwner->isEnable()) {
            mpOwner = nullptr;
        }
    }
    if (mpHitTarget != nullptr) {
        if (!mpHitTarget->isEnable()) {
            mpHitTarget = nullptr;
        }
    }
    if (mpHitTargetObjMdl != nullptr) {
        if (!mpHitTargetObjMdl->isEnable()) {
            mpHitTargetObjMdl = nullptr;
        }
    }
    if (mpOnlyTarget != nullptr) {
        if (!mpOnlyTarget->isEnable()) {
            mpOnlyTarget = nullptr;
        }
    }
    if (mpNoHitTarget != nullptr) {
        if (!mpNoHitTarget->isEnable()) {
            mpNoHitTarget = nullptr;
        }
    }
    if (mpParentTarget != nullptr) {
        if (!mpParentTarget->isEnable()) {
            mpParentTarget = nullptr;
        }
    }
    if (mpEnchantOwner != nullptr) {
        if (!mpEnchantOwner->isEnable()) {
            mpEnchantOwner = nullptr;
        }
    }
    mStickObjCtrl.nShlStick::cStickObjectCtrl::updatePtr();
    if (mpHitUnits[0] != nullptr) {
        if ((mpHitUnits[0]->mBeFlag - 1u) > 1u) {
            mpHitUnits[0] = nullptr;
            mHitUnitTimer[0] = -1.0f;
            mHitCount[0] = 0;
        }
    }
    if (mpHitUnits[1] != nullptr) {
        if ((mpHitUnits[1]->mBeFlag - 1u) > 1u) {
            mpHitUnits[1] = nullptr;
            mHitUnitTimer[1] = -1.0f;
            mHitCount[1] = 0;
        }
    }
    if (mpHitUnits[2] != nullptr) {
        if ((mpHitUnits[2]->mBeFlag - 1u) > 1u) {
            mpHitUnits[2] = nullptr;
            mHitUnitTimer[2] = -1.0f;
            mHitCount[2] = 0;
        }
    }
    if (mpHitUnits[3] != nullptr) {
        if ((mpHitUnits[3]->mBeFlag - 1u) > 1u) {
            mpHitUnits[3] = nullptr;
            mHitUnitTimer[3] = -1.0f;
            mHitCount[3] = 0;
        }
    }
    if (mpHitUnits[4] != nullptr) {
        if ((mpHitUnits[4]->mBeFlag - 1u) > 1u) {
            mpHitUnits[4] = nullptr;
            mHitUnitTimer[4] = -1.0f;
            mHitCount[4] = 0;
        }
    }
    if (mpHitUnits[5] != nullptr) {
        if ((mpHitUnits[5]->mBeFlag - 1u) > 1u) {
            mpHitUnits[5] = nullptr;
            mHitUnitTimer[5] = -1.0f;
            mHitCount[5] = 0;
        }
    }
    if (mpHitUnits[6] != nullptr) {
        if ((mpHitUnits[6]->mBeFlag - 1u) > 1u) {
            mpHitUnits[6] = nullptr;
            mHitUnitTimer[6] = -1.0f;
            mHitCount[6] = 0;
        }
    }
    if (mpHitUnits[7] != nullptr) {
        if ((mpHitUnits[7]->mBeFlag - 1u) > 1u) {
            mpHitUnits[7] = nullptr;
            mHitUnitTimer[7] = -1.0f;
            mHitCount[7] = 0;
        }
    }
}

void uShlBase::updateEfcHandle() {
    uDDOModel::updateEfcHandle();
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtr(&mpEfcHandle);
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEnchantEfcHandle);
}

void uShlBase::before() {
    mIsCreateDamageShl = false;
}

__attribute__((weak)) void uShlBase::update() {
    DDON_STUB("uShlBase::update")
    /* stub */
}

void uShlBase::setHitMark(const MtVector3& pos, f32 scale) {
    if (mprEpv == nullptr || getShlParam()->epvNoHit < 0) {
        return;
    }
    if (mpOwner && !mpOwner->isPlayer() && (getShlParam()->efOption & cShlParamBase::EO_PL_ONLY)) {
        return;
    }
    sEffectExt::EfcParam param;
    if (getShlParam()->efOption & cShlParamBase::EO_HIT_CONST) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(pos);
    }
    param.setScale(scale);
    switch (getShlParam()->hitMarkType) {
    case cShlParamBase::HIT_MARK_TYPE_INV_MOVE:
        param.setDir(mMoveVelocity.normalizeFast() * -1.0f, 6);
        break;
    case cShlParamBase::HIT_MARK_TYPE_AXIS_Y:
        param.setDir(MtVector3::AxisY, 6);
        break;
    case cShlParamBase::HIT_MARK_TYPE_HIT_NORMAL:
        param.setDir(mHitNormal, 6);
        break;
    case cShlParamBase::HIT_MARK_TYPE_LAND_NORMAL_MOVE: {
        MtMatrix mat;
        if (nDDOMath::calcRotateVectorYZ(mat, mHitNormal, mShlMoveDir, MtVector3::AxisZ, MtVector3::Zero)) {
            param.setAngle(mat.eulerAngleXYZ());
        }
        break;
    }
    default:
        break;
    }
    param.setMaterialFlag(mMaterialFlag);
    uDDOModel* pOrigin = this;
    if (getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) {
        pOrigin = mpOwner;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), getEpvIndex(), getShlParam()->epvNoHit, param, pOrigin);
}

void uShlBase::requestHitSE() {
    s32 v0_1;
    rSoundRequest* pRes;
    sSound* v0_3;
    s32 v1_1;
    sSound* v1_3;
    s32 v2_1;
    rSoundRequest* v2_2;
    if (getShlParamBase()->seHitResType == cShlParamBase::RESOURCE_TYPE_JOB_SHARE) {
        if (static_cast<sSoundExt*>(sSound::getInstance())->getShlJobShareResource() != nullptr) {
            if (getShlParamBase()->seNoHit > -1) {
                if (mpOwner == nullptr) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mprSE, static_cast<u32>(getShlParamBase()->seNoHit), static_cast<MtObject*>(this), mHitPos);
                    return;
                } else {
                    if ((getShlParamBase()->getGroupParam()->seOption & 1u) != 0) {
                        if (mpOwner->mIsEnemy) {
                            v0_1 = getShlParamBase()->seNoHit;
                            pRes = static_cast<sSoundExt*>(sSound::getInstance())->getShlJobShareResource();
                            v0_3 = sSound::getInstance();
                            goto region_cc6534;
                        }
                    }
                    v1_1 = getShlParamBase()->seNoHit;
                    pRes = static_cast<sSoundExt*>(sSound::getInstance())->getShlJobShareResource();
                    v1_3 = sSound::getInstance();
                    goto region_cc6537;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        v2_2 = getSeResource();
        if (v2_2 != nullptr) {
            v2_1 = getShlParamBase()->seNoHit;
            if (v2_1 <= -1) {
                return;
            } else {
                if (mpOwner == nullptr) {
                    goto region_cc6540;
                } else {
                    if ((getShlParamBase()->getGroupParam()->seOption & 1u) == 0) {
                        goto region_cc6540;
                    } else {
                        if (!mpOwner->mIsEnemy) {
                            goto region_cc6540;
                        } else {
                            v0_1 = v2_1;
                            pRes = v2_2;
                            v0_3 = sSound::getInstance();
                        }
                    }
                }
            }
        } else {
            return;
        }
    }
    region_cc6534:;
    v1_1 = v0_1 + 100;
    v1_3 = v0_3;
    region_cc6537:;
    static_cast<sSoundExt*>(v1_3)->requestSeEx(pRes, static_cast<u32>(v1_1), static_cast<MtObject*>(this), mHitPos);
    return;
    region_cc6540:;
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(v2_2, static_cast<u32>(v2_1), static_cast<MtObject*>(this), mHitPos);
}

__attribute__((weak)) uShlBase* uShlBase::createNextShl(u32 index, u32 shotSts, bool isNow) {
    DDON_STUB("uShlBase::createNextShl")
    return nullptr;
}

void uShlBase::setMuzzle(const MtVector3& dir, const MtVector3& pos, f32 scale) {
    if (mprEpv != nullptr && getShlParamBase()->epvNoShot >= 0) {
        uDDOModel* pOrigin = mpOwner;
        if ((pOrigin == nullptr || pOrigin->mIsPlayer ||
             (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) == 0) &&
            !mIsSkipShotEffect) {
            sEffectExt::EfcParam param;
            if ((getShlParamBase()->efOption & cShlParamBase::EO_SHOT_CONST) != 0) {
                param.setParent((getShlParamBase()->efOption & cShlParamBase::EO_PARENT_OWNER) != 0 ? pOrigin : this, -1);
            } else {
                param.setPos(pos);
            }
            param.setDir(dir, 6u);
            param.setScale(scale);
            if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) == 0) {
                pOrigin = this;
            }
            param.setMaterialFlag(mMaterialFlag);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
                mprEpv, getShlParamBase()->epvIndex, getShlParamBase()->epvNoShot, param, pOrigin);
        }
    }
}

void uShlBase::requestLoopSE() {
    if (getSeResource() == nullptr) {
        return;
    }
    if (getShlParam()->seOption & cShlParamBase::SEO_SHOT_LOOP_OWNER) {
        requestSE(getShlParam()->seNoLoop, mpOwner);
    } else {
        requestSE(getShlParam()->seNoLoop, this, getShlParam()->seLoopJoint);
    }
    if (getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_LOOP_LV1) {
        s32 elementSe = -1;
        switch (mElement) {
        case 2:
            elementSe = 111;
            break;
        case 3:
            elementSe = 121;
            break;
        case 4:
            elementSe = 131;
            break;
        case 5:
            elementSe = 141;
            break;
        case 6:
            elementSe = 151;
            break;
        default:
            elementSe = 101;
            break;
        }
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), elementSe, this, this, -1);
    }
    if (getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_LOOP_LV2) {
        s32 elementSe = -1;
        switch (mElement) {
        case 2:
            elementSe = 211;
            break;
        case 3:
            elementSe = 221;
            break;
        case 4:
            elementSe = 231;
            break;
        case 5:
            elementSe = 241;
            break;
        case 6:
            elementSe = 251;
            break;
        default:
            elementSe = 201;
            break;
        }
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), elementSe, this, this, -1);
    }
}

void uShlBase::initSub() {
}

void uShlBase::updateSub() {
}

void uShlBase::after() {
    setCollision();
    setNoticeCollision();
}

void uShlBase::setNoticeCollision() {
    if (getShlParam()->noticeType <= 0) {
        return;
    }
    if (mpNoticeNode != nullptr) {
        if (mIsNoticeOnce) {
            MtCapsule cap;
            cHitGeom* pGeom = static_cast<cHitGeom*>(mpNoticeNode->mGeomArray[0]);
            if (pGeom != nullptr && pGeom->mpSrcGeom != nullptr && pGeom->mpSrcGeom->mShape == 1) {
                cap.r = pGeom->mpSrcGeom->mRadius;
                cap.p0 = mPos;
                cap.p1 = mPos + mShlMoveDir.normalizeFast() * 700.0f;
                mpNoticeNode->setCapsule(0, cap);
            }
        }
        if (getShlParam()->noticeTime >= 0.0f) {
            if (mNoticeTime > getShlParam()->noticeTime) {
                getObjCollisionPtr()->killNode(mpNoticeNode);
                mpNoticeNode = nullptr;
            }
            mNoticeTime += mDeltaTime;
        }
    } else if (!mIsNoticeOnce) {
        mIsNoticeOnce = true;
        mpNoticeNode = getObjCollisionPtr()->createNodeFromIndex(1, getShlParam()->noticeType, false, 0xffffffff);
        if (mpNoticeNode != nullptr) {
            cHitGeom* pGeom = static_cast<cHitGeom*>(mpNoticeNode->mGeomArray[0]);
            if (pGeom != nullptr && pGeom->mpSrcGeom != nullptr && pGeom->mpSrcGeom->mShape == 1) {
                MtCapsule cap;
                f32 length = pGeom->mpSrcGeom->mOffset1.z;
                cap.r = pGeom->mpSrcGeom->mRadius;
                cap.p0 = mPos;
                cap.p1 = mPos + mShlMoveDir.normalizeFast() * length;
                mpNoticeNode->setCapsule(0, cap);
            }
        }
    }
}

void uShlBase::setMaster(bool is_master) {
    if (mpOwner != nullptr) {
        this->uDDOModel::setMaster(mpOwner->isMaster());
    } else {
        this->uDDOModel::setMaster(false);
    }
}

void uShlBase::updateMatrix() {
    updateLocalMatrix();
    updateWorldMatrix();
}

void uShlBase::sync() {
    this->uDDOModel::sync();
}

void uShlBase::moveAfter() {
    this->uDDOModel::moveAfter();
    if (getShlParamBase()->dmgShlNo > 0) {
        if (mDamageShlIntervalTime > 0.0f) {
            mDamageShlIntervalTime = mDamageShlIntervalTime - mDeltaTime;
        }
        if (mIsCreateDamageShl) {
            mIsCreateDamageShl = false;
            createNextShl(static_cast<u32>(getShlParamBase()->dmgShlNo), 0u, false);
            mDamageShlIntervalTime = getShlParamBase()->dmgShlInterval;
        }
    }
    if (!mIsKillReq) {
        return;
    }
    mIsKillReq = false;
    kill();
}

bool uShlBase::isCollisionWall(sCollision::TriangleInfo& info, const MtVector3& pos, const MtVector3& posOld, u32* intercect) {
    if ((pos - posOld).lengthSq() > 1.1920929e-07f) {
        MtLineSegment ls;
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, 0, true);
        ls.p0 = posOld;
        ls.p1 = pos;
        param.setCollisionTarget(2, 0x20000101, 1, true);
        u32 inter = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param);
        if (inter != 0) {
            mLandMaterialFlag = static_cast<sEffectExt*>(sEffect::getInstance())->getEffectAttributeBit(&info);
            mWallEffAttr = info.getUserAttribute(0);
            mHitPos = info.hit_pos;
            if (intercect != nullptr) {
                *intercect = inter;
            }
            return true;
        }
    }
    return false;
}

void uShlBase::setShotCoord(const MtVector3& pos, const MtVector3& dir) {
    if (getShlParamBase() == nullptr) {
        return;
    }
    mPos.x = pos.x;
    mPos.y = pos.y;
    mPos.z = pos.z;
    mPos.pad_ = 0.0f;
    mShlMoveDir.x = dir.x;
    mShlMoveDir.y = dir.y;
    mShlMoveDir.z = dir.z;
    mShlMoveDir.pad_ = 0.0f;
    mLookPos.x = mPos.x;
    mLookPos.y = mPos.y;
    mLookPos.z = mPos.z;
    mLookPos.pad_ = 0.0f;
    setAngle(dir, MtVector3::AxisY, MtVector3::AxisZ, getShlParamBase()->getShlAxis());
}

void uShlBase::setShotCoord(const MtVector3& pos, const MtVector3& dir, const MtMatrix& mat) {
    if (mpShlParam2 == nullptr) {
        return;
    }
    mPos.x = pos.x;
    mPos.y = pos.y;
    mPos.z = pos.z;
    mPos.pad_ = 0.0f;
    mShlMoveDir.x = dir.x;
    mShlMoveDir.y = dir.y;
    mShlMoveDir.z = dir.z;
    mShlMoveDir.pad_ = 0.0f;
    mLookPos.x = mPos.x;
    mLookPos.y = mPos.y;
    mLookPos.z = mPos.z;
    mLookPos.pad_ = 0.0f;
    setAngle(mat);
}

void uShlBase::setAngle(const MtMatrix& mat) {
    MtMatrix matW(mat);
    MtMatrix mat2;
    mat2.setRotateXYZ(mLRotation);
    mLRotation += mRotSpeed * getDeltaTime();
    mat2 = mat2 * matW;
    mQuat.setRotationMatrix(mat2);
}

MtVector3 uShlBase::getMatMainDir() const {
    MtVector3 vec(mWmat.m[getMatIndexMain(getShlParam()->getShlAxis())]);
    if ((getShlParam()->getShlAxis() & 0x1000) != 0) {
        vec = -vec;
    }
    return vec;
}

bool uShlBase::isShlOption(u32 flag) const {
    if (getShlParamBase() != nullptr) {
        return (flag & getShlParamBase()->shlOption) != 0;
    } else {
        return false;
    }
}

s32 uShlBase::getEpvIndex() const {
    return getShlParamBase()->epvIndex;
}

uDDOModel* uShlBase::getEfctParent() {
    if ((getShlParamBase()->efOption & 1u) != 0) {
        return mpOwner;
    } else {
        return this;
    }
}

void uShlBase::setShlEfct() {
    if (mprEpv != nullptr && getShlParamBase()->epvNoShl >= 0) {
        uDDOModel* pOrigin = mpOwner;
        if (pOrigin == nullptr || pOrigin->mIsPlayer ||
            (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) == 0) {
            sEffectExt::EfcParam param;
            if ((getShlParamBase()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
                param.setParent((getShlParamBase()->efOption & cShlParamBase::EO_PARENT_OWNER) != 0 ? pOrigin : this, -1);
            } else {
                param.setPos(mPos);
            }
            if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) == 0) {
                pOrigin = this;
            }
            param.setMaterialFlag(mMaterialFlag);
            mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
                mprEpv, getShlParamBase()->epvIndex, getShlParamBase()->epvNoShl, param, pOrigin);
        }
    }
}

void uShlBase::requestShotSE() {
    if (getSeResource() == nullptr) {
        return;
    }
    if (mIsSkipShotEffect) {
        return;
    }
    if (getShlParam()->seOption & cShlParamBase::SEO_SHOT_OWNER) {
        requestSE(getShlParam()->seNoShot, mpOwner);
    } else {
        requestSE(getShlParam()->seNoShot, this, getShlParam()->seLoopJoint);
    }
    if (getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_SHOT_LV1) {
        s32 elementSe = -1;
        switch (mElement) {
        case 2:
            elementSe = 101;
            break;
        case 3:
            elementSe = 102;
            break;
        case 4:
            elementSe = 103;
            break;
        case 5:
            elementSe = 104;
            break;
        case 6:
            elementSe = 105;
            break;
        default:
            elementSe = 100;
            break;
        }
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getEnchantResource(), elementSe, this, mPos);
    } else if (getShlParam()->seOption & cShlParamBase::SEO_ADD_ELEMENT_SHOT_LV2) {
        s32 elementSe = -1;
        switch (mElement) {
        case 2:
            elementSe = 201;
            break;
        case 3:
            elementSe = 202;
            break;
        case 4:
            elementSe = 203;
            break;
        case 5:
            elementSe = 204;
            break;
        case 6:
            elementSe = 205;
            break;
        default:
            elementSe = 200;
            break;
        }
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getEnchantResource(), elementSe, this, mPos);
    }
}

__attribute__((weak)) void uShlBase::requestSE(s32 reqNo, uCoord* pCoord) {
    if (this->mprSE == nullptr || reqNo < 0) {
        return;
    }
    if (this->mpOwner != nullptr && (this->getShlParam()->getGroupParam()->seOption & 1) != 0 && this->mpOwner->isEnemy()) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mprSE, static_cast<u32>(reqNo + 100), this, pCoord, -1);
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mprSE, static_cast<u32>(reqNo), this, pCoord, -1);
}

void uShlBase::requestSE(s32 reqNo, uCoord* pCoord, s32 joint) {
    if (this->mprSE == nullptr || reqNo < 0) {
        return;
    }
    if (this->mpOwner != nullptr && (this->getShlParam()->getGroupParam()->seOption & 1) != 0 && this->mpOwner->isEnemy()) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mprSE, static_cast<u32>(reqNo + 100), this, pCoord, joint);
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mprSE, static_cast<u32>(reqNo), this, pCoord, joint);
}

void uShlBase::requestSE(rSoundRequest* pRes, s32 reqNo, const MtVector3& pos) {
    if (pRes == nullptr || reqNo < 0) {
        return;
    }
    if (this->mpOwner != nullptr) {
        if ((this->getShlParam()->getGroupParam()->seOption & 1) != 0 && this->mpOwner->isEnemy()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, static_cast<u32>(reqNo + 100), this, pos);
        } else {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, static_cast<u32>(reqNo), this, pos);
        }
    } else {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mprSE, static_cast<u32>(reqNo), this, pos);
    }
}

void uShlBase::setCollisionSub(s32 seqNo, s32 groupNo, s32 attackNo, s32 shared_uid) {
    if (mCreateSeqNo == seqNo) {
        return;
    }
    if (mIsCreateColOnce) {
        getObjCollisionPtr()->killNode(0u, static_cast<u32>(mCreateSeqNo));
    }
    mIsCreateColOnce = true;
    mCreateSeqNo = seqNo;
    mInterPos.x = mOldPos.x;
    mInterPos.y = mOldPos.y;
    mInterPos.z = mOldPos.z;
    mInterPos.pad_ = 0.0f;
    if (shared_uid > -1) {
        mpAtkNode = getObjCollisionPtr()->createNodeFromIndex(0u, seqNo, false, getObjCollisionPtr()->getSharedUID(static_cast<unsigned int>(shared_uid)));
    } else {
        mpAtkNode = getObjCollisionPtr()->createNodeFromIndex(0u, seqNo, false, 0xFFFFFFFFu);
    }
}

u32 uShlBase::getCollisionIndex() const {
    if (getShlParamBase()->colTimer_0 > mTimer) {
        return 0;
    } else {
        if (getShlParamBase()->colTimer_1 > mTimer) {
            return 1;
        } else {
            return 2;
        }
    }
}

bool uShlBase::callbackRegistInterPolateGeom(MtVector3& oldPos, const MtVector3& currentPos, f32 radius, const cHitGeom* pGeom) {
    return false;
}

void uShlBase::callbackAttack(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkNode == nullptr) {
        return;
    }
    if (getShlParam()->shlOption & 0x800u) {
        if (pHitInfo->mpDfdModel->isShlBase()) {
            uShlBase* pShl = static_cast<uShlBase*>(pHitInfo->mpDfdModel);
            if (getShlParam()->noHitShlID == pShl->mShlId) {
                return;
            }
        }
    }
    if (getShlParam()->shlOption & 0x100u) {
        if (pHitInfo->mpDfdModel->isShlBase() || pHitInfo->mpDfdModel->isOmModel()) {
            return;
        }
    }
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpOwner);
        pHm->searchCorepoint(pHitInfo);
    }
    if (pHitInfo->getAttackParam()->mAttackID == 5) {
        if (!pHitInfo->mpDfdModel->isEnemy()) {
            return;
        }
        uEnemy* pEm = static_cast<uEnemy*>(pHitInfo->mpDfdModel);
        if (!pEm->isCategoryActive(nEnemy::EM_CATEGORY_ZOMBIE)) {
            return;
        }
    }
    if (mpOwner != nullptr && mpOwner->isMyPlayer()) {
        const cAttackParam* pAtkRes = pHitInfo->mpAtkNode != nullptr ? pHitInfo->mpAtkNode->getAttackParam() : nullptr;
        if (pAtkRes != nullptr && pAtkRes->mAttackID == 4) {
            static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(10u, 6u, mpOwner->getPos());
            uHuman* pHm = static_cast<uHuman*>(mpOwner);
            if (pHm->mpVibration != nullptr) {
                pHm->mpVibration->reqVibration(0u, 1u, 255u);
            }
        }
    }
    if (!canHitObj(pHitInfo->mpDfdModel)) {
        return;
    }
    pHitInfo->mAtkAdjustUniqueId = getAtkAdjustUniqueId();
    s32 empty = -1;
    for (s32 i = 0; i < MAX_HIT_UNIT; i++) {
        if (mpHitUnits[i] == pHitInfo->mpDfdModel) {
            return;
        }
        if (empty < 0 && mpHitUnits[i] == nullptr) {
            empty = i;
        }
    }
    if (pHitInfo->mpDfdModel->isShlBase()) {
        uShlBase* pshl = static_cast<uShlBase*>(pHitInfo->mpDfdModel);
        if (!pshl->getShlParam()->isBreak || pshl->mDamage < 1.0f) {
            mHitPos = pHitInfo->mHitPos;
            mHitEfctFlag = 1u;
        }
    } else {
        mHitResultFlag |= 1u;
        mHitPos = pHitInfo->mHitPos;
        mHitEfctFlag = 1u;
    }
    if ((getShlParam()->shlOption & 0x100u) && mpOwner->isMaster() && !mStickObjCtrl.mIsCalcOnce) {
        mStickObjCtrl.mIsCalcOnce = true;
        mStickObjCtrl.findStickCapsule(pHitInfo->mpDfdModel, pHitInfo->mHitPos);
        MtVector3 Normal;
        MtMatrix m;
        if (mStickObjCtrl.calcHitPos(mStickObjCtrl.mCapsule, mPos, &mStickObjCtrl.mStickPos, &Normal, 0.0f)) {
            mStickObjCtrl.mCapsule.p0 = mStickObjCtrl.mOffset0;
            mStickObjCtrl.mCapsule.p1 = mStickObjCtrl.mOffset1;
            nDDOMath::calcRotateVectorZY(m, -Normal, MtVector3::AxisY);
            mStickObjCtrl.mTgtQuat.setRotationMatrix(m);
            setPos(mStickObjCtrl.mStickPos);
            setFinalQuat(mStickObjCtrl.mTgtQuat, -1.0f);
            MtVector3 worldPos(mStickObjCtrl.mStickPos);
            MtMatrix mat = pHitInfo->mpDfdModel->getWorldMatrix(mStickObjCtrl.mJoint0);
            mat = mat.inverse();
            MtVector3 offset = worldPos.transformCoord(mat);
            mStickObjCtrl.mOffset0 = offset;
        }
    }
    if (mpOwner != nullptr && mpOwner->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        if (pHu->getJob() == nHuman::JOB_ID_10) {
            u16 nodeID = pHitInfo->mpAtkNode->getCollNode()->mNodeID;
            if (nodeID == 28) {
                pHu->mpJob10->reqAttackChargeSpirit(pHitInfo);
            }
        }
    }
    sAIPawnSys::getInstance()->setPawnOwnerTarget(mpOwner, pHitInfo->mpDfdModel);
    if (mpOwner != nullptr && mpOwner->isMyPlayer() && pHitInfo->mpDfdModel->isEnemy()) {
        uHuman* pHu = static_cast<uHuman*>(mpOwner);
        nHuman::JOB_ENUM id = pHu->getJob();
        switch (id) {
        case nHuman::JOB_ID_03:
            if (getShlParam()->shlID == nShlBase::SHL_ID_JOB03_NML_01) {
                nDDOUtility::requestOnTutorialFlg(11);
            }
            if (getShlParam()->shlID == nShlBase::SHL_ID_JOB03_NML_02) {
                nDDOUtility::requestOnTutorialFlg(12);
            }
            break;
        case nHuman::JOB_ID_04:
            if (pHu->mpJob04 != nullptr) {
                pHu->mpJob04->shlHitCountTutorialFlg(getShlParam()->shlID);
            }
            break;
        case nHuman::JOB_ID_06:
            if (pHu->mpJob06 != nullptr) {
                pHu->mpJob06->shlHitCountTutorialFlg(getShlParam()->shlID);
            }
            break;
        default:
            break;
        }
        if (getShlParam()->shlID == nShlBase::SHL_ID_JOB05_NML_01) {
            nDDOUtility::requestOnTutorialFlg(25);
        }
        if (getShlParam()->shlID == nShlBase::SHL_ID_JOB08_NML_01) {
            nDDOUtility::requestOnTutorialFlg(35);
        }
    }
}

void uShlBase::callbackAttackTest(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackAttackTest(pHitInfo);
    uHuman* pHm = static_cast<uHuman*>(mpOwner);
    if (pHm != nullptr) {
        if (pHm->uDDOModel::mIsHuman) {
            pHm->searchCorepoint(pHitInfo);
            if ((getShlParamBase()->shlOption & 4096u) != 0) {
                pHm->callbackAttackTest_ShlNotify(pHitInfo);
            }
        }
    }
    if ((getShlParamBase()->seOption & 32u) != 0) {
        if (!mIsKillReq) {
            mHitPos.x = pHitInfo->mHitPos.x;
            mHitPos.y = pHitInfo->mHitPos.y;
            mHitPos.z = pHitInfo->mHitPos.z;
            mHitPos.pad_ = 0.0f;
            requestHitSE();
        }
    }
    mHitResultFlag = mHitResultFlag | 16u;
}

void uShlBase::callbackDamage(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkModel != nullptr) {
        const cAttackParam* pAtkPar = pHitInfo->mpAtkNode->getAttackParam();
        bool isSkip = false;
        if (getShlParam()->isAtkFlgKibakuNoHit && pAtkPar != nullptr) {
            if (pAtkPar->mFlag3 & (1ul << 23)) {
                isSkip = true;
            }
        }
        if (!isSkip && pAtkPar != nullptr) {
            if (pAtkPar->mAttackID != 5) {
                if ((getShlParam()->damageAttr & cShlParamBase::SHL_DAMAGE_ATTR_PHYSICAL) && pAtkPar->mPhysAttackRate > 0.0f) {
                    addShlDamage(pHitInfo);
                }
                if ((getShlParam()->damageAttr & cShlParamBase::SHL_DAMAGE_ATTR_MAGIC) && pAtkPar->mMgcAttackRate > 0.0f) {
                    addShlDamage(pHitInfo);
                }
            }
        }
    }
    if (mDamage > 0.0f && mpOwner != nullptr && mpOwner->isMyPlayer()) {
        if (pHitInfo->mpDfdNode->getCollNode()->mNodeID == 10) {
            if (pHitInfo->mpAtkModel != nullptr) {
                if (pHitInfo->mpAtkModel->isMyPlayer()) {
                    nDDOUtility::requestOnTutorialFlg(13);
                }
                if (pHitInfo->mpAtkModel->isShlBase()) {
                    uShlBase* pShl = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
                    if (pShl->getOwner() != nullptr && pShl->getOwner()->isMyPlayer()) {
                        nDDOUtility::requestOnTutorialFlg(13);
                    }
                }
            }
        }
    }
    if (getShlParam()->shlID == nShlBase::SHL_ID_JOB09_AVOID_ALCHEMY) {
        if (mpOwner != nullptr && mpOwner->isMyPlayer() && pHitInfo->mpAtkModel != nullptr && pHitInfo->mpAtkModel->isEnemy()) {
            nDDOUtility::requestOnTutorialFlg(95);
        }
    }
}

void uShlBase::addShlDamage(cHitInfo* pHitInfo) {
    const cShlParamBase* v0_1 = getShlParamBase();
    u32 v0_0 = v0_1->shlOption;
    if (((v0_0 >> 8) & 4u) != 0) {
        if (pHitInfo->mpAtkModel != nullptr) {
            if (pHitInfo->mpAtkModel->mIsShlBase) {
                if (static_cast<unsigned int>(v0_1->noDamageShlID) == (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pHitInfo->mpAtkModel) + 9352))) {
                    return;
                }
            }
        }
    }
    if (v0_1->dmgShlNo > 0) {
        if (0.0f >= mDamageShlIntervalTime) {
            mIsCreateDamageShl = true;
        }
    }
    if ((v0_0 & 16u) == 0) {
        executeAddDamage();
        return;
    }
    uDDOModel* v3_3;
    if (pHitInfo->mpAtkModel != nullptr) {
        if (!pHitInfo->mpAtkModel->mIsShlBase) {
            v3_3 = pHitInfo->mpAtkModel;
        } else {
            if (static_cast<uShlBase*>(pHitInfo->mpAtkModel)->getOwner() != nullptr) {
                v3_3 = static_cast<uShlBase*>(pHitInfo->mpAtkModel)->getOwner();
            } else {
                return;
            }
        }
    } else {
        return;
    }
    if (v3_3->isMaster()) {
        executeAddDamage();
        return;
    }
}

void uShlBase::executeAddDamage() {
    mDamage = mDamage + 1.0f;
}

void uShlBase::callbackCheck(cHitInfo* pHitInfo) {
    uDDOModel::callbackCheck(pHitInfo);
    
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    
    if (getShlParam()->epvNoCheckIn >= 0) {
        u32 uid = pHitInfo->mpDfdModel->getUnitParam();
        u32 emptyIndex = 0xffff;
        for (u32 i = 0; i < SHL_CHECK_IN_EFC_MAX; i++) {
            if (emptyIndex == 0xffff && mCheckInEfcCtrl[i].uId == 0xffff) {
                emptyIndex = i;
            }
            if (mCheckInEfcCtrl[i].uId == uid) {
                mCheckInEfcCtrl[i].clearTimer = getShlParam()->epvCheckInterval;
                return;
            }
        }
        if (emptyIndex != 0xffff) {
            mCheckInEfcCtrl[emptyIndex].uId = uid;
            mCheckInEfcCtrl[emptyIndex].clearTimer = getShlParam()->epvCheckInterval;
    
            sEffectExt::EfcParam param;
            uDDOModel* pOrigin = this;
            if (getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) {
                pOrigin = mpOwner;
            }
            if (pHitInfo->mHitPos != MtVector3::Zero) {
                param.setPos(pHitInfo->mHitPos);
            } else {
                param.setPos(pOrigin->mPos);
            }
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), getEpvIndex(), getShlParam()->epvNoCheckIn, param, pOrigin);
        }
    }
    
    if (getShlParam()->seNoCheckIn >= 0) {
        u32 uid = pHitInfo->mpDfdModel->getUnitParam();
        u32 emptyIndex = 0xffff;
        for (u32 i = 0; i < SHL_CHECK_IN_SE_MAX; i++) {
            if (emptyIndex == 0xffff && mCheckInSeCtrl[i].uId == 0xffff) {
                emptyIndex = i;
            }
            if (mCheckInSeCtrl[i].uId == uid) {
                mCheckInSeCtrl[i].clearTimer = getShlParam()->seCheckInterval;
                return;
            }
        }
        if (emptyIndex != 0xffff) {
            mCheckInSeCtrl[emptyIndex].uId = uid;
            mCheckInSeCtrl[emptyIndex].clearTimer = getShlParam()->seCheckInterval;
            uDDOModel* pOrigin = this;
            if (getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) {
                pOrigin = mpOwner;
            }
            requestSE(getShlParam()->seNoCheckIn, pOrigin);
        }
    }
}

void uShlBase::callbackHeal(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackHeal(pHitInfo);
    pHitInfo->mAtkAdjustUniqueId = getAtkAdjustUniqueId();
    mHitResultFlag = mHitResultFlag | 1u;
    mHitPos.x = pHitInfo->mHitPos.x;
    mHitPos.y = pHitInfo->mHitPos.y;
    mHitPos.z = pHitInfo->mHitPos.z;
    mHitPos.pad_ = 0.0f;
    mHitEfctFlag = 1;
    uDDOModel* t0 = mpOwner;
    if (t0 == nullptr) {
        return;
    }
    if (t0->isMaster()) {
        if (t0->mIsPlayer) {
            if (getShlParamBase()->shlID == nShlBase::SHL_ID_JOB08_NML_02) {
                nDDOUtility::requestOnTutorialFlg(37);
                uDDOModel* t1 = mpOwner;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        if (pHitInfo->mpDfdModel->mIsNpc) {
                            uHuman* pHu = static_cast<uHuman*>(mpOwner);
                            if (pHu->mpContextPlayerInfo != nullptr) {
                                if (pHu->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                                    if (pHu->mpJob04 != nullptr) {
                                        pHu->mpJob04->shlHitCountTutorialFlg(static_cast<s32>(getShlParamBase()->shlID));
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                uDDOModel* t1 = mpOwner;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        if (pHitInfo->mpDfdModel->mIsNpc) {
                            uHuman* pHu = static_cast<uHuman*>(mpOwner);
                            if (pHu->mpContextPlayerInfo != nullptr) {
                                if (pHu->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                                    if (pHu->mpJob04 != nullptr) {
                                        pHu->mpJob04->shlHitCountTutorialFlg(static_cast<s32>(getShlParamBase()->shlID));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            uDDOModel* t1 = mpOwner;
            if (t1->isMaster()) {
                if (t1->mIsPlayer) {
                    if (pHitInfo->mpDfdModel->mIsNpc) {
                        uHuman* pHu = static_cast<uHuman*>(mpOwner);
                        if (pHu->mpContextPlayerInfo != nullptr) {
                            if (pHu->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                                if (pHu->mpJob04 != nullptr) {
                                    pHu->mpJob04->shlHitCountTutorialFlg(static_cast<s32>(getShlParamBase()->shlID));
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        uDDOModel* t1 = mpOwner;
        if (t1->isMaster()) {
            if (t1->mIsPlayer) {
                if (pHitInfo->mpDfdModel->mIsNpc) {
                    uHuman* pHu = static_cast<uHuman*>(mpOwner);
                    if (pHu->mpContextPlayerInfo != nullptr) {
                        if (pHu->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                            if (pHu->mpJob04 != nullptr) {
                                pHu->mpJob04->shlHitCountTutorialFlg(static_cast<s32>(getShlParamBase()->shlID));
                            }
                        }
                    }
                }
            }
        }
    }
}

void uShlBase::callbackGuarded(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackGuarded(pHitInfo);
    mHitResultFlag = mHitResultFlag | 8u;
    mHitPos = pHitInfo->mHitPos;
    mHitEfctFlag = 1;
}

f32 uShlBase::homingPos(MtVector3& moveVec, const MtVector3& targetPos, f32 rad) {
    MtVector3 targetVec = targetPos - mPos;
    targetVec = targetVec.normalize();
    return homingDir(moveVec, targetVec, rad);
}

f32 uShlBase::homingDir(MtVector3& moveVec, const MtVector3& targetVec, f32 rad) {
    if (targetVec.lengthSq() <= 0.001f) {
        return 0.0f;
    }
    MtVector3 nowVec = moveVec.normalize();
    f32 targetRad = nDDOMath::calcAngle(nowVec, targetVec);
    if (targetRad < 0.01f) {
        return 0.0f;
    }
    if (targetRad > rad) {
        targetRad = rad;
    }
    MtVector3 Ty = nowVec.outerProduct(targetVec);
    if (Ty.lengthSq() < 1.1920929e-07f) {
        Ty = MtVector3::AxisY;
    }
    MtMatrix mat;
    mat.setRotateAxis(Ty, targetRad);
    MtVector3 moveVecHoge = moveVec.transformNormal(mat);
    if (moveVecHoge.normalize().lengthSq() >= 0.001f) {
        moveVec = moveVecHoge.normalizeFast();
        return targetRad;
    }
    return 0.0f;
}

void uShlBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uDDOModel::applyWorldOffset(offset, absolute_offset);
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
    mInitPos.x = offset.x + mInitPos.x;
    mInitPos.y = offset.y + mInitPos.y;
    mInitPos.z = offset.z + mInitPos.z;
    mHitPos.x = offset.x + mHitPos.x;
    mHitPos.y = offset.y + mHitPos.y;
    mHitPos.z = offset.z + mHitPos.z;
    mLookPos.x = offset.x + mLookPos.x;
    mLookPos.y = offset.y + mLookPos.y;
    mLookPos.z = offset.z + mLookPos.z;
    mWorldOffset.x = offset.x + mWorldOffset.x;
    mWorldOffset.y = offset.y + mWorldOffset.y;
    mWorldOffset.z = offset.z + mWorldOffset.z;
}

f32 uShlBase::calcSpeed(f32 spd, f32 accel, f32 max, f32 deltaTime) {
    if (accel > 0.0f) {
        if ((spd + (accel * deltaTime)) > max) {
            return max;
        } else {
            return spd + (accel * deltaTime);
        }
    } else {
        if (0.0f > accel) {
            if (max > (spd + (accel * deltaTime))) {
                return max;
            } else {
                return spd + (accel * deltaTime);
            }
        } else {
            return spd;
        }
    }
}

cEfcHandle* uShlBase::setEffect(s32 epvNo) {
    if (epvNo < 0) {
        return nullptr;
    }
    
    uDDOModel* pOrigin = mpOwner;
    if (pOrigin != nullptr && !pOrigin->mIsPlayer &&
        (mpShlParam2->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return nullptr;
    }
    
    sEffectExt::EfcParam param;
    param.setParent(this, -1);
    pOrigin = (mpShlParam2->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0 ? pOrigin : this;
    param.setMaterialFlag(mMaterialFlag);
    param.setOptionFlag(sEffectExt::EfcParam::EFC_OPTION_EVENT_OFF);
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
        mprEpv, mpShlParam2->epvIndex, epvNo, param, pOrigin);
}

cEfcHandle* uShlBase::setEffect(s32 epvNo, const MtVector3& pos) {
    if (epvNo < 0) {
        return nullptr;
    }
    
    uDDOModel* pOrigin = mpOwner;
    if (pOrigin != nullptr && !pOrigin->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return nullptr;
    }
    
    sEffectExt::EfcParam param;
    param.setPos(pos);
    pOrigin = (getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0 ? pOrigin : this;
    param.setMaterialFlag(mMaterialFlag);
    param.setOptionFlag(sEffectExt::EfcParam::EFC_OPTION_EVENT_OFF);
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
        mprEpv, getShlParamBase()->epvIndex, epvNo, param, pOrigin);
}

cEfcHandle* uShlBase::setEffect(s32 epvNo, sEffectExt::EfcParam& param) {
    if (epvNo < 0) {
        return nullptr;
    }
    if (mpOwner != nullptr && !mpOwner->isPlayer() && (getShlParam()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return nullptr;
    }
    uDDOModel* pOrigin = this;
    if ((getShlParam()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setOptionFlag(param.mOptionFlag | sEffectExt::EfcParam::EFC_OPTION_EVENT_OFF);
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(getEpvResource(), getEpvIndex(), epvNo, param, pOrigin);
}

void uShlBase::inheritParent(uShlBase* pParent) {
    mIsInherit = true;
    if (getObjCollisionPtr() == nullptr) {
        return;
    }
    if (pParent == nullptr) {
        return;
    }
    if (pParent->getObjCollisionPtr() == nullptr) {
        return;
    }
    getObjCollisionPtr()->copySharedUID(pParent->getObjCollisionPtr());
}

nShlBase::LIMIT_ID uShlBase::getLimitID() const {
    if (getShlParamBase() != nullptr) {
        return getShlParamBase()->limitID;
    } else {
        return nShlBase::LIMIT_ID_NONE;
    }
}

const MtVector3& uShlBase::getTargetPos() const {
    return mTargetPos;
}

void uShlBase::adjustDirToTarget(const cGeneralPoint* pTarget, const MtVector3& initVec, f32 rate) {
    if (pTarget == nullptr) {
        return;
    }
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    MtVector3 targetVec = pTarget->mPos - mPos;
    if (targetVec.length() < 1.1920929e-07f) {
        return;
    }
    targetVec = targetVec.normalizeFast();
    targetVec = MtVector3::lerp(initVec, targetVec, rate);
    if (targetVec.length() > 1.1920929e-07f) {
        u32 indexUp = getMatIndexUp(getShlParam()->getShlAxis());
        setAngle(targetVec, MtVector3(mMoveMat.m[indexUp]), MtVector3(mMoveMat.m[indexUp]), getShlParam()->getShlAxis());
    }
}

void uShlBase::adjustDirToMove() {
    MtVector3 vec = mPos - mOldPos;
    const u32 indexUp = (getShlParamBase()->getShlAxis() & 0xfu) <= 2u
        ? (getShlParamBase()->getShlAxis() & 0xfu) : 2u;
    const u32 indexSub = indexUp;
    MtVector3 t1;
    t1.x = mMoveMat.m[indexUp].x;
    t1.y = mMoveMat.m[indexUp].y;
    t1.z = mMoveMat.m[indexUp].z;
    t1.pad_ = mMoveMat.m[indexUp].w;
    MtVector3 t2;
    t2.x = mMoveMat.m[indexSub].x;
    t2.y = mMoveMat.m[indexSub].y;
    t2.z = mMoveMat.m[indexSub].z;
    t2.pad_ = mMoveMat.m[indexSub].w;
    setAngle(vec, t1, t2, getShlParamBase()->getShlAxis());
}

cShlParamBase::cShlParamBase() {
    axis = static_cast<nShlBase::SHL_AXIS>(33);
    shlSetType = static_cast<SET_TYPE>(0);
    groundCkHeight = 3e+02f;
    groundOfs = 0.0f;
    isNoUseScale = false;
    rotSpd = MtVector3(0.0f, 0.0f, 0.0f);
    scale = 1.0f;
    initWaitFrame = -1.0f;
    camResType = static_cast<CAM_RES_TYPE>(0);
    cameraNo = -1;
    limitID = static_cast<nShlBase::LIMIT_ID>(-1);
    shlID = static_cast<nShlBase::SHL_ID>(0);
    shlOption = 8192u;
    isTimeDie = false;
    noDamageShlID = static_cast<nShlBase::SHL_ID>(0);
    noHitShlID = static_cast<nShlBase::SHL_ID>(0);
    shlAbilityOption = 0u;
    shlDeleteBit = 0u;
    dieFrame = 1.5e+02f;
    shlNoDie = -1;
    findGroundHeight = 1e+02f;
    dieFramePutTypeEx = 0.0f;
    isBreak = false;
    shlNoBreak = -1;
    dmgShlNo = -1;
    dmgShlInterval = 3e+01f;
    damageAttr = 1u;
    isUseHitGroup = false;
    hitGroup = 0u;
    isAtkFlgKibakuNoHit = false;
    isShotWallCheck = false;
    shotWallJnt = 0;
    changeActToDieFrame = -1.0f;
    seq_0 = -1;
    at_0 = -1;
    shared_uid_0 = -1;
    colTimer_0 = 5e+02f;
    seq_1 = -1;
    at_1 = -1;
    shared_uid_1 = -1;
    colTimer_1 = 1e+03f;
    seq_2 = -1;
    at_2 = -1;
    shared_uid_2 = -1;
    noticeType = static_cast<nShlBase::NOTICE_SHL_ID>(0);
    noticeTime = -1.0f;
    maxHitCount = -1;
    isMaxHitDie = false;
    colCustomId = -1;
    criticalBit = 0;
    epvResType = static_cast<RESOURCE_TYPE>(3);
    epvIndex = 0;
    epvNoCheckIn = -1;
    epvNoHit = -1;
    epvNoFinish = -1;
    epvNoShot = -1;
    epvNoShl = -1;
    epvCheckInterval = 0.0f;
    hitMarkType = static_cast<HIT_MARK_TYPE>(0);
    efOption = 20u;
    padVib = -1;
    padVibHit = -1;
    padVibEnd = -1;
    padVibOption = 0u;
    seResType = static_cast<RESOURCE_TYPE>(3);
    seHitResType = static_cast<RESOURCE_TYPE>(3);
    seNoLoop = -1;
    seNoLoopStop = -1;
    seNoShot = -1;
    seNoHit = -1;
    seLoopJoint = 0;
    seNoFinish = -1;
    seNoCheckIn = -1;
    seCheckInterval = 0.0f;
    seOption = 0u;
    isUseModel = false;
    modelDrawMode = 1u;
    groundCkUnderHeight = 3e+03f;
    pGroupParam = nullptr;
}

void cShlParamBase::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "axis", reinterpret_cast<s32*>(&axis), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlSetType", reinterpret_cast<s32*>(&shlSetType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "groundCkHeight", &groundCkHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "groundCkUnderHeight", &groundCkUnderHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "groundOfs", &groundOfs, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "initWaitFrame", &initWaitFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "camResType", reinterpret_cast<s32*>(&camResType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "cameraNo", &cameraNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlID", reinterpret_cast<s32*>(&shlID), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "limitID", reinterpret_cast<s32*>(&limitID), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "rotSpd", &rotSpd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isNoUseScale", &isNoUseScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scale", &scale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlOption", &shlOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlAbilityOption", &shlAbilityOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isTimeDie", &isTimeDie, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dieFrame", &dieFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNoDie", &shlNoDie, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlDeleteBit", &shlDeleteBit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "noDamageShlID", reinterpret_cast<s32*>(&noDamageShlID), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "noHitShlID", reinterpret_cast<s32*>(&noHitShlID), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dieFramePutTypeEx", &dieFramePutTypeEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "findGroundHeight", &findGroundHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "changeActToDieFrame", &changeActToDieFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isBreak", &isBreak, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNoBreak", &shlNoBreak, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dmgShlNo", &dmgShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "dmgShlInterval", &dmgShlInterval, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "damageAttr", &damageAttr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isUseHitGroup", &isUseHitGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitGroup", &hitGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isAtkFlgKibakuNoHit", &isAtkFlgKibakuNoHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isShotWallCheck", &isShotWallCheck, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shotWallJnt", &shotWallJnt, 0u, 0u);
    createPropertyCollision(s);
    createPropertyEffect(s);
    createPropertySE(s);
    createPropertyModel(s);
}

void cShlParamBase::createPropertyCollision(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "seq_0", &seq_0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "at_0", &at_0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shared_uid_0", &shared_uid_0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "colTimer_0", &colTimer_0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seq_1", &seq_1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "at_1", &at_1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shared_uid_1", &shared_uid_1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "colTimer_1", &colTimer_1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seq_2", &seq_2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "at_2", &at_2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shared_uid_2", &shared_uid_2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "noticeType", reinterpret_cast<s32*>(&noticeType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "noticeTime", &noticeTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "maxHitCount", &maxHitCount, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isMaxHitDie", &isMaxHitDie, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "colCustomId", &colCustomId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "criticalBit", &criticalBit, 0u, 0u);
}

void cShlParamBase::createPropertyEffect(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "epvResType", reinterpret_cast<s32*>(&epvResType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvIndex", &epvIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoShot", &epvNoShot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoShl", &epvNoShl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoHit", &epvNoHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoFinish", &epvNoFinish, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "hitMarkType", reinterpret_cast<s32*>(&hitMarkType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoCheckIn", &epvNoCheckIn, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "epvCheckInterval", &epvCheckInterval, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "efOption", &efOption, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "padVib", &padVib, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "padVibHit", &padVibHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "padVibEnd", &padVibEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "padVibOption", &padVibOption, 0u, 0u);
}

void cShlParamBase::createPropertySE(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "seResType", reinterpret_cast<s32*>(&seResType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seHitResType", reinterpret_cast<s32*>(&seHitResType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoShot", &seNoShot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoHit", &seNoHit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoop", &seNoLoop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoopStop", &seNoLoopStop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seLoopJoint", &seLoopJoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoFinish", &seNoFinish, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoCheckIn", &seNoCheckIn, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seCheckInterval", &seCheckInterval, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seOption", &seOption, 0u, 0u);
}

void cShlParamBase::createPropertyModel(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "isUseModel", &isUseModel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "modelResPath", &modelResPath, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "modelDrawMode", &modelDrawMode, 0u, 0u);
}

const MtDTI& uShlBase::getDTI() const {
    return uShlBase::DTI;
}

u32 uShlBase::getHitLightToModel() {
    return 1;
}

void uShlBase::calcMoveVector(MtVector3& vec, s32 joint) {
    f32 t0 = mPos.y;
    f32 t1 = mOldPos.y;
    f32 t2 = mPos.z;
    f32 t3 = mOldPos.z;
    vec.x = mPos.x - mOldPos.x;
    vec.y = t0 - t1;
    vec.z = t2 - t3;
    vec.pad_ = 0.0f;
}

bool uShlBase::isOwnerCatch() const {
    return false;
}

const MtDTI& cShlParamBase::getDTI() const {
    return cShlParamBase::DTI;
}

MtDTI& cShlParamBase::getShlDTI() const {
    return uShlBase::DTI;
}

void cShlParamBase::copy(const cShlParamBase* pParam) {
    axis = pParam->axis;
    shlSetType = pParam->shlSetType;
    groundCkHeight = pParam->groundCkHeight;
    groundOfs = pParam->groundOfs;
    isTimeDie = pParam->isTimeDie;
    dieFrame = pParam->dieFrame;
    dieFramePutTypeEx = pParam->dieFramePutTypeEx;
    rotSpd = pParam->rotSpd;
    isNoUseScale = pParam->isNoUseScale;
    scale = pParam->scale;
    initWaitFrame = pParam->initWaitFrame;
    camResType = pParam->camResType;
    cameraNo = pParam->cameraNo;
    limitID = pParam->limitID;
    shlID = pParam->shlID;
    shlOption = pParam->shlOption;
    shlAbilityOption = pParam->shlAbilityOption;
    shlDeleteBit = pParam->shlDeleteBit;
    shlNoDie = pParam->shlNoDie;
    findGroundHeight = pParam->findGroundHeight;
    noDamageShlID = pParam->noDamageShlID;
    noHitShlID = pParam->noHitShlID;
    isBreak = pParam->isBreak;
    shlNoBreak = pParam->shlNoBreak;
    isShotWallCheck = pParam->isShotWallCheck;
    shotWallJnt = pParam->shotWallJnt;
    dmgShlInterval = pParam->dmgShlInterval;
    dmgShlNo = pParam->dmgShlNo;
    damageAttr = pParam->damageAttr;
    isUseHitGroup = pParam->isUseHitGroup;
    hitGroup = pParam->hitGroup;
    isAtkFlgKibakuNoHit = pParam->isAtkFlgKibakuNoHit;
    seq_0 = pParam->seq_0;
    at_0 = pParam->at_0;
    shared_uid_0 = pParam->shared_uid_0;
    colTimer_0 = pParam->colTimer_0;
    seq_1 = pParam->seq_1;
    at_1 = pParam->at_1;
    shared_uid_1 = pParam->shared_uid_1;
    colTimer_1 = pParam->colTimer_1;
    seq_2 = pParam->seq_2;
    at_2 = pParam->at_2;
    shared_uid_2 = pParam->shared_uid_2;
    noticeType = pParam->noticeType;
    noticeTime = pParam->noticeTime;
    maxHitCount = pParam->maxHitCount;
    isMaxHitDie = pParam->isMaxHitDie;
    colCustomId = pParam->colCustomId;
    criticalBit = pParam->criticalBit;
    epvResType = pParam->epvResType;
    epvIndex = pParam->epvIndex;
    epvNoShot = pParam->epvNoShot;
    epvNoShl = pParam->epvNoShl;
    epvNoHit = pParam->epvNoHit;
    epvNoFinish = pParam->epvNoFinish;
    hitMarkType = pParam->hitMarkType;
    epvNoCheckIn = pParam->epvNoCheckIn;
    epvCheckInterval = pParam->epvCheckInterval;
    efOption = pParam->efOption;
    padVib = pParam->padVib;
    padVibHit = pParam->padVibHit;
    padVibEnd = pParam->padVibEnd;
    padVibOption = pParam->padVibOption;
    seResType = pParam->seResType;
    seHitResType = pParam->seHitResType;
    seNoShot = pParam->seNoShot;
    seNoHit = pParam->seNoHit;
    seNoLoop = pParam->seNoLoop;
    seNoLoopStop = pParam->seNoLoopStop;
    seLoopJoint = pParam->seLoopJoint;
    seNoFinish = pParam->seNoFinish;
    seNoCheckIn = pParam->seNoCheckIn;
    seCheckInterval = pParam->seCheckInterval;
    seOption = pParam->seOption;
    isUseModel = pParam->isUseModel;
    modelResPath = pParam->modelResPath;
    modelDrawMode = pParam->modelDrawMode;
    changeActToDieFrame = pParam->changeActToDieFrame;
    groundCkUnderHeight = pParam->groundCkUnderHeight;
}

inline uShlBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlBase::MyDTI uShlBase::DTI("uShlBase", &::uDDOModel::DTI, 10928ul, 0u, 0u);

inline cShlParamBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamBase::MyDTI cShlParamBase::DTI("cShlParamBase", &::MtObject::DTI, 352ul, 0u, 0u);

