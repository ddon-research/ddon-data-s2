// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpLayout.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "nLayout.h"
#include "rLayoutGroupParam.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHumanEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpLayout::getDTI() const {
    return cpLayout::DTI;
}

void* cpLayout::operator new(size_t sz, u32 align) {
    return cpLayout::getAllocator()->memAlloc(sz, align, cpLayout::DTI.getID());
}

cpLayout::cpLayout() {
    DDON_STUB("cpLayout::cpLayout")
    /* stub */
}

cpLayout::~cpLayout() {
}

void cpLayout::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpLayout::setup() {
    this->cpComponent::setup();
}

void cpLayout::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

bool cpLayout::invalidGroupKill() {
    // Approximate from the ELF
    uDDOModel* t0 = sTalkManager::getInstance()->getTalkTarget();
    if (mpModel != t0) {
        if (mpModel != nullptr) {
            if (mpGroupParam != nullptr) {
                if (mpGroupParam->isValidGroup()) {
                    if ((mpModel->mUnitId & 1026u) != 0) {
                        if (!mpModel->isDead()) {
                            if (mpGroupParam->isResetList()) {
                                if (mpModel != nullptr) {
                                    if (mpModel->getCtrl() != nullptr) {
                                        if (!mpModel->getCtrl()->mIsFadeOut) {
                                            mpModel->getCtrl()->setFadeOut();
                                        }
                                    }
                                }
                            } else {
                                if (mpGroupParam->isDieStageBoss()) {
                                    if (mpModel->getCtrl() != nullptr) {
                                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpModel->getCtrl()) + 652)) != 7) {
                                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpModel->getCtrl()) + 676) = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    return false;
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

inline void cpLayout::setFadeOut() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mpCtrl == nullptr) {
        return;
    }
    if (mpModel->mpCtrl->mIsFadeOut) {
        return;
    }
    mpModel->mpCtrl->setFadeOut();
}

__attribute__((weak)) void cpLayout::callbackDie() {
    DDON_STUB("cpLayout::callbackDie")
    /* stub */
}

__attribute__((weak)) bool cpLayout::isInsideLifeArea() {
    DDON_STUB("cpLayout::isInsideLifeArea")
    return {};
}

__attribute__((weak)) bool cpLayout::isInsideLifeArea(const MtVector3& pos) {
    if (mpGroupParam == nullptr) {
        return true;
    }
    MtVector3 real_pos = sWorldOffset::getInstance()->getRealPos(pos);
    return mpGroupParam->isLifeAreaInside(real_pos);
}

__attribute__((weak)) f32 cpLayout::distNearLifeAreaCenter(const MtVector3& pos) {
    if (mpGroupParam == nullptr) {
        return 3.40282347e+38f;
    }
    MtVector3 real_pos = sWorldOffset::getInstance()->getRealPos(pos);
    return mpGroupParam->distNearLifeAreaCenter(real_pos);
}

inline cpLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpLayout::MyDTI cpLayout::DTI("cpLayout", &::cpComponent::DTI, 112ul, 0u, 0u);

__attribute__((weak)) MtObject* cpLayout::MyDTI::newInstance() const {
    DDON_STUB("cpLayout::MyDTI::newInstance")
    return nullptr;
}

