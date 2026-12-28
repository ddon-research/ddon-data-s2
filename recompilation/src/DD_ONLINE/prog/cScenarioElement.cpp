// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cScenarioElement.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "cFSMRelate.h"
#include "cNetSessionManager.h"
#include "cScenario.h"
#include "cpActionManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sFlag.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sScenario.h"
#include "sSoundManager.h"
#include "uDDOModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cScenarioArg_AreaJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cScenarioArg_AreaJump::MyDTI cScenarioArg_AreaJump::DTI("cScenarioArg_AreaJump", &::cScenarioArg::DTI, 64ul, 0u, 0u);

inline cScenarioArg_BootFSM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cScenarioArg_BootFSM::MyDTI cScenarioArg_BootFSM::DTI("cScenarioArg_BootFSM", &::cScenarioArg::DTI, 96ul, 0u, 0u);

SCENARIO_ACTION_FUNC_MAIN cScenarioElement::getActionMain(SCENARIO_TASK_ENUM task) {
    if (task == SCENARIO_TASK_FSM) {
        return &::cScenarioArg_BootFSM::actionMain;
    } else {
        if (task == SCENARIO_TASK_DOOR) {
            return &::cScenarioArg_AreaJump::actionMain;
        } else {
            return nullptr;
        }
    }
}

SCENARIO_ACTION_RETURN cScenarioArg_AreaJump::actionMain(cScenarioArg* _pArg) {
    if (_pArg == nullptr) {
        return SCENARIO_ACTION_RETURN_FINISH;
    }
    cScenarioArg_AreaJump* pArg = static_cast<cScenarioArg_AreaJump*>(_pArg->cast(cScenarioArg_AreaJump::DTI));
    if (pArg == nullptr) {
        return SCENARIO_ACTION_RETURN_FINISH;
    }
    callback(pArg, 0, 0, 0, 0.0f);
    return SCENARIO_ACTION_RETURN_CONTINUE;
}

SCENARIO_ACTION_RETURN cScenarioArg_BootFSM::actionMain(cScenarioArg* _pArg) {
    if (_pArg == nullptr) {
        return SCENARIO_ACTION_RETURN_FINISH;
    }
    cScenarioArg_BootFSM* pArg = static_cast<cScenarioArg_BootFSM*>(_pArg->cast(cScenarioArg_BootFSM::DTI));
    if (pArg == nullptr) {
        return SCENARIO_ACTION_RETURN_FINISH;
    }
    u32 starter = 1000;
    cScenario* pSce = pArg->getScenario();
    if (pSce != nullptr) {
        cAreaHit* pArea = pSce->getArea();
        if (pArea != nullptr) {
            u32 detect = pArea->getDetectionInfo();
            if (detect & 1) {
                starter = 0;
            } else if (detect & 2) {
                starter = 1;
            } else if (detect & 4) {
                starter = 2;
            } else if (detect & 8) {
                starter = 3;
            } else if (detect & 0x20) {
                starter = 10;
            }
        }
    }
    callback(pArg, 0, starter, 0, 0.0f);
    return SCENARIO_ACTION_RETURN_CONTINUE;
}

SCENARIO_ACTION_FUNC_END cScenarioElement::getActionEnd(SCENARIO_TASK_ENUM task) {
    return nullptr;
}

MtObject* cScenarioArg_AreaJump::MyDTI::newInstance() const {
    return new (16u) cScenarioArg_AreaJump(nullptr);
}

void* cScenarioArg_AreaJump::operator new(size_t sz, u32 align) {
    return cScenarioArg_AreaJump::getAllocator()->memAlloc(sz, align, cScenarioArg_AreaJump::DTI.getID());
}

cScenarioArg_AreaJump::cScenarioArg_AreaJump(cScenario* pSce) : cScenarioArg(pSce) {
    mStageNo = 100;
    mPosNo = 0;
}

cScenarioArg_AreaJump::~cScenarioArg_AreaJump() {
    sScenario::getInstance()->deleteSystemMsg();
}

cScenarioArg& cScenarioArg_AreaJump::operator=(const cScenarioArg& s) {
    mStageNo = static_cast<const cScenarioArg_AreaJump&>(s).mStageNo;
    mPosNo = static_cast<const cScenarioArg_AreaJump&>(s).mPosNo;
    return *this;
}

void cScenarioArg_AreaJump::createProperty(MtPropertyList& s) {
    this->cScenarioArg::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosNo", &mPosNo, 0u, 0u);
}

MtUI* cScenarioArg_AreaJump::createUI(MtProperty& prop) {
    return this->cScenarioArg::createUI(prop);
}

