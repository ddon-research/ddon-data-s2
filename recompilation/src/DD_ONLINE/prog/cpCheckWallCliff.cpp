// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpCheckWallCliff.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cDelegate.h"
#include "cState.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpFsmCtrl.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpStateManager.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpCheckWallCliff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCheckWallCliff::MyDTI cpCheckWallCliff::DTI("cpCheckWallCliff", &::cpComponent::DTI, 432ul, 0u, 0u);

MtObject* cpCheckWallCliff::MyDTI::newInstance() const {
    return new (16u) cpCheckWallCliff;
}

void* cpCheckWallCliff::operator new(size_t sz, u32 align) {
    return cpCheckWallCliff::getAllocator()->memAlloc(sz, align, cpCheckWallCliff::DTI.getID());
}

cpCheckWallCliff::cpCheckWallCliff() : mIsWallCheckEnable(false), mWallCheckCnsJnt(-1), mWallCheckRange(1e+01f), mWallCheckFilter(0), mWallCheckOffset(MtVector3::Zero), mIsCliffCheckEnable(false), mIsHumitodomariHeight(false), mIsWallStop(false), mCliffCheckCnsJnt(-1), mCliffCheckRangeForward(1e+01f), mCliffCheckRangeHeight(1e+01f), mCliffCheckFilter(0), mCliffCheckOffset(MtVector3::Zero), mFallPreventionCorrectPos(MtVector3::Zero), mHumitodomariTimer(0.0f), mIsCliffCheckTarget(false), mCliffCheckTarget(MtVector3::Zero) {
    mpModel = nullptr;
    mFallPreventionPosList.elems[0] = MtVector3::Zero;
    mFallPreventionPosList.elems[1] = MtVector3::Zero;
    mFallPreventionPosList.elems[2] = MtVector3::Zero;
    mFallPreventionPosList.elems[3] = MtVector3::Zero;
}

__attribute__((noinline)) cpCheckWallCliff::~cpCheckWallCliff() {
    DDON_STUB("cpCheckWallCliff::~cpCheckWallCliff")
    /* stub */
}

void cpCheckWallCliff::setup() {
    cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(mpOwner);
    mpModel->update.add(this, &cpCheckWallCliff::update, "");
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent != nullptr) {
        pRootComponent->compMoveAfter.add(this, &cpCheckWallCliff::compMoveAfter, "");
    }
    for (u32 i = 0; i < 4; i++) {
        mFallPreventionPosList.elems[i] = mpModel->getWorldPos();
    }
    mFallPreventionCorrectPos = mpModel->getWorldPos();
}

void cpCheckWallCliff::update() {
    mIsWallStop = false;
    moveCheckWall();
}

void cpCheckWallCliff::compMoveAfter() {
    moveCheckCliff2();
    
    const MtVector4 t1 = mpModel->mWmat.m[3];
    if ((mpModel->mIsPlayer || mpModel->mIsPawn) && (mpModel->mObjStatus & 1) == 0) {
        return;
    }
    
    mFallPreventionPosList.elems[3] = mFallPreventionPosList.elems[2];
    mFallPreventionPosList.elems[2] = mFallPreventionPosList.elems[1];
    mFallPreventionPosList.elems[1] = mFallPreventionPosList.elems[0];
    mFallPreventionPosList.elems[0] = MtVector3(t1.x, t1.y, t1.z);
}

void cpCheckWallCliff::moveCheckWall() {
    if (!mIsWallCheckEnable) {
        return;
    }
    MtLineSegment sg;
    MtVector3 basePos = mpModel->getWorldPos();
    if (mWallCheckCnsJnt >= 0) {
        uModel::Joint* pjnt = mpModel->getJointFromNo(static_cast<u8>(mWallCheckCnsJnt));
        if (pjnt != nullptr) {
            basePos = pjnt->getWorldPos();
        }
    }
    MtMatrix mat;
    sg.p0 = sg.p1 = mWallCheckOffset;
    sg.p1.z += mWallCheckRange;
    mat.setRotateQuaternion(mpModel->mQuat);
    mat.m[3] = MtVector4(basePos, 1.0f);
    sg.p0 = sg.p0.transformCoord(mat);
    sg.p1 = sg.p1.transformCoord(mat);
    sCollision::Param Param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, 0, true);
    Param.setCollisionTarget(1, mWallCheckFilter, 1, true);
    sCollision::TriangleInfo info;
    u32 hitType = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &info, Param);
    if ((hitType & sCollision::HIT_WALL) != 0) {
        callbackfindwall(info);
    }
}

