// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cpLockOn.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDelegate.h"
#include "cGeneralPoint.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "rJointInfo.h"
#include "sGeneralPoint.h"
#include "sLockOnManager.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cpLockOn::cLockOnTarget::MyDTI::newInstance() const {
    return new (16u) cpLockOn::cLockOnTarget;
}

cpLockOn::cLockOnTarget::cLockOnTarget() {
    mBaseRadius = 0.0f;
    mBaseDir = MtVector3::AxisZ;
    mOfsPos = MtVector3::Zero;
    mCalcOfsPos = false;
    mAttr = 0;
    mJointInfoID = 0;
    mLockOnState = nLockOnTarget::STATE_NORMAL;
}

MtObject* cpLockOn::MyDTI::newInstance() const {
    return new (16u) cpLockOn;
}

void* cpLockOn::operator new(size_t sz, u32 align) {
    return cpLockOn::getAllocator()->memAlloc(sz, align, cpLockOn::DTI.getID());
}

cpLockOn::cpLockOn() {
    mpResource = nullptr;
    mpModel = nullptr;
    sLockOnManager::getInstance()->registerLockOn(this);
    mNoEntry = false;
    mRequestLockOffAll = nLockOnTarget::STATE_NONE;
}

cpLockOn::~cpLockOn() {
    releaseLockOnTarget();
    if (sLockOnManager::getInstance() != nullptr) {
        sLockOnManager::getInstance()->unregisterLockOn(this);
    }
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void cpLockOn::unregister() {
    releaseLockOnTarget();
    if (sLockOnManager::getInstance() == nullptr) {
        return;
    }
    sLockOnManager::getInstance()->unregisterLockOn(this);
}

void cpLockOn::setup() {
    cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    if (mpModel != nullptr && mpModel->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
        if (pModel != nullptr) {
            pModel->after.add(this, &cpLockOn::update, "");
            pModel->after.add(this, &cpLockOn::after, "");
        }
    }
}

void cpLockOn::update() {
    if (!mActive) {
        return;
    } else {
        switch (mRequestLockOffAll) {
            case nLockOnTarget::STATE_NONE:
            {
                u32 v8_0 = mArray.mLength;
                if (v8_0 != 0) {
                    MtObject* * v8_1 = mArray.getBuffer();
                    for (unsigned int i8_2 = 0;;) {
                        if (v8_1[static_cast<int>(i8_2)] != nullptr) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v8_1[static_cast<int>(i8_2)]) + 144)) != 0) {
                                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v8_1[static_cast<int>(i8_2)]) + 82) = 0;
                            } else {
                                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v8_1[static_cast<int>(i8_2)]) + 82) = 1;
                            }
                        }
                        if (v8_0 != (i8_2 + 1u)) {
                            i8_2 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                break;
            }
            case nLockOnTarget::STATE_ALL_OFF:
            {
                u32 v5_0 = mArray.mLength;
                if (v5_0 != 0) {
                    MtObject* * v5_1 = mArray.getBuffer();
                    for (unsigned int i5_2 = 0;;) {
                        if (v5_1[static_cast<int>(i5_2)] != nullptr) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v5_1[static_cast<int>(i5_2)]) + 82) = 0;
                        }
                        if (v5_0 != (i5_2 + 1u)) {
                            i5_2 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                break;
            }
            case nLockOnTarget::STATE_ALL_REF_ON:
            {
                u32 v2_0 = mArray.mLength;
                if (v2_0 != 0) {
                    MtObject* * v2_1 = mArray.getBuffer();
                    for (unsigned int i2_2 = 0;;) {
                        if (v2_1[static_cast<int>(i2_2)] != nullptr) {
                            *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v2_1[static_cast<int>(i2_2)]) + 81) = 257;
                        }
                        if (v2_0 != (i2_2 + 1u)) {
                            i2_2 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                break;
            }
            case nLockOnTarget::STATE_ALL_REF_OFF:
            {
                u32 v0_0 = mArray.mLength;
                if (v0_0 != 0) {
                    MtObject* * v0_1 = mArray.getBuffer();
                    for (unsigned int i0_2 = 0;;) {
                        if (v0_1[static_cast<int>(i0_2)] != nullptr) {
                            *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 81) = 0;
                        }
                        if (v0_0 != (i0_2 + 1u)) {
                            i0_2 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    mRequestLockOffAll = nLockOnTarget::STATE_NONE;
}

void cpLockOn::after() {
    if (!mActive) {
        return;
    }
    if (mArray.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        updateLockOnTarget(static_cast<cLockOnTarget*>(mArray.getBuffer()[static_cast<int>(i)]));
        i += 1u;
    } while (i < mArray.mLength);
}

void cpLockOn::kill() {
    releaseLockOnTarget();
}

void cpLockOn::releaseLockOnTarget() {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (sGeneralPoint::getInstance() != nullptr) {
        u32 num = mArray.length();
        for (u32 i = 0; i < num; i++) {
            sGeneralPoint::getInstance()->releasePoint(mArray[i]);
        }
    }
    mArray.erase();
}

void cpLockOn::setResource(rJointInfo* pRes) {
    releaseLockOnTarget();
    mpResource = pRes;
    if (pRes != nullptr) {
        pRes->addRef();
    }
    loadLockOnTarget();
}

__attribute__((weak)) void cpLockOn::loadLockOnTarget() {
    DDON_STUB("cpLockOn::loadLockOnTarget")
    /* stub */
}

cpLockOn::cLockOnTarget* cpLockOn::getLockOnTarget(u32 index) {
    if (index < mArray.mLength) {
        return static_cast<cLockOnTarget*>(mArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

void cpLockOn::setGpCategory(s32 category) {
    for (u32 i = 0; i < mArray.length(); i++) {
        cLockOnTarget* p_lockon = mArray[i];
        if (p_lockon != nullptr) {
            p_lockon->setReqCategory(category);
        }
    }
}

void cpLockOn::callbackRegisterLockOnTarget() {
    if (!mActive) {
        return;
    }
    if (mNoEntry) {
        return;
    }
    if (mpModel != nullptr) {
        if (mpModel->isEnable()) {
            if (mArray.mLength == 0) {
                return;
            }
        } else {
            return;
        }
    } else {
        if (mArray.mLength == 0) {
            return;
        }
    }
    u32 i = 0;
    do {
        sLockOnManager::getInstance()->add(static_cast<cLockOnTarget*>(mArray.getBuffer()[static_cast<int>(i)]));
        i += 1u;
    } while (i < mArray.mLength);
}

void cpLockOn::move() {
}

void cpLockOn::sync() {
}

void cpLockOn::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpLockOn::updateLockOnTarget(cpLockOn::cLockOnTarget* pLockOnTarget) {
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (pLockOnTarget == nullptr) {
        return;
    }
    uModel::Joint* pJnt = nullptr;
    if (pLockOnTarget->mJntNo != 0xff) {
        pJnt = mpModel->getJointFromNo(pLockOnTarget->mJntNo);
    }
    const MtMatrix* p_mtx;
    if (pJnt != nullptr) {
        p_mtx = &pJnt->mWmat;
    } else {
        p_mtx = &mpModel->getWorldMatrix(-1);
    }
    f32 scale = 1.0f;
    if (p_owner != nullptr) {
        scale = p_mtx->m[0].length();
    }
    pLockOnTarget->mRadius = pLockOnTarget->mBaseRadius * scale;
    pLockOnTarget->mAngle = pLockOnTarget->mBaseDir.transformNormal(*p_mtx);
    if (pLockOnTarget->mCalcOfsPos) {
        pLockOnTarget->mPos = pLockOnTarget->mOfsPos.transform(*p_mtx);
    } else {
        pLockOnTarget->mPos = p_mtx->pos();
    }
}

void cpLockOn::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::cpLockOn::getResource), reinterpret_cast<MT_MFUNC>(&::cpLockOn::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mArray", static_cast<MtObject*>(&mArray), 0u, 0u);
}

static auto ddon_emit_0x01a5c100 __attribute__((used)) = &cpLockOn::getResource;

void cpLockOn::requestLockOnTargetRefAll(bool flag) {
    if (flag) {
        mRequestLockOffAll = nLockOnTarget::STATE_ALL_REF_ON;
    } else {
        mRequestLockOffAll = nLockOnTarget::STATE_ALL_REF_OFF;
    }
}

void cpLockOn::requestLockOnTargetAllOff() {
    mRequestLockOffAll = nLockOnTarget::STATE_ALL_OFF;
}

void cpLockOn::setLockOnTargetState(u32 jointInfoID, nLockOnTarget::LOCKON_TARGET_STATE state) {
    u32 length = mArray.mLength;
    if (length != 0) {
        MtObject* * v0_4 = mArray.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            cLockOnTarget* pLockOn = static_cast<cLockOnTarget*>(v0_4[static_cast<int>(i0_2)]);
            if (pLockOn != nullptr) {
                if (pLockOn->mJointInfoID == jointInfoID) {
                    pLockOn->mLockOnState = state;
                    return;
                }
            }
            if ((i0_2 + 1u) < length) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
}

const MtDTI& cpLockOn::getDTI() const {
    return cpLockOn::DTI;
}

void cpLockOn::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

const MtDTI& cpLockOn::cLockOnTarget::getDTI() const {
    return cpLockOn::cLockOnTarget::DTI;
}

inline cpLockOn::cLockOnTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpLockOn::cLockOnTarget::MyDTI cpLockOn::cLockOnTarget::DTI("cpLockOn::cLockOnTarget", &::cGeneralPoint::DTI, 160ul, 0u, 0u);

inline cpLockOn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpLockOn::MyDTI cpLockOn::DTI("cpLockOn", &::cpComponent::DTI, 136ul, 0u, 0u);

template MtTypedArray<cpLockOn::cLockOnTarget>::~MtTypedArray();

