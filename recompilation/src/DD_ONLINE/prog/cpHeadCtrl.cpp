// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "cpHeadCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "rHeadCtrl.h"
#include "uCnsHeadCtrl.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpHeadCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpHeadCtrl::MyDTI cpHeadCtrl::DTI("cpHeadCtrl", &::cpComponent::DTI, 208ul, 0u, 0u);

MtObject* cpHeadCtrl::MyDTI::newInstance() const {
    return new (16u) cpHeadCtrl;
}

void* cpHeadCtrl::operator new(size_t sz, u32 align) {
    return cpHeadCtrl::getAllocator()->memAlloc(sz, align, cpHeadCtrl::DTI.getID());
}

cpHeadCtrl::cpHeadCtrl() {
    mTargetPos.pad_ = 0.0f;
    mTargetPos.x = MtVector3::Zero.x;
    mTargetPos.y = MtVector3::Zero.y;
    mTargetPos.z = MtVector3::Zero.z;
    mpResource = nullptr;
    mAngleYOld = 0.0f;
    mPitch = 0.0f;
    mPitchOld = 0.0f;
    mTgtPitch = 0.0f;
    mAngleY = 0.0f;
    mTgtAngleY = 0.0f;
    mTargetPos.pad_ = 0.0f;
    mFlag = 0;
    mIsSleep = true;
    mAngleSpeedRate = 1.0f;
    mPitchSpeedRate = 1.0f;
    mpModel = nullptr;
    mAngleYMin = 0.0f;
    mAngleYMax = 0.0f;
    mAngleYDiff = 0.0f;
    mPitchMin = 0.0f;
    mPitchMax = 0.0f;
    mEnable = false;
}

cpHeadCtrl::~cpHeadCtrl() {
    if (mCnsHeadCtrlArray.mLength != 0) {
        u32 v0_0 = mCnsHeadCtrlArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCnsHeadCtrlArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<uCnsHeadCtrl*>(mCnsHeadCtrlArray.mpArray[i0_3])->remove();
                v1_0 = mCnsHeadCtrlArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 != 0) {
            u32 v3_0 = v1_0;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (mCnsHeadCtrlArray.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mCnsHeadCtrlArray.mpArray[i3_3];
                    v4_0 = mCnsHeadCtrlArray.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mCnsHeadCtrlArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsHeadCtrlArray.mpArray));
    }
    mCnsHeadCtrlArray.mpArray = nullptr;
    mCnsHeadCtrlArray.mBufsiz = 0;
    mCnsHeadCtrlArray.mLength = 0;
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
}

void cpHeadCtrl::setupComponentPtr() {
}

void cpHeadCtrl::setup() {
    this->cpComponent::setup();
}

void cpHeadCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpHeadCtrl::initHeadCtrl() {
    if (mpResource != nullptr) {
        if (mCnsHeadCtrlArray.mLength != 0) {
            u32 v0_0 = mCnsHeadCtrlArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mCnsHeadCtrlArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<uCnsHeadCtrl*>(mCnsHeadCtrlArray.mpArray[i0_3])->remove();
                    v1_0 = mCnsHeadCtrlArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            if (v1_0 != 0) {
                u32 v3_0 = v1_0;
                unsigned int i3_3 = 0;
                u32 v4_0;
                for (;;) {
                    if (mCnsHeadCtrlArray.mpArray[i3_3] == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        delete mCnsHeadCtrlArray.mpArray[i3_3];
                        v4_0 = mCnsHeadCtrlArray.mLength;
                    }
                    if ((i3_3 + 1u) < v4_0) {
                        v3_0 = v4_0;
                        i3_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (mCnsHeadCtrlArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsHeadCtrlArray.mpArray));
        }
        mCnsHeadCtrlArray.mpArray = nullptr;
        mCnsHeadCtrlArray.mBufsiz = 0;
        mCnsHeadCtrlArray.mLength = 0;
        if (mpModel != nullptr) {
            if (mpResource != nullptr) {
                if (mpResource->getDataNum() != 0) {
                    for (unsigned int i6_12 = 0;;) {
                        cHeadCtrl* t0 = mpResource->getData(i6_12);
                        if (t0 != nullptr) {
                            uCnsHeadCtrl* t1 = new (16u) uCnsHeadCtrl;
                            if (t1 != nullptr) {
                                t1->mpHeadCtrl = this;
                                t1->set(static_cast<uModel*>(mpModel), static_cast<u32>(t0->mJntNo), t0->mLocalAxis);
                                t1->mLocal = t0->mLocal;
                                t1->mLocalAxis = t0->mLocalAxis;
                                u32 t2 = mCnsHeadCtrlArray.mLength;
                                u32 t3 = mCnsHeadCtrlArray.mBufsiz;
                                if (t2 < t3) {
                                    mCnsHeadCtrlArray.mLength = t2 + 1u;
                                    mCnsHeadCtrlArray.mpArray[t2] = static_cast<MtObject*>(t1);
                                } else {
                                    void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                                    memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                                    memcpy(t4, static_cast<const void*>(mCnsHeadCtrlArray.mpArray), static_cast<size_t>(mCnsHeadCtrlArray.mLength) * 8);
                                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsHeadCtrlArray.mpArray));
                                    mCnsHeadCtrlArray.mpArray = static_cast<MtObject* *>(t4);
                                    mCnsHeadCtrlArray.mBufsiz = t3 + 32u;
                                    u32 t5 = mCnsHeadCtrlArray.mLength;
                                    mCnsHeadCtrlArray.mLength = t5 + 1u;
                                    mCnsHeadCtrlArray.mpArray[t5] = static_cast<MtObject*>(t1);
                                }
                            }
                        }
                        if ((i6_12 + 1u) < mpResource->getDataNum()) {
                            i6_12 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cpHeadCtrl::setTargetPos(const MtVector3& pos) {
    mTargetPos = pos;
}

void cpHeadCtrl::updateHeadCtrl() {
    if (mpModel == nullptr) {
        return;
    }
    cHeadCtrl* pHeadCtrl = nullptr;
    uCnsHeadCtrl* pCnsHeadCtrl = nullptr;
    mEnable = mActive;
    if (mpResource != nullptr) {
        if ((mFlag & FLAG_DISABLE_SEQUENCE) == 0) {
            bool mot_sync = false;
            if (mpResource->mMotionSync != rHeadCtrl::MOT_SYNC_MANUAL) {
                for (u32 i = 0; i < mpModel->getBlendNum(); i++) {
                    u32 seq = mpModel->getMotion(static_cast<MOT_TYPE>(i))->getSequence(mpResource->mSeqPage);
                    if ((seq & (1 << mpResource->mSeqNo)) != 0) {
                        mot_sync = true;
                        break;
                    }
                }
                switch (mpResource->mMotionSync) {
                case rHeadCtrl::MOT_SYNC_ON_SEQUENCE:
                    if (mot_sync) {
                        mEnable = true;
                    } else {
                        mEnable = false;
                    }
                    break;
                case rHeadCtrl::MOT_SYNC_OFF_SEQUENCE:
                    if (mot_sync) {
                        mEnable = false;
                    } else {
                        mEnable = true;
                    }
                    break;
                default:
                    break;
                }
            }
        }
        if (!mActive) {
            mEnable = false;
        }
        for (u32 i = 0; i < mpResource->getDataNum(); i++) {
            pHeadCtrl = mpResource->getData(i);
            pCnsHeadCtrl = nullptr;
            if (i < mCnsHeadCtrlArray.length()) {
                pCnsHeadCtrl = mCnsHeadCtrlArray.at(i);
            }
            if (pCnsHeadCtrl != nullptr && pHeadCtrl != nullptr) {
                pCnsHeadCtrl->mAngleBlend = pHeadCtrl->mAngleBlend;
                pCnsHeadCtrl->mPitchBlend = pHeadCtrl->mPitchBlend;
                pCnsHeadCtrl->mLeftLimit = pHeadCtrl->mAngleLimit.x * 0.017453294f;
                pCnsHeadCtrl->mRightLimit = -(pHeadCtrl->mAngleLimit.y * 0.017453294f);
                pCnsHeadCtrl->mUpperLimit = -(pHeadCtrl->mPitchLimit.x * 0.017453294f);
                pCnsHeadCtrl->mLowerLimit = pHeadCtrl->mPitchLimit.y * 0.017453294f;
                pCnsHeadCtrl->mLocal = pHeadCtrl->mLocal;
                pCnsHeadCtrl->mLocalAxis = pHeadCtrl->mLocalAxis;
            }
        }
        mAngleYMax = mpResource->mBaseAngleLimit.x * 0.017453294f;
        mAngleYMin = -(mpResource->mBaseAngleLimit.y * 0.017453294f);
        mPitchMin = -(mpResource->mBasePitchLimit.x * 0.017453294f);
        mPitchMax = mpResource->mBasePitchLimit.y * 0.017453294f;
        adjustYaw();
        adjustPitch();
        if (mTgtAngleY * mTgtAngleY < 1.1920929e-07f &&
            mAngleY * mAngleY < 1.1920929e-07f &&
            mTgtPitch * mTgtPitch < 1.1920929e-07f &&
            mPitch * mPitch < 1.1920929e-07f) {
            mIsSleep = true;
        } else {
            mIsSleep = false;
        }
    } else {
        mIsSleep = true;
    }
}

void cpHeadCtrl::adjustYaw() {
    if (mpResource == nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    mAngleYOld = mAngleY;
    MtMatrix PMat;
    PMat = mpModel->getWorldMatrix(-1);
    if (mpResource->mBaseJntNo != -1) {
        uModel::Joint* pJnt = mpModel->getJointFromNo(mpResource->mBaseJntNo);
        if (pJnt != nullptr) {
            PMat.m[3] = pJnt->mWmat.m[3];
        }
    }
    PMat.m[0].setLength(1.0f);
    PMat.m[1].setLength(1.0f);
    PMat.m[2].setLength(1.0f);
    MtMatrix TgtMatA;
    MtVector3 TgtDir = getTargetPos() - PMat.m[3];
    MtVector3 TgtDirXZ = TgtDir;
    TgtDirXZ.y = 0.0f;
    if (TgtDir.lengthSq() < 0.01f) {
        return;
    }
    nDDOMath::calcRotateVectorYZ(TgtMatA, MtVector3::AxisY, TgtDir);
    MtMatrix LTgtMat;
    LTgtMat = TgtMatA * PMat.inverseFast();
    mTgtAngleY = nDDOMath::getAngleFromVector(MtVector3(LTgtMat.m[2]));
    bool InRange = true;
    if (mTgtAngleY < mAngleYMin || mTgtAngleY > mAngleYMax) {
        InRange = false;
        if (mAngleYDiff < 0.0f) {
            mTgtAngleY = mAngleYMin;
        } else {
            mTgtAngleY = mAngleYMax;
        }
    }
    f32 SafeRange = mpResource->mSafeRange.x - mpResource->mSafeRange.y;
    f32 SafeRate = 1.0f;
    if (SafeRange > 1.0f) {
        f32 len = TgtDirXZ.length();
        if (len < mpResource->mSafeRange.x) {
            SafeRate = (len - mpResource->mSafeRange.y) / SafeRange;
            if (len < mpResource->mSafeRange.y) {
                SafeRate = 0.0f;
            }
        }
    }
    if (!mEnable) {
        mTgtAngleY = 0.0f;
    }
    f32 SlowDownAngle = (mAngleYMax - mAngleYMin) * 0.5f;
    f32 speed = mpResource->mBaseAngleSpeed * 0.017453294f * mAngleSpeedRate;
    speed *= SafeRate;
    if (mTgtAngleY > mAngleY) {
        f32 dist = mAngleYMax - mAngleY;
        if (dist < SlowDownAngle) {
            speed = speed * dist / SlowDownAngle;
        }
        mAngleY += speed * mpModel->getDeltaTime();
        mAngleY = mTgtAngleY <= mAngleY ? mTgtAngleY : mAngleY;
        if (mAngleY >= mAngleYMax) {
            mAngleY = mAngleYMax;
        }
    } else if (mTgtAngleY <= mAngleY) {
        f32 dist = mAngleY - mAngleYMin;
        if (dist < SlowDownAngle) {
            speed = speed * dist / SlowDownAngle;
        }
        mAngleY -= speed * mpModel->getDeltaTime();
        mAngleY = mAngleY <= mTgtAngleY ? mTgtAngleY : mAngleY;
        if (mAngleY <= mAngleYMin) {
            mAngleY = mAngleYMin;
        }
    }
    if (InRange) {
        mAngleYDiff = mAngleY - mAngleYOld;
    }
}

void cpHeadCtrl::adjustPitch() {
    if (mpResource == nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    MtMatrix PMat;
    PMat = mpModel->getWorldMatrix(-1);
    if (mpResource->mBaseJntNo != -1) {
        uModel::Joint* pJnt = mpModel->getJointFromNo(mpResource->mBaseJntNo);
        if (pJnt != nullptr) {
            PMat.m[3] = pJnt->mWmat.m[3];
        }
    }
    MtVector3 dir = mTargetPos - PMat.pos();
    MtVector3 dir_xz = dir;
    dir_xz.y = 0.0f;
    f32 len = dir_xz.length();
    mTgtPitch = -atan2(dir.y, len);
    if (!mEnable) {
        mTgtPitch = 0.0f;
    }
    f32 speed = mpResource->mPitchSpeed * 0.0174532942f * mPitchSpeedRate;
    if (mTgtPitch > mPitch) {
        mPitch += speed * mpModel->getDeltaTime();
        if (mPitch >= mTgtPitch) {
            mPitch = mTgtPitch;
        }
        if (mPitch >= mPitchMax) {
            mPitch = mPitchMax;
        }
    } else if (mTgtPitch <= mPitch) {
        mPitch -= speed * mpModel->getDeltaTime();
        if (mPitch <= mTgtPitch) {
            mPitch = mTgtPitch;
        }
        if (mPitch <= mPitchMin) {
            mPitch = mPitchMin;
        }
    }
}

void cpHeadCtrl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

void cpHeadCtrl::setResource(rHeadCtrl* pRes) {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (pRes != nullptr) {
        mpResource = pRes;
        pRes->addRef();
    }
    initHeadCtrl();
}

const MtDTI& cpHeadCtrl::getDTI() const {
    return cpHeadCtrl::DTI;
}

template MtTypedArray<uCnsHeadCtrl>::~MtTypedArray();

