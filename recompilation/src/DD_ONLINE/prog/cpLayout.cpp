// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpLayout.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLayoutGroupParam.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHumanEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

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

inline cpLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpLayout::MyDTI cpLayout::DTI("cpLayout", &::cpComponent::DTI, 112ul, 0u, 0u);

MtObject* cpLayout::MyDTI::newInstance() const {
    return new (16u) cpLayout;
}

void* cpLayout::operator new(size_t sz, u32 align) {
    return cpLayout::getAllocator()->memAlloc(sz, align, cpLayout::DTI.getID());
}

cpLayout::cpLayout() {
    mpModel = nullptr;
    mLayoutId = nLayout::stLayoutID(1023u, 65535u);
    mSetNo = -1;
    mpGroupParam = nullptr;
    mSplitId = nLayout::stSplitID(0u, 0u);
    mQuestId = 0;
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
                                    uControlEnemy* pCtrlEnemy = static_cast<uControlEnemy*>(mpModel->getCtrl());
                                    if (pCtrlEnemy != nullptr) {
                                        if (pCtrlEnemy->mTargetType != 7) {
                                            pCtrlEnemy->mIsDieStageBossDispOff = true;
                                        }
                                    }
                                    return false;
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

void cpLayout::callbackDie() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mIsEnemy) {
        sSetManager::getInstance()->notifyEmKilled(mLayoutId, getSetNo(), mpModel->getCtrl(), static_cast<u32>(static_cast<uEnemy*>(mpModel)->getEnemyEnumID()));
    } else {
        if (mpModel->mIsHumanEnemy) {
            sSetManager::getInstance()->notifyEmKilled(mLayoutId, getSetNo(), mpModel->getCtrl(), static_cast<u32>(static_cast<uHumanEnemy*>(mpModel)->getEnemyEnumID()));
        }
    }
}

bool cpLayout::isInsideLifeArea() {
    if (mpModel != nullptr && mpGroupParam != nullptr) {
        MtVector3 pos = sWorldOffset::getInstance()->getRealPos(mpModel->getWorldPos());
        return mpGroupParam->isLifeAreaInside(pos);
    }
    return true;
}

bool cpLayout::isInsideLifeArea(const MtVector3& pos) {
    if (mpGroupParam == nullptr) {
        return true;
    }
    MtVector3 real_pos = sWorldOffset::getInstance()->getRealPos(pos);
    return mpGroupParam->isLifeAreaInside(real_pos);
}

f32 cpLayout::distNearLifeAreaCenter(const MtVector3& pos) {
    if (mpGroupParam == nullptr) {
        return 3.40282347e+38f;
    }
    MtVector3 real_pos = sWorldOffset::getInstance()->getRealPos(pos);
    return mpGroupParam->distNearLifeAreaCenter(real_pos);
}

const MtDTI& cpLayout::getDTI() const {
    return cpLayout::DTI;
}

