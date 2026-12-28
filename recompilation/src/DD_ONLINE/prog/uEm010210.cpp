// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm010210.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cThinkMgr.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpEnemyThink.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sEnemyManager.h"
#include "../../XFramework/sMain.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm4Leg.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uEm010210::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm010210::MyDTI uEm010210::DTI("uEm010210", &::uEm4Leg::DTI, 23744ul, 0u, 0u);

MtObject* uEm010210::MyDTI::newInstance() const {
    return new (16u) uEm010210;
}

void uEm010210::setup() {
    this->uEnemy::setup();
    cContextInstance* pCon = getContextInst();
    if (pCon == nullptr) {
        return;
    }
    if (!this->uDDOModel::mIsEnemy) {
        return;
    }
    reinterpret_cast<cContextInstEm*>(pCon)->mBellowTimer = 0.0f;
}

void uEm010210::move() {
    // workaround
    enum {
        ACT_ATK_NEAR_04 = 4100,
    };
    uEm4Leg::move();
    cContextInstance* pCon = getContextInst();
    if (pCon != nullptr && isEnemy()) {
        cContextInstEm* pConEm = static_cast<cContextInstEm*>(pCon);
        cpActionManager* pActionMgr = getActMgrPtr();
        if (pActionMgr != nullptr) {
            if (pActionMgr->getActionNo() == ACT_ATK_NEAR_04) {
                pConEm->setBellowTimer(0.0f);
                pConEm->setFirstBellow(true);
            } else {
                bool count_time = true;
                if (getOcdCtrlPtr() != nullptr) {
                    if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_GOOD_PHYS_ATK)) {
                        count_time = false;
                    }
                }
                f32 time = pConEm->getBellowTimer();
                if (getThinkMode() == nEnemy::EM_THINK_MODE_BATTLE) {
                    if (count_time) {
                        time += sMain::getInstance()->getDeltaTime();
                    }
                } else {
                    time = 0.0f;
                }
                pConEm->setBellowTimer(time);
                if (time > 150.0f) {
                    bool found = false;
                    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
                        uDDOModel* pModel = sEnemyManager::getInstance()->getUnit<uDDOModel>(i);
                        if (pModel == nullptr || pModel == this) {
                            continue;
                        }
                        if (!pModel->isEnemy()) {
                            continue;
                        }
                        uEnemy* pEm = static_cast<uEnemy*>(pModel);
                        if (pEm->getEnemyID() == 0x10210) {
                            cpActionManager* pActMgr = pEm->getActMgrPtr();
                            if (pActMgr != nullptr && pActMgr->getActionNo() == ACT_ATK_NEAR_04) {
                                found = true;
                                break;
                            }
                        }
                    }
                    if (found) {
                        if ((pActionMgr->getActionNo() & 0xf000) == 0 && isObjStatus(0x1)) {
                            getActionRequestPtr()->requestAction(ACT_ATK_NEAR_04);
                            if (mpEnemyThink != nullptr) {
                                mpEnemyThink->getcThink()->startMainThinkTbl();
                            }
                        }
                    }
                }
            }
        }
    }
}

const MtDTI& uEm010210::getDTI() const {
    return uEm010210::DTI;
}

