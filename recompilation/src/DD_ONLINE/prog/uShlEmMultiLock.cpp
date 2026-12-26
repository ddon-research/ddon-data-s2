// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uShlEmMultiLock.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cEvaluation.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpAISensor.h"
#include "cpComponent.h"
#include "cpOcdCtrl.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "res_ptr.h"
#include "sSetManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#include "uShlGenerator.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamMultiLock::getDTI() const {
    return cShlParamMultiLock::DTI;
}

MtDTI& cShlParamMultiLock::getShlDTI() const {
    return uShlEmMultiLock::DTI;
}

void cShlParamMultiLock::createProperty(MtPropertyList& s) {
    this->cShlParamGenerator::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "生成するシェルの向きの計算をしない", &mNoCalcTgtDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ロックオン最大数", &mLockNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "プレイヤー加算点数", &mPlayerPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ポーン加算点数", &mPawnPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ＮＰＣ加算点数", &mNpcPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "距離", static_cast<MtObject*>(&mDist[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "角度", static_cast<MtObject*>(&mAngle[0]), 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "評価値", static_cast<MtObject*>(&mEval[0]), 32u, 4u);
}

void cShlParamMultiLock::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    isOwnerScaleOffset = *reinterpret_cast<const bool*>(reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(pParamBase) + 352));
    generatorOption = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 392);
    if (shlList.mLength != 0) {
        u32 v0_0 = shlList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (shlList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete shlList.mpArray[i0_3];
                v1_0 = shlList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (shlList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(shlList.mpArray));
    }
    shlList.mpArray = nullptr;
    shlList.mBufsiz = 0;
    shlList.mLength = 0;
    addShlList(static_cast<const cShlParamGenerator*>(pParamBase));
    const cShlParamMultiLock* pParam = static_cast<const cShlParamMultiLock*>(pParamBase);
    mNoCalcTgtDir = pParam->mNoCalcTgtDir;
    mLockNum = pParam->mLockNum;
    mPlayerPoint = pParam->mPlayerPoint;
    mPawnPoint = pParam->mPawnPoint;
    mNpcPoint = pParam->mNpcPoint;
    mDist[0].mRange = pParam->mDist[0].mRange;
    mDist[0].mPoint = pParam->mDist[0].mPoint;
    mAngle[0].mRange = pParam->mAngle[0].mRange;
    mAngle[0].mPoint = pParam->mAngle[0].mPoint;
    mEval[0].mRange = pParam->mEval[0].mRange;
    mEval[0].mPoint = pParam->mEval[0].mPoint;
    mDist[1].mRange = pParam->mDist[1].mRange;
    mDist[1].mPoint = pParam->mDist[1].mPoint;
    mAngle[1].mRange = pParam->mAngle[1].mRange;
    mAngle[1].mPoint = pParam->mAngle[1].mPoint;
    mEval[1].mRange = pParam->mEval[1].mRange;
    mEval[1].mPoint = pParam->mEval[1].mPoint;
    mDist[2].mRange = pParam->mDist[2].mRange;
    mDist[2].mPoint = pParam->mDist[2].mPoint;
    mAngle[2].mRange = pParam->mAngle[2].mRange;
    mAngle[2].mPoint = pParam->mAngle[2].mPoint;
    mEval[2].mRange = pParam->mEval[2].mRange;
    mEval[2].mPoint = pParam->mEval[2].mPoint;
    mDist[3].mRange = pParam->mDist[3].mRange;
    mDist[3].mPoint = pParam->mDist[3].mPoint;
    mAngle[3].mRange = pParam->mAngle[3].mRange;
    mAngle[3].mPoint = pParam->mAngle[3].mPoint;
    mEval[3].mRange = pParam->mEval[3].mRange;
    mEval[3].mPoint = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 604);
}

void cShlParamMultiLock::addShlList(const cShlParamGenerator* pParam) {
    for (u32 i = 0; i < pParam->shlList.length(); i++) {
        cShootCtrlParamMultiLock* pDest = new (16) cShootCtrlParamMultiLock;
        cShootCtrlParamMultiLock* pSrc = static_cast<cShootCtrlParamMultiLock*>(pParam->shlList[i]);
        *pDest = *pSrc;
        shlList.add(pDest);
    }
}