void cScenarioArg_AreaJump::callback(MtObject* pOwner, s32 pl_no, u32, s32, f32) {
    if (sFlag::getInstance()->chkFlag_Status(0)) {
        return;
    }
    cScenarioArg_AreaJump* pArg = static_cast<cScenarioArg_AreaJump*>(pOwner->cast(cScenarioArg_AreaJump::DTI));
    if (pArg == nullptr) {
        return;
    }
    aStage* t0 = static_cast<aStage*>(sArea::getInstance()->getArea(2));
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isEnableStageJumpSce(pArg->mStageNo)) {
        u32 textNo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true) ? 373 : 79;
        sScenario::getInstance()->createSystemMsg(textNo);
        return;
    }
    if (sPlayerManager::getInstance() != nullptr) {
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl != nullptr) {
            if (pPl->getActMgrPtr()->getActionNo() == 373) {
                return;
            }
        }
    }
    if (sMenu::getInstance()->isChangeServer()) {
        return;
    }
    cScenario* pSce = pArg->getScenario();
    if (pSce != nullptr) {
        cAreaHit* pArea = pSce->getArea();
        if (pArea != nullptr) {
            if (sPlayerManager::getInstance() != nullptr) {
                uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
                if (pPl != nullptr) {
                    if ((pArea->getDetectionInfo() & 1u) == 0u) {
                        return;
                    }
                }
            }
            if (sArea::getInstance() != nullptr) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isExistStage(pArg->mStageNo)) {
                    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                        if (sGame::getInstance()->getStageNo() == static_cast<s32>(pArg->mStageNo)) {
                            static_cast<aStage*>(sArea::getInstance()->getArea(2))->requestWarp(pArg->mPosNo, aStage::WARP_TYPE_SCR_DOOR);
                        } else {
                            sGame::getInstance()->reqJumpStageFromLobby(pArg->mStageNo, pArg->mPosNo);
                        }
                    } else {
                        sGame::getInstance()->reqJumpStageFromStage(pArg->mStageNo, pArg->mPosNo);
                    }
                }
            }
        }
    }
}

MtObject* cScenarioArg_BootFSM::MyDTI::newInstance() const {
    return new (16u) cScenarioArg_BootFSM(nullptr);
}

void* cScenarioArg_BootFSM::operator new(size_t sz, u32 align) {
    return cScenarioArg_BootFSM::getAllocator()->memAlloc(sz, align, cScenarioArg_BootFSM::DTI.getID());
}

cScenarioArg_BootFSM::cScenarioArg_BootFSM(cScenario* pSce) : cScenarioArg(static_cast<cScenario*>(nullptr)) {
    mTouchType = 0;
}

cScenarioArg_BootFSM::~cScenarioArg_BootFSM() {
    if (mFSMList.mLength != 0) {
        u32 v0_0 = mFSMList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mFSMList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mFSMList.mpArray[i0_3];
                v1_0 = mFSMList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mFSMList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mFSMList.mpArray));
    }
    mFSMList.mpArray = nullptr;
    mFSMList.mBufsiz = 0;
    mFSMList.mLength = 0;
}

cScenarioArg& cScenarioArg_BootFSM::operator=(const cScenarioArg& s) {
    cScenarioArg_BootFSM& cs = static_cast<cScenarioArg_BootFSM&>(const_cast<cScenarioArg&>(s));
    mTouchType = cs.mTouchType;
    mFSMList.deleteAll(true);
    for (u32 i = 0; i < cs.mFSMList.length(); i++) {
        cFSMRelate* pRel = static_cast<cFSMRelate*>(cs.mFSMList[i]);
        if (pRel == nullptr) {
            continue;
        }
        cFSMRelate* pDst = new (16u) cFSMRelate();
        *pDst = *pRel;
        mFSMList.add(pDst);
    }
    return *this;
}

void cScenarioArg_BootFSM::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTouchType", &mTouchType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFSMList", static_cast<MtObject*>(&mFSMList), 0u, 0u);
}

MtUI* cScenarioArg_BootFSM::createUI(MtProperty& prop) {
    return this->cScenarioArg::createUI(prop);
}

void cScenarioArg_BootFSM::callback(MtObject* pOwner, s32 pl_no, u32 starter, s32, f32) {
    cScenarioArg_BootFSM* pFSM = static_cast<cScenarioArg_BootFSM*>(pOwner->cast(cScenarioArg_BootFSM::DTI));
    if (pFSM == nullptr) {
        return;
    }
    for (u32 i = 0; i < pFSM->mFSMList.length(); i++) {
        if (pFSM->mFSMList[i] == nullptr) {
            continue;
        }
        cFSMRelate* pRel = static_cast<cFSMRelate*>(pFSM->mFSMList[i]->cast(cFSMRelate::DTI));
        if (pRel == nullptr) {
            continue;
        }
        switch (pRel->getFSMType()) {
        case 0:
            if (sSoundManager::getInstance()->getBattleState() != 0) {
                static_cast<aStage*>(sArea::getInstance()->getArea(2))->addFSMCamEvFromName(pRel->getName());
            }
            break;
        case 1:
            static_cast<aStage*>(sArea::getInstance()->getArea(2))->addFSMOrderFromName(pRel->getName(), starter);
            break;
        }
    }
}

const MtDTI& cScenarioArg_AreaJump::getDTI() const {
    return cScenarioArg_AreaJump::DTI;
}

const MtDTI& cScenarioArg_BootFSM::getDTI() const {
    return cScenarioArg_BootFSM::DTI;
}

