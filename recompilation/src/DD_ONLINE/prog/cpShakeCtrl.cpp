// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpShakeCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCollGeom.h"
#include "rShakeCtrl.h"
#include "uCnsShakeCtrl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpShakeCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShakeCtrl::MyDTI cpShakeCtrl::DTI("cpShakeCtrl", &::cpComponent::DTI, 208ul, 0u, 0u);

MtObject* cpShakeCtrl::MyDTI::newInstance() const {
    return new (16u) cpShakeCtrl;
}

void* cpShakeCtrl::operator new(size_t sz, u32 align) {
    return cpShakeCtrl::getAllocator()->memAlloc(sz, align, cpShakeCtrl::DTI.getID());
}

cpShakeCtrl::cpShakeCtrl() {
    mpIKCtrl = nullptr;
    mpBank[3] = nullptr;
    mpBank[2] = nullptr;
    mpBank[1] = nullptr;
    mpBank[0] = nullptr;
    mpResource = nullptr;
    mCurrentResNo = -1;
    mpModel = nullptr;
    mIgnorOST = 0x780000;
    mIgnorBadOCD = 4;
    mDir.pad_ = 0.0f;
    mDir.x = 0.57735026f;
    mDir.y = 0.57735026f;
    mDir.z = 0.57735026f;
}

cpShakeCtrl::~cpShakeCtrl() {
    if (mCnsShakeCtrlArray.mLength != 0) {
        u32 v0_0 = mCnsShakeCtrlArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCnsShakeCtrlArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<uCnsShakeCtrl*>(mCnsShakeCtrlArray.mpArray[i0_3])->remove();
                v1_0 = mCnsShakeCtrlArray.mLength;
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
                if (mCnsShakeCtrlArray.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mCnsShakeCtrlArray.mpArray[i3_3];
                    v4_0 = mCnsShakeCtrlArray.mLength;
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
    if (mCnsShakeCtrlArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsShakeCtrlArray.mpArray));
    }
    mCnsShakeCtrlArray.mpArray = nullptr;
    mCnsShakeCtrlArray.mBufsiz = 0;
    mCnsShakeCtrlArray.mLength = 0;
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    initShakeCtrl();
    if (mpBank[0] != nullptr) {
        mpBank[0]->cResource::release();
        mpBank[0] = nullptr;
    }
    if (mpBank[1] != nullptr) {
        mpBank[1]->cResource::release();
        mpBank[1] = nullptr;
    }
    if (mpBank[2] != nullptr) {
        mpBank[2]->cResource::release();
        mpBank[2] = nullptr;
    }
    if (mpBank[3] != nullptr) {
        mpBank[3]->cResource::release();
        mpBank[3] = nullptr;
    }
}

void cpShakeCtrl::setupComponentPtr() {
}

void cpShakeCtrl::setup() {
    this->cpComponent::setup();
}

void cpShakeCtrl::move() {
}

