// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm011400.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cpActionRequest.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sEnemyManager.h"
#include "../../XFramework/sMain.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm2Leg.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEm011400::getDTI() const {
    return uEm011400::DTI;
}

void uEm011400::setup() {
    this->uEnemy::setup();
    cContextInstance* pCon = getContextInst();
    if (pCon == nullptr) {
        return;
    }
    if (!this->uDDOModel::mIsEnemy) {
        return;
    }
    if (reinterpret_cast<cContextInstEm*>(pCon)->mIsAllreadyInitLifespan) {
        mLifespan = static_cast<cContextInstEm*>(pCon)->getLifespan();
    } else {
        f32 t0 = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_EROSION_LIFESPAN_MAN_EATER);
        mLifespan = t0;
        reinterpret_cast<cContextInstEm*>(pCon)->mLifespan = mLifespan;
        reinterpret_cast<cContextInstEm*>(pCon)->mIsAllreadyInitLifespan = true;
    }
}

void uEm011400::move() {
    this->uCharacter::move();
    if (mEnemyResID != nEnemy::EM_MAN_EATER) {
        return;
    }
    mLifespan = mLifespan - sMain::getInstance()->mDeltaTime;
    if (isDeadDying()) {
        mIsDying = true;
        cContextInstance* pCon = getContextInst();
        if (pCon != nullptr) {
            if (this->uDDOModel::mIsEnemy) {
                reinterpret_cast<cContextInstEm*>(pCon)->mLifespan = mLifespan;
            }
        }
        if (isMaster()) {
            if (0.0f >= mLifespan) {
                if (!mIsDying) {
                    getActionRequestPtr()->mRequestActionReq = 8296;
                    mIsDying = true;
                }
            }
        }
    } else {
        cContextInstance* pCon = getContextInst();
        if (pCon != nullptr) {
            if (this->uDDOModel::mIsEnemy) {
                reinterpret_cast<cContextInstEm*>(pCon)->mLifespan = mLifespan;
            }
        }
        if (isMaster()) {
            if (0.0f >= mLifespan) {
                if (!mIsDying) {
                    getActionRequestPtr()->mRequestActionReq = 8296;
                    mIsDying = true;
                }
            }
        }
    }
}

inline uEm011400::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm011400::MyDTI uEm011400::DTI("uEm011400", &::uEm2Leg::DTI, 23744ul, 0u, 0u);

MtObject* uEm011400::MyDTI::newInstance() const {
    return new (16u) uEm011400;
}