__attribute__((weak)) void cpCheckWallCliff::moveCheckCliff2() {
    DDON_STUB("cpCheckWallCliff::moveCheckCliff2")
    /* stub */
}

void cpCheckWallCliff::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mFallPreventionPosList.elems[0].x = offset.x + mFallPreventionPosList.elems[0].x;
    mFallPreventionPosList.elems[0].y = offset.y + mFallPreventionPosList.elems[0].y;
    mFallPreventionPosList.elems[0].z = offset.z + mFallPreventionPosList.elems[0].z;
    mFallPreventionPosList.elems[1].x = offset.x + mFallPreventionPosList.elems[1].x;
    mFallPreventionPosList.elems[1].y = offset.y + mFallPreventionPosList.elems[1].y;
    mFallPreventionPosList.elems[1].z = offset.z + mFallPreventionPosList.elems[1].z;
    mFallPreventionPosList.elems[2].x = offset.x + mFallPreventionPosList.elems[2].x;
    mFallPreventionPosList.elems[2].y = offset.y + mFallPreventionPosList.elems[2].y;
    mFallPreventionPosList.elems[2].z = offset.z + mFallPreventionPosList.elems[2].z;
    mFallPreventionPosList.elems[3].x = offset.x + mFallPreventionPosList.elems[3].x;
    mFallPreventionPosList.elems[3].y = offset.y + mFallPreventionPosList.elems[3].y;
    mFallPreventionPosList.elems[3].z = offset.z + mFallPreventionPosList.elems[3].z;
    mFallPreventionCorrectPos.x = offset.x + mFallPreventionCorrectPos.x;
    mFallPreventionCorrectPos.y = offset.y + mFallPreventionCorrectPos.y;
    mFallPreventionCorrectPos.z = offset.z + mFallPreventionCorrectPos.z;
}

cpCheckWallCliff::PREVENTION_TYPE cpCheckWallCliff::getPreventionType() {
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr || mpModel->getActMgrPtr()->getActParam() == nullptr) {
        return PREVENT_TYPE_NONE;
    }
    cpPawnThink* p_pw(mpModel->getPawnThinkPtr());
    if (p_pw != nullptr) {
        if (p_pw->isActive()) {
            if (!p_pw->isEnableFall()) {
                return PREVENT_TYPE_CORRECT_ATTACK;
            }
        }
    }
    if (mpModel->isNpc()) {
        uNpc* pNpc = static_cast<uNpc*>(mpModel);
        if (pNpc != nullptr && pNpc->getFsmCtrl() != nullptr) {
            if (pNpc->getFsmCtrl()->isEnableNoFall()) {
                return PREVENT_TYPE_CORRECT_ONLY;
            }
        }
    }
    const cActParam* pParam = mpModel->getActMgrPtr()->getActParam();
    if (mpModel->isPlayer()) {
        if (pParam->getBitWork() & 1) {
            return PREVENT_TYPE_TRANS_ACT;
        }
    }
    if (pParam->getBitWork() & 2) {
        return mpModel->isObjStatus(0x2000) ? PREVENT_TYPE_CORRECT_ATTACK : PREVENT_TYPE_CORRECT_ONLY;
    }
    if ((sGame::getInstance()->getStageNo() == 435 || sGame::getInstance()->getStageNo() == 436) && mpModel->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpModel);
        if (pHuman->isBowAim()) {
            return PREVENT_TYPE_CORRECT_ONLY;
        }
    }
    return PREVENT_TYPE_NONE;
}

__attribute__((weak)) bool cpCheckWallCliff::checkFallPreventionGround(cpCheckWallCliff::PREVENTION_TYPE type) {
    DDON_STUB("cpCheckWallCliff::checkFallPreventionGround")
    return {};
}

__attribute__((weak)) bool cpCheckWallCliff::checkFallPrevention() {
    DDON_STUB("cpCheckWallCliff::checkFallPrevention")
    return {};
}

void cpCheckWallCliff::setWallCheckDate(s32 jnt, f32 range, u32 filter) {
    mWallCheckCnsJnt = jnt;
    mWallCheckRange = range;
    mWallCheckFilter = filter;
}

void cpCheckWallCliff::setCliffCheckDate(s32 jnt, f32 forword, f32 height, u32 filter) {
    mCliffCheckCnsJnt = jnt;
    mCliffCheckRangeForward = forword;
    mCliffCheckRangeHeight = height;
    mCliffCheckFilter = filter;
}

const MtDTI& cpCheckWallCliff::getDTI() const {
    return cpCheckWallCliff::DTI;
}