void cpShakeCtrl::enableConstraint(bool enable) {
    if (mCnsShakeCtrlArray.mLength != 0) {
        u32 v0_0 = mCnsShakeCtrlArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCnsShakeCtrlArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<uCnsShakeCtrl*>(mCnsShakeCtrlArray.mpArray[i0_3])->setConstraintEnable(enable);
                v1_0 = mCnsShakeCtrlArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cpShakeCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpShakeCtrl::initShakeCtrl() {
    if (mpResource != nullptr) {
        if (mCnsShakeCtrlArray.mLength != 0) {
            u32 v0_0 = mCnsShakeCtrlArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mCnsShakeCtrlArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<uCnsShakeCtrl*>(mCnsShakeCtrlArray.mpArray[i0_3])->remove();
                    v1_0 = mCnsShakeCtrlArray.mLength;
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
                    if (mCnsShakeCtrlArray.mpArray[i3_3] == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        delete mCnsShakeCtrlArray.mpArray[i3_3];
                        v4_0 = mCnsShakeCtrlArray.mLength;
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
        if (mCnsShakeCtrlArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsShakeCtrlArray.mpArray));
        }
        mCnsShakeCtrlArray.mpArray = nullptr;
        mCnsShakeCtrlArray.mBufsiz = 0;
        mCnsShakeCtrlArray.mLength = 0;
        if (mpModel != nullptr) {
            if (mpResource != nullptr) {
                if (mpResource->getDataNum() != 0) {
                    for (unsigned int i6_11 = 0;;) {
                        cShakeCtrl* t0 = mpResource->getData(i6_11);
                        if (t0 != nullptr) {
                            uCnsShakeCtrl* t1 = new (16u) uCnsShakeCtrl;
                            if (t1 != nullptr) {
                                t1->mpShakeCtrl = this;
                                t1->mpShakeCtrlData = t0;
                                t1->set(static_cast<uModel*>(mpModel), static_cast<u32>(t0->mJntNo), 1400u);
                                u32 t2 = mCnsShakeCtrlArray.mLength;
                                u32 t3 = mCnsShakeCtrlArray.mBufsiz;
                                if (t2 < t3) {
                                    mCnsShakeCtrlArray.mLength = t2 + 1u;
                                    mCnsShakeCtrlArray.mpArray[t2] = static_cast<MtObject*>(t1);
                                } else {
                                    void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                                    memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                                    memcpy(t4, static_cast<const void*>(mCnsShakeCtrlArray.mpArray), static_cast<size_t>(mCnsShakeCtrlArray.mLength) * 8);
                                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCnsShakeCtrlArray.mpArray));
                                    mCnsShakeCtrlArray.mpArray = static_cast<MtObject* *>(t4);
                                    mCnsShakeCtrlArray.mBufsiz = t3 + 32u;
                                    u32 t5 = mCnsShakeCtrlArray.mLength;
                                    mCnsShakeCtrlArray.mLength = t5 + 1u;
                                    mCnsShakeCtrlArray.mpArray[t5] = static_cast<MtObject*>(t1);
                                }
                            }
                        }
                        if ((i6_11 + 1u) < mpResource->getDataNum()) {
                            i6_11 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (mCnsShakeCtrlArray.mLength != 0) {
                    unsigned int i9_11 = 0;
                    unsigned int i10_2;
                    MtObject* v12_1;
                    for (;;) {
                        MtObject* v10_10 = mCnsShakeCtrlArray.mpArray[i9_11];
                        cShakeCtrl* t6 = mpResource->getData(i9_11);
                        if (v10_10 != nullptr) {
                            if (t6 != nullptr) {
                                if (mpResource == nullptr) {
                                    v12_1 = nullptr;
                                } else {
                                    u32 JntNo = t6->mJntNoChild;
                                    if (mpResource->getDataNum() == 0) {
                                        v12_1 = nullptr;
                                    } else {
                                        i10_2 = 0;
                                        for (;;) {
                                            if (i10_2 < mCnsShakeCtrlArray.mLength) {
                                                cShakeCtrl* t7 = mpResource->getData(i10_2);
                                                if (t7 != nullptr) {
                                                    if (t7->mJntNo == static_cast<int>(JntNo)) {
                                                        if (mCnsShakeCtrlArray.mpArray[i10_2] != nullptr) {
                                                            v12_1 = mCnsShakeCtrlArray.mpArray[i10_2];
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                            if ((i10_2 + 1u) < mpResource->getDataNum()) {
                                                i10_2 += 1u;
                                            } else {
                                                v12_1 = nullptr;
                                                break;
                                            }
                                        }
                                    }
                                }
                                uCnsShakeCtrl* pShakeCtrl = static_cast<uCnsShakeCtrl*>(v10_10);
                                pShakeCtrl->mpChild = static_cast<uCnsShakeCtrl*>(v12_1);
                            }
                        }
                        if ((i9_11 + 1u) < mCnsShakeCtrlArray.mLength) {
                            i9_11 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

uCnsShakeCtrl* cpShakeCtrl::findNearestCnsShakeCtrl(s32 JntNo) {
    MtObject* v5_9;
    if (mpModel == nullptr) {
        v5_9 = nullptr;
    } else {
        if (mpModel->mJointTable[static_cast<unsigned char>(JntNo)] == 0xFF) {
            v5_9 = nullptr;
        } else {
            if ((&mpModel->mJoint[mpModel->mJointTable[static_cast<unsigned char>(JntNo)]]) == nullptr) {
                v5_9 = nullptr;
            } else {
                uModel::Joint* v0_9 = &mpModel->mJoint[mpModel->mJointTable[static_cast<unsigned char>(JntNo)]];
                unsigned int i1_3;
                for (;;) {
                    if (mpResource != nullptr) {
                        u32 v1_10 = v0_9->mNo;
                        if (mpResource->getDataNum() != 0) {
                            i1_3 = 0;
                            for (;;) {
                                if (i1_3 < mCnsShakeCtrlArray.mLength) {
                                    cShakeCtrl* t0 = mpResource->getData(i1_3);
                                    if (t0 != nullptr) {
                                        if (t0->mJntNo == static_cast<int>(v1_10)) {
                                            uCnsShakeCtrl* pCnsShakeCtrl = static_cast<uCnsShakeCtrl*>(mCnsShakeCtrlArray.mpArray[i1_3]);
                                            if (pCnsShakeCtrl != nullptr) {
                                                v5_9 = pCnsShakeCtrl;
                                                return static_cast<uCnsShakeCtrl*>(v5_9);
                                            }
                                        }
                                    }
                                }
                                if ((i1_3 + 1u) < mpResource->getDataNum()) {
                                    i1_3 += 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    uModel::Joint* pJnt = v0_9->getParentJoint();
                    if (pJnt != nullptr) {
                        v0_9 = pJnt;
                    } else {
                        break;
                    }
                }
                v5_9 = nullptr;
            }
        }
    }
    return static_cast<uCnsShakeCtrl*>(v5_9);
}

void cpShakeCtrl::updateShakeCtrl() {
    if (mpModel != nullptr) {
        for (u32 i = 0; i < mCnsShakeCtrlArray.length(); i++) {
            uCnsShakeCtrl* pShakeCtrl = mCnsShakeCtrlArray.at(i);
            if (pShakeCtrl != nullptr) {
                pShakeCtrl->move();
            }
        }
        cShakeCtrl* pShakeCtrl;
        uCnsShakeCtrl* pCnsShakeCtrl;
        if (mpResource != nullptr) {
            for (u32 i = 0; i < mpResource->getDataNum(); i++) {
                pShakeCtrl = mpResource->getData(i);
                pCnsShakeCtrl = nullptr;
                if (i < mCnsShakeCtrlArray.length()) {
                    pCnsShakeCtrl = mCnsShakeCtrlArray.at(i);
                }
                if (pCnsShakeCtrl != nullptr && pShakeCtrl != nullptr) {
                    pCnsShakeCtrl->mpShakeCtrlData = pShakeCtrl;
                }
            }
        } else {
            for (u32 i = 0; i < mCnsShakeCtrlArray.length(); i++) {
                pCnsShakeCtrl = mCnsShakeCtrlArray.at(i);
                if (pCnsShakeCtrl != nullptr) {
                    pCnsShakeCtrl->mpShakeCtrlData = nullptr;
                }
            }
        }
    }
}

void cpShakeCtrl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
}

void cpShakeCtrl::setResource(rShakeCtrl* pRes, u32 bank) {
    if (mpBank[bank] != nullptr) {
        mpBank[bank]->cResource::release();
        mpBank[bank] = nullptr;
    }
    if (pRes == nullptr) {
        return;
    }
    mpBank[bank] = pRes;
    pRes->addRef();
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    mpResource = pRes;
    pRes->addRef();
    initShakeCtrl();
}

void cpShakeCtrl::shake(u32 JntNo, const MtVector3& shakeDir, s32 ResourceNo) {
    if (mpModel == nullptr) {
        return;
    }
    if ((mpModel->getObjStatus() & mIgnorOST) != 0) {
        return;
    }
    if (mpModel->getOcdCtrlPtr() != nullptr) {
        if ((mIgnorBadOCD & mpModel->getOcdCtrlPtr()->mOcdActiveBit[1]) == 0) {
            if ((mpModel->mObjStatus & 32ul) == 0) {
                if (mCurrentResNo != ResourceNo) {
                    rShakeCtrl* t0 = mpBank[ResourceNo];
                    if (mpResource != nullptr) {
                        mpResource->release();
                        mpResource = nullptr;
                    }
                    if (t0 != nullptr) {
                        mpResource = t0;
                        t0->addRef();
                        initShakeCtrl();
                        mCurrentResNo = ResourceNo;
                        mDir.x = shakeDir.x;
                        mDir.y = shakeDir.y;
                        mDir.z = shakeDir.z;
                        mDir.pad_ = 0.0f;
                        uCnsShakeCtrl* pShakeCtrl = findNearestCnsShakeCtrl(static_cast<s32>(JntNo));
                        if (pShakeCtrl != nullptr) {
                            pShakeCtrl->shake(mDir);
                        }
                    } else {
                        initShakeCtrl();
                        mCurrentResNo = ResourceNo;
                        mDir.x = shakeDir.x;
                        mDir.y = shakeDir.y;
                        mDir.z = shakeDir.z;
                        mDir.pad_ = 0.0f;
                        uCnsShakeCtrl* pShakeCtrl = findNearestCnsShakeCtrl(static_cast<s32>(JntNo));
                        if (pShakeCtrl != nullptr) {
                            pShakeCtrl->shake(mDir);
                        }
                    }
                } else {
                    mDir.x = shakeDir.x;
                    mDir.y = shakeDir.y;
                    mDir.z = shakeDir.z;
                    mDir.pad_ = 0.0f;
                    uCnsShakeCtrl* pShakeCtrl = findNearestCnsShakeCtrl(static_cast<s32>(JntNo));
                    if (pShakeCtrl != nullptr) {
                        pShakeCtrl->shake(mDir);
                    }
                }
            }
        }
    } else {
        if ((mpModel->mObjStatus & 32ul) == 0) {
            if (mCurrentResNo != ResourceNo) {
                rShakeCtrl* t0 = mpBank[ResourceNo];
                if (mpResource != nullptr) {
                    mpResource->release();
                    mpResource = nullptr;
                }
                if (t0 != nullptr) {
                    mpResource = t0;
                    t0->addRef();
                    initShakeCtrl();
                    mCurrentResNo = ResourceNo;
                    mDir.x = shakeDir.x;
                    mDir.y = shakeDir.y;
                    mDir.z = shakeDir.z;
                    mDir.pad_ = 0.0f;
                    uCnsShakeCtrl* pShakeCtrl = findNearestCnsShakeCtrl(static_cast<s32>(JntNo));
                    if (pShakeCtrl != nullptr) {
                        pShakeCtrl->shake(mDir);
                    }
                } else {
                    initShakeCtrl();
                    mCurrentResNo = ResourceNo;
                    mDir.x = shakeDir.x;
                    mDir.y = shakeDir.y;
                    mDir.z = shakeDir.z;
                    mDir.pad_ = 0.0f;
                    uCnsShakeCtrl* pShakeCtrl = findNearestCnsShakeCtrl(static_cast<s32>(JntNo));
                    if (pShakeCtrl != nullptr) {
                        pShakeCtrl->shake(mDir);
                    }
                }
            } else {
                mDir.x = shakeDir.x;
                mDir.y = shakeDir.y;
                mDir.z = shakeDir.z;
                mDir.pad_ = 0.0f;
                uCnsShakeCtrl* pShakeCtrl = findNearestCnsShakeCtrl(static_cast<s32>(JntNo));
                if (pShakeCtrl != nullptr) {
                    pShakeCtrl->shake(mDir);
                }
            }
        }
    }
}

void cpShakeCtrl::shake(cHitInfo* pHitInfo, bool force_shake, s32 ResourceNo) {
    if (pHitInfo == nullptr) {
        return;
    }
    shake(pHitInfo->getAttackParam(), pHitInfo->mpDfdGeom->mpSrcGeom, pHitInfo->mpAtkModel, pHitInfo->mpDfdModel, force_shake, static_cast<u32>(ResourceNo));
}

void cpShakeCtrl::shake(const cAttackParam* pAttackParam, const cCollGeom* pDfdGeom, uDDOModel* pAtkModel, uDDOModel* pDfdModel, bool force_shake, u32 ResourceNo) {
    if (pAttackParam == nullptr || pDfdGeom == nullptr || pAtkModel == nullptr || pDfdModel == nullptr) {
        return;
    }
    bool ShakeOn = true;
    bool ShakeLR = (pAttackParam->mFlag3 & 0x8000000) != 0;
    if ((pAttackParam->mFlag3 & 0x10000) != 0) {
        ShakeOn = false;
    }
    if (!ShakeOn && !force_shake) {
        return;
    }
    u32 ShakeJntNo = 0;
    uModel::Joint* pJnt0 = pDfdModel->getJointFromNo(pDfdGeom->mJnt0);
    uModel::Joint* pJnt1;
    f32 len0 = 3.40282347e+38f;
    f32 len1 = 3.40282347e+38f;
    if (pJnt0 != nullptr) {
        len0 = (pJnt0->getWorldPos() - pAtkModel->getWorldPos()).lengthSq();
    }
    pJnt1 = pDfdModel->getJointFromNo(pDfdGeom->mJnt1);
    if (pJnt1 != nullptr) {
        len1 = (pJnt1->getWorldPos() - pAtkModel->getWorldPos()).lengthSq();
    }
    if (pJnt0 != nullptr && pJnt1 == nullptr) {
        ShakeJntNo = pJnt0->getNo();
    } else if (pJnt0 == nullptr && pJnt1 != nullptr) {
        ShakeJntNo = pJnt1->getNo();
    } else if (pJnt0 != nullptr && pJnt1 != nullptr) {
        if (len0 < len1) {
            ShakeJntNo = pJnt0->getNo();
        } else {
            ShakeJntNo = pJnt1->getNo();
        }
    }
    mDir = pDfdModel->getWorldPos() - pAtkModel->getWorldPos();
    if (mDir.length() < 1.1920929e-07f) {
        mDir = pDfdModel->getWorldMatrix(-1).m[2] * -1.0f;
    }
    if (mDir.length() > 0.01f) {
        mDir.setLength(1.0f);
        if (pAttackParam->mAttackID == 8) {
            mDir.x = -mDir.x;
            mDir.y = -1.0f;
            mDir.z = -mDir.z;
        } else {
            mDir.y = 0.0f;
        }
        if (ShakeLR) {
            f32 z = mDir.z;
            mDir.z = mDir.x;
            mDir.x = -z;
        }
        shake(ShakeJntNo, mDir, ResourceNo);
    }
}

void cpShakeCtrl::shake(cHitInfoAfter* pHitInfo, bool force_shake, s32 ResourceNo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAtkModel == nullptr) {
        shake(pHitInfo->mCommonInfo.mpAttackParam, pHitInfo->mCommonInfo.mpDfdCollGeom, pHitInfo->mCommonInfo.mpShlOwnerModel, pHitInfo->mCommonInfo.mpDfdModel, force_shake, static_cast<u32>(ResourceNo));
    } else {
        shake(pHitInfo->mCommonInfo.mpAttackParam, pHitInfo->mCommonInfo.mpDfdCollGeom, pHitInfo->mCommonInfo.mpAtkModel, pHitInfo->mCommonInfo.mpDfdModel, force_shake, static_cast<u32>(ResourceNo));
    }
}

const MtDTI& cpShakeCtrl::getDTI() const {
    return cpShakeCtrl::DTI;
}

template MtTypedArray<uCnsShakeCtrl>::~MtTypedArray();