MtObject* cShlParamMultiLock::MyDTI::newInstance() const {
    return new (16u) cShlParamMultiLock;
}

const MtDTI& cShlParamMultiLock::cRangePointTbl::getDTI() const {
    return cShlParamMultiLock::cRangePointTbl::DTI;
}

void cShlParamMultiLock::cRangePointTbl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "範囲", &mRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "点数", &mPoint, 0u, 0u);
}

MtUIList* cShlParamMultiLock::cRangePointTbl::createUIList(MtUIList* pList) {
    return pList;
}

MtUI* cShlParamMultiLock::cRangePointTbl::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* cShlParamMultiLock::cRangePointTbl::MyDTI::newInstance() const {
    return new (16u) cShlParamMultiLock::cRangePointTbl;
}

const MtDTI& cShlParamMultiLock::cShootCtrlParamMultiLock::getDTI() const {
    return cShlParamMultiLock::cShootCtrlParamMultiLock::DTI;
}

void cShlParamMultiLock::cShootCtrlParamMultiLock::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "グループ", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "セット位置", reinterpret_cast<s32*>(&mShlSetLocate), 0u, 0u);
    this->cShlParamGenerator::cShootCtrlParam::createProperty(s);
}

MtObject* cShlParamMultiLock::cShootCtrlParamMultiLock::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamMultiLock::cShootCtrlParamMultiLock::DTI)->memAlloc(sizeof(cShlParamMultiLock::cShootCtrlParamMultiLock), 16u, cShlParamMultiLock::cShootCtrlParamMultiLock::DTI.getID())) cShlParamMultiLock::cShootCtrlParamMultiLock;
}

const MtDTI& uShlEmMultiLock::getDTI() const {
    return uShlEmMultiLock::DTI;
}

uShlEmMultiLock::~uShlEmMultiLock() {
    if (mTargetArray.mLength != 0) {
        u32 v0_0 = mTargetArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTargetArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTargetArray.mpArray[i0_3];
                v1_0 = mTargetArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTargetArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTargetArray.mpArray));
    }
    mTargetArray.mpArray = nullptr;
    mTargetArray.mBufsiz = 0;
    mTargetArray.mLength = 0;
}

void uShlEmMultiLock::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "シェルセット合計数", &mShlSetNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "グループ毎のシェルセット数", &mShlSetNumGrp[0], 32u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "ロックオン最大数", &mLockNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "メインターゲットへの基準ベクトル", &mBaseVec, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTmpTargetArray", static_cast<MtObject*>(&mTmpTargetArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetArray", static_cast<MtObject*>(&mTargetArray), 0u, 0u);
}

MtUI* uShlEmMultiLock::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

void uShlEmMultiLock::setup() {
    this->uShlGenerator::setup();
    const cShlParamMultiLock* pParam = static_cast<const cShlParamMultiLock*>(getShlParamBase());
    if (pParam != nullptr) {
        mNoCalcTgtDir = pParam->mNoCalcTgtDir;
        mLockNum = pParam->mLockNum;
    }
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isEnable()) {
        if (mpOwner->getOcdCtrlPtr() != nullptr) {
            if (mpOwner->getOcdCtrlPtr()->isOcdActive(4112u)) {
                mIsBlind = true;
            }
        }
        if (mpOwner->isMaster()) {
            registryTarget();
        } else {
            registryTargetSlave();
        }
    }
}

void uShlEmMultiLock::initSub() {
}

