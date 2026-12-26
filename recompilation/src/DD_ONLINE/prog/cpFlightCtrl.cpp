// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpFlightCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cCharParamEnemy.h"
#include "cCharParamEnemyFly.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpOcdCtrl.h"
#include "cpScrCollision.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpFlightCtrl::getDTI() const {
    return cpFlightCtrl::DTI;
}

void* cpFlightCtrl::operator new(size_t sz, u32 align) {
    return cpFlightCtrl::getAllocator()->memAlloc(sz, align, cpFlightCtrl::DTI.getID());
}

cpFlightCtrl::cpFlightCtrl() {
    mGroundHeight = 0.0f;
    mTargetHeight = 0.0f;
    mEnableFlight = true;
    mEnableAltitude = true;
    mEnableCircle = true;
    mHoveringLevel = 0;
    mHoveringLevelMax = 0;
    mBaseFlyAltitude = 0.0f;
    mBaseHoverAltitude[3] = 0.0f;
    mBaseFlySpeed = 0.0f;
    mBaseHoverAltitude[1] = 0.0f;
    mBaseHoverAltitude[2] = 0.0f;
    mBaseHoverSpeed = 0.0f;
    mBaseHoverAltitude[0] = 0.0f;
    mHoveringLevelRange = 50.0f;
    mHoveringBaseMode = 0;
    mHoveringBaseHeight = 1000.0f;
    mpModel = nullptr;
}

cpFlightCtrl::~cpFlightCtrl() {
    DDON_STUB("cpFlightCtrl::~cpFlightCtrl")
    /* stub */
}

void cpFlightCtrl::setup() {
    this->cpComponent::setup();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            pModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpFlightCtrl::update, "");
        }
    }
}

__attribute__((weak)) void cpFlightCtrl::update() {
    DDON_STUB("cpFlightCtrl::update")
    /* stub */
}

void cpFlightCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpFlightCtrl::setCharParamEnemyFly(cCharParamEnemy* pParam) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cCharParamEnemyFly::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return;
        }
    }
    cCharParamEnemyFly* ptr = static_cast<cCharParamEnemyFly*>(pParam);
    mBaseHoverSpeed = ptr->mHoverSpeed;
    mBaseHoverAltitude[0] = ptr->mHoverAltitude[0];
    mBaseHoverAltitude[1] = ptr->mHoverAltitude[1];
    mBaseHoverAltitude[2] = ptr->mHoverAltitude[2];
    mBaseHoverAltitude[3] = ptr->mHoverAltitude[3];
    mHoveringLevelMax = ptr->mHoverLevelMax;
    mHoveringLevelRange = static_cast<float>(ptr->mHoverLevelRange);
    mBaseFlySpeed = ptr->mFlySpeed;
    mBaseFlyAltitude = ptr->mFlyAltitude;
}

__attribute__((weak)) void cpFlightCtrl::controlAltitude() {
    DDON_STUB("cpFlightCtrl::controlAltitude")
    /* stub */
}

void cpFlightCtrl::contextInstanceCustomWork() {
    // Approximate from the ELF
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->isEnable()) {
        if (t0->isMaster()) {
            u16 t1 = cContextInterface::getCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
            if (mHoveringBaseMode == 0) {
                cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, static_cast<u16>(((static_cast<unsigned long>(t1 & 63743) | static_cast<unsigned long>(((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 92)) * 256) & 256)) | static_cast<unsigned long>(((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 92)) * 256) & 512)) | 1024ul));
            } else {
                cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, static_cast<u16>((static_cast<unsigned long>(t1 & 63743) | static_cast<unsigned long>(((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 92)) * 256) & 256)) | static_cast<unsigned long>(((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 92)) * 256) & 512)));
            }
        } else {
            mHoveringLevel = 0;
            u16 t2 = cContextInterface::getCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
            if (((static_cast<unsigned long>(t2) >> 8) & 1ul) != 0) {
                s32 t3 = mHoveringLevel;
                mHoveringLevel = t3 + 1;
                if (((static_cast<unsigned long>(t2) >> 8) & 2ul) != 0) {
                    mHoveringLevel = t3 + 3;
                }
                if (((static_cast<unsigned long>(t2) >> 8) & 4ul) != 0) {
                    mHoveringBaseMode = 0;
                } else {
                    mHoveringBaseMode = 1;
                    mHoveringBaseHeight = 1000.0f;
                }
            } else {
                if (((static_cast<unsigned long>(t2) >> 8) & 2ul) != 0) {
                    mHoveringLevel = mHoveringLevel + 2;
                }
                if (((static_cast<unsigned long>(t2) >> 8) & 4ul) != 0) {
                    mHoveringBaseMode = 0;
                } else {
                    mHoveringBaseMode = 1;
                    mHoveringBaseHeight = 1000.0f;
                }
            }
        }
    }
}

MtObject* cpFlightCtrl::MyDTI::newInstance() const {
    return new (16u) cpFlightCtrl;
}

const MtDTI& cpFlightCtrl::cSpeedCtrl::getDTI() const {
    return cpFlightCtrl::cSpeedCtrl::DTI;
}

cpFlightCtrl::cSpeedCtrl::~cSpeedCtrl() {
}

MtObject* cpFlightCtrl::cSpeedCtrl::MyDTI::newInstance() const {
    return new (16u) cpFlightCtrl::cSpeedCtrl;
}

inline cpFlightCtrl::cSpeedCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpFlightCtrl::cSpeedCtrl::MyDTI cpFlightCtrl::cSpeedCtrl::DTI("cpFlightCtrl::cSpeedCtrl", &::MtObject::DTI, 24ul, 0u, 0u);

inline cpFlightCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpFlightCtrl::MyDTI cpFlightCtrl::DTI("cpFlightCtrl", &::cpComponent::DTI, 224ul, 0u, 0u);

