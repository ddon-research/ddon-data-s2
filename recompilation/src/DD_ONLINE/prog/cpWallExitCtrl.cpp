// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpWallExitCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "cWallHitInfo.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sWorkRate.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpWallExitCtrl::getDTI() const {
    return cpWallExitCtrl::DTI;
}

void* cpWallExitCtrl::operator new(size_t sz, u32 align) {
    return cpWallExitCtrl::getAllocator()->memAlloc(sz, align, cpWallExitCtrl::DTI.getID());
}

cpWallExitCtrl::cpWallExitCtrl() {
    mWallState = STATE_NONE;
    mpModel = nullptr;
    mWallHitTimer = 0.0f;
    mWallExitFrame = 30.0f;
    mMoveDir = -1.0f;
    mExitSpeed = 0.0f;
    mExitSpeedMax = 60.0f;
    mExitAdd = 1.0f;
}

void cpWallExitCtrl::setup() {
    this->cpComponent::setup();
}

void cpWallExitCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpWallExitCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpWallExitCtrl::callbackHitWall_Init(cWallHitInfo& hitInfo) {
    mWallHitTimer = mWallExitFrame;
    mWallState = STATE_NONE;
    mMoveDir = -1.0f;
    mExitSpeed = 0.0f;
}

void cpWallExitCtrl::callbackHitWall_Move(cWallHitInfo& hitInfo) {
    uDDOModel* v0_0 = mpModel;
    if (v0_0 == nullptr) {
        return;
    } else {
        if ((hitInfo.mResult & 1u) == 0) {
            if (v0_0->mIsEnemy) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0) + 10008)) == 358) {
                    goto region_1a1a03;
                }
            }
            f32 v2_2;
            if ((hitInfo.mScrAdjustAttribute & 30720u) == 0) {
                if (mWallState != STATE_ACTIVE_MOVE) {
                    if (mWallState == STATE_ACTIVE_INIT) {
                        if (0.0f >= v0_0->mMoveVelocity.y) {
                            mMoveDir = -1.0f;
                            mWallState = STATE_ACTIVE_MOVE;
                        } else {
                            mWallHitTimer = mWallExitFrame;
                            mMoveDir = -1.0f;
                            mExitSpeed = 0.0f;
                            mWallState = STATE_ACTIVE_INIT;
                        }
                    } else {
                        if (mWallState == STATE_NONE) {
                            f32 t5 = sWorkRate::getInstance()->calc(3u);
                            mWallHitTimer = mWallHitTimer - t5;
                            if (0.0f > mWallHitTimer) {
                                mWallState = STATE_ACTIVE_INIT;
                            }
                        }
                    }
                    return;
                } else {
                    f32 v1_3 = mMoveDir;
                    f32 t0 = mExitAdd;
                    f32 t1 = v0_0->mDeltaTime;
                    f32 t2 = mExitSpeed;
                    mExitSpeed = t2 + (t1 * (v1_3 * t0));
                    if (0.0f > v1_3) {
                        f32 t3 = mExitSpeedMax;
                        if ((-t3) > mExitSpeed) {
                            mExitSpeed = -t3;
                            v2_2 = -t3;
                            goto region_1a1b08;
                        }
                    }
                    f32 v1_2 = t2 + (t1 * (v1_3 * t0));
                    if (v1_3 >= 0.0f) {
                        f32 t6 = mExitSpeedMax;
                        if (v1_2 > t6) {
                            mExitSpeed = t6;
                            v2_2 = t6;
                        } else {
                            v2_2 = v1_2;
                        }
                    } else {
                        v2_2 = v1_2;
                    }
                }
            } else {
                goto region_1a1a03;
            }
            region_1a1b08:;
            v0_0->mVelocity.y = v2_2;
            v0_0->mVelocity.pad_ = 0.0f;
            return;
        }
    }
    region_1a1a03:;
    mWallHitTimer = mWallExitFrame;
    mWallState = STATE_NONE;
    mMoveDir = -1.0f;
    mExitSpeed = 0.0f;
}

void cpWallExitCtrl::callbackHitWall_Final(cWallHitInfo& hitInfo) {
    mWallHitTimer = mWallExitFrame;
    mWallState = STATE_NONE;
    mMoveDir = -1.0f;
    mExitSpeed = 0.0f;
}

inline cpWallExitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpWallExitCtrl::MyDTI cpWallExitCtrl::DTI("cpWallExitCtrl", &::cpComponent::DTI, 120ul, 0u, 0u);

MtObject* cpWallExitCtrl::MyDTI::newInstance() const {
    return new (16u) cpWallExitCtrl;
}