void uShlEmMultiLock::updatePtr() {
    // Approximate from the ELF
    this->uShlBase::updatePtr();
    u32 v0_0 = mTargetArray.mLength;
    if (v0_0 != 0) {
        for (u32 i = 0;;) {
            if (mTargetArray.mpArray[i] != nullptr) {
                if (static_cast<cTargetList*>(mTargetArray.mpArray[i])->mpTarget != nullptr) {
                    if (!static_cast<cTargetList*>(mTargetArray.mpArray[i])->mpTarget->isEnable()) {
                        static_cast<cTargetList*>(mTargetArray.mpArray[i])->mpTarget = nullptr;
                    }
                }
            }
            if (v0_0 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void uShlEmMultiLock::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
}

bool uShlEmMultiLock::sortTargetList(const uShlEmMultiLock::cTargetList* pListA, const uShlEmMultiLock::cTargetList* pListB, u32) {
    return pListB->mPrio >= pListA->getPrio();
}

__attribute__((weak)) void uShlEmMultiLock::setShl(u32 shlNo, const MtVector3& offset, f32 degX, f32 degY) {
    DDON_STUB("uShlEmMultiLock::setShl")
    /* stub */
}

__attribute__((weak)) bool uShlEmMultiLock::registryTarget() {
    DDON_STUB("uShlEmMultiLock::registryTarget")
    return {};
}

__attribute__((weak)) bool uShlEmMultiLock::registryTargetSlave() {
    DDON_STUB("uShlEmMultiLock::registryTargetSlave")
    return {};
}

u32 uShlEmMultiLock::calcPriorityPoint(uDDOModel* pTgt) {
    const cShlParamMultiLock* pParam = static_cast<const cShlParamMultiLock*>(getShlParamBase());
    if (pParam == nullptr || pTgt == nullptr) {
        return 0;
    }
    u32 prioPoint = 0;
    u32 point = 0;
    if (!pTgt->isEnable()) {
        return 0;
    }
    MtVector3 tgtVec = pTgt->getWorldPos() - mpOwner->getWorldPos();
    tgtVec.y = 0.0f;
    f32 dist = tgtVec.length();
    point = pParam->getDistPoint(dist);
    if (point == 0) {
        return 0;
    }
    prioPoint += point;
    f32 angle = nDDOMath::calcAngle(tgtVec, mBaseVec);
    point = pParam->getAnglePoint(angle * 57.2957764f);
    if (point == 0) {
        return 0;
    }
    prioPoint += point;
    if (mpOwner->isEnemy()) {
        uEnemy* pEm = static_cast<uEnemy*>(mpOwner);
        if (pEm != nullptr) {
            f32 evaPoint = pEm->mcEvaluation.getUnitEvaPoint(pTgt, 0);
            if (evaPoint == 0.0f) {
                point = 0;
            } else {
                point = pParam->getEvalPoint(evaPoint);
            }
            prioPoint += point;
        }
    }
    if (pTgt->isPlayer()) {
        prioPoint += pParam->mPlayerPoint;
    }
    if (pTgt->isPawn()) {
        prioPoint += pParam->mPawnPoint;
    }
    if (pTgt->isNpc()) {
        prioPoint += pParam->mNpcPoint;
    }
    return prioPoint;
}

MtObject* uShlEmMultiLock::MyDTI::newInstance() const {
    return new (16u) uShlEmMultiLock;
}

const MtDTI& uShlEmMultiLock::cTargetList::getDTI() const {
    return uShlEmMultiLock::cTargetList::DTI;
}

MtObject* uShlEmMultiLock::cTargetList::MyDTI::newInstance() const {
    return new (16u) uShlEmMultiLock::cTargetList;
}

inline uShlEmMultiLock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlEmMultiLock::MyDTI uShlEmMultiLock::DTI("uShlEmMultiLock", &::uShlGenerator::DTI, 11072ul, 0u, 0u);

inline uShlEmMultiLock::cTargetList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlEmMultiLock::cTargetList::MyDTI uShlEmMultiLock::cTargetList::DTI("uShlEmMultiLock::cTargetList", &::MtObject::DTI, 24ul, 0u, 0u);

inline cShlParamMultiLock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMultiLock::MyDTI cShlParamMultiLock::DTI("cShlParamMultiLock", &::cShlParamGenerator::DTI, 608ul, 0u, 0u);

inline cShlParamMultiLock::cRangePointTbl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMultiLock::cRangePointTbl::MyDTI cShlParamMultiLock::cRangePointTbl::DTI("cShlParamMultiLock::cRangePointTbl", &::MtObject::DTI, 16ul, 0u, 0u);

inline cShlParamMultiLock::cShootCtrlParamMultiLock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamMultiLock::cShootCtrlParamMultiLock::MyDTI cShlParamMultiLock::cShootCtrlParamMultiLock::DTI("cShlParamMultiLock::cShootCtrlParamMultiLock", &::cShlParamGenerator::cShootCtrlParam::DTI, 80ul, 0u, 0u);

template MtTypedArray<uShlEmMultiLock::cTargetList>::~MtTypedArray();

