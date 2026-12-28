// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpOmOutPost.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "cActList.h"
#include "cAction.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cGUIExtNetMgr.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cOmComponent.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpOmComponent.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOModel.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rWarpLocation.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"
#include "uGUIRimWarp.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern cActList cpOmOutPost__ActList[5];

MtObject* cpOmOutPost::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost;
}

void* cpOmOutPost::operator new(size_t sz, u32 align) {
    return cpOmOutPost::getAllocator()->memAlloc(sz, align, cpOmOutPost::DTI.getID());
}

cpOmOutPost::cpOmOutPost() {
    mpGUIRimWarp = nullptr;
    mAnimFrame = 0.0f;
}

cpOmOutPost::~cpOmOutPost() {
    deleteGUISingleton();
    mpGUIRimWarp = nullptr;
    mpTouchUnit = nullptr;
}

__attribute__((weak)) void cpOmOutPost::move() {
    DDON_STUB("cpOmOutPost::move")
    /* stub */
}

void cpOmOutPost::initAction(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* pComp = new (16u) cpActionManager;
    if (pComp != nullptr) {
        pComp->setParent(puom->getRootComponent());
        pComp->setOwner(puom);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::cpOmOutPost__ActList, nullptr);
        u32 actno = 1;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

MtObject* cpOmOutPost::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActWait;
}

void cpOmOutPost::ActWait::init() {
}

void cpOmOutPost::ActWait::move() {
}

void cpOmOutPost::ActWait::final() {
}

MtObject* cpOmOutPost::ActRelease::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActRelease;
}

void cpOmOutPost::ActRelease::init() {
    this->cAction::mRno = 0;
}

__attribute__((weak)) void cpOmOutPost::ActRelease::move() {
    DDON_STUB("cpOmOutPost::ActRelease::move")
    /* stub */
}

void cpOmOutPost::ActRelease::final() {
}

MtObject* cpOmOutPost::ActTouch::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActTouch;
}

void cpOmOutPost::ActTouch::init() {
}

void cpOmOutPost::ActTouch::move() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (t0->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t1 = t0->mComponentMgr.getRootComponent()->find(cpOmOutPost::DTI, true, true);
    if (t1 == nullptr) {
        return;
    }
    cpOmOutPost* pc_op = static_cast<cpOmOutPost*>(t1);
    if (pc_op->mpGUIRimWarp != nullptr) {
        if (pc_op->mpGUIRimWarp->mWarpResult != 0) {
            if (pc_op->mpGUIRimWarp->mResult == uGUIBase::RESULT_EXIT) {
                t0->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                t0->requestReleaseTouch(pc_op->mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                static_cast<cpOmBase*>(t1)->deleteGUISingleton();
                pc_op->mpGUIRimWarp = nullptr;
            }
        } else {
            t0->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
            static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestMenuJump();
            pc_op->mpTouchUnit = nullptr;
            static_cast<cpOmBase*>(t1)->deleteGUISingleton();
            pc_op->mpGUIRimWarp = nullptr;
        }
    } else {
        t0->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        t0->requestReleaseTouch(pc_op->mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
        static_cast<cpOmBase*>(t1)->deleteGUISingleton();
        pc_op->mpGUIRimWarp = nullptr;
    }
}

void cpOmOutPost::ActTouch::final() {
    sGame::getInstance()->mDisableActionPlayer = false;
    if (mpModel == nullptr) {
        return;
    }
    mpModel->mTouchType = nDDOModel::TOUCH_OM_PL_STOP;
}

void cpOmOutPost::updatePtr() {
    this->cpOmBase::updatePtr();
    if (mpGUIRimWarp == nullptr) {
        return;
    }
    if (mpGUIRimWarp->isEnable()) {
        return;
    }
    mpGUIRimWarp = nullptr;
}

void cpOmOutPost::setTouch(uDDOModel* pUnit) {
    if (!isCanTouch(pUnit)) {
        return;
    }
    if (mpTouchUnit != nullptr) {
        return;
    }
    if (pUnit == mpTouchUnit) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(true)) {
        mpTouchUnit = pUnit;
        uOmModel* puom = mpModel;
        if (puom != nullptr) {
            cpActionManager* pc_act = puom->getActMgrPtr();
            if (pc_act != nullptr) {
                pc_act->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    } else {
        if (mpModel != nullptr) {
            mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
            bool t0 = static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge();
            sGUI* t1 = sGUI::getInstance();
            if (t0) {
                static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 143u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            } else {
                if (static_cast<sGUIExt*>(t1)->isBattle()) {
                    sGUI* t2 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 142u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            }
        } else {
            bool t0 = static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge();
            sGUI* t1 = sGUI::getInstance();
            if (t0) {
                static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 143u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            } else {
                if (static_cast<sGUIExt*>(t1)->isBattle()) {
                    sGUI* t2 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 142u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            }
        }
    }
}

void cpOmOutPost::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    deleteGUISingleton();
    mpGUIRimWarp = nullptr;
    mpTouchUnit = nullptr;
}

void cpOmOutPost::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

MtObject* cpOmOutPost::ActWarp::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActWarp;
}

void cpOmOutPost::ActWarp::init() {
    if (mpModel->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t0 = mpModel->mComponentMgr.getRootComponent()->find(cpOmOutPost::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    cpOmOutPost* pc_op = static_cast<cpOmOutPost*>(t0);
    uDDOModel* t1 = pc_op->mpTouchUnit;
    if (t1 == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isLobbyWarpRequest(static_cast<sGUIExt*>(sGUI::getInstance())->mJumpStageNo)) {
        return;
    }
    cpActionRequest* t2 = t1->getActionRequestPtr();
    t2->mTouchAction = 222;
    t2->mTouchActionReq = 222;
}

void cpOmOutPost::ActWarp::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    cpOmOutPost* pc_op = puom->getComponent<cpOmOutPost>();
    if (pc_op != nullptr) {
        uHuman* puh = static_cast<uHuman*>(pc_op->mpTouchUnit);
        if (puh != nullptr) {
            if (puh->isMotionEnd(MOT_BASE)) {
                cpActionManager* pc_act = puom->getActMgrPtr();
                u32 actno = 1;
                pc_act->setAction(actno, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}

void cpOmOutPost::ActWarp::final() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpModel->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t0 = mpModel->mComponentMgr.getRootComponent()->find(cpOmOutPost::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    cpOmOutPost* pc_op = static_cast<cpOmOutPost*>(t0);
    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestMenuJump();
    pc_op->mpTouchUnit = nullptr;
    static_cast<cpOmBase*>(t0)->deleteGUISingleton();
    pc_op->mpGUIRimWarp = nullptr;
}

const MtDTI& cpOmOutPost::getDTI() const {
    return cpOmOutPost::DTI;
}

const MtDTI& cpOmOutPost::ActWait::getDTI() const {
    return cpOmOutPost::ActWait::DTI;
}

const MtDTI& cpOmOutPost::ActRelease::getDTI() const {
    return cpOmOutPost::ActRelease::DTI;
}

const MtDTI& cpOmOutPost::ActTouch::getDTI() const {
    return cpOmOutPost::ActTouch::DTI;
}

const MtDTI& cpOmOutPost::ActWarp::getDTI() const {
    return cpOmOutPost::ActWarp::DTI;
}

inline cpOmOutPost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOutPost::MyDTI cpOmOutPost::DTI("cpOmOutPost", &::cpOmBase::DTI, 256ul, 0u, 0u);

cActList cpOmOutPost__ActList[5] = {
    cActList(&cpOmOutPost::ActWait::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cpOmOutPost::ActWait::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cpOmOutPost::ActRelease::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cpOmOutPost::ActTouch::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cpOmOutPost::ActWarp::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
};

inline cpOmOutPost::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOutPost::ActWait::MyDTI cpOmOutPost::ActWait::DTI("cpOmOutPost::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmOutPost::ActRelease::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOutPost::ActRelease::MyDTI cpOmOutPost::ActRelease::DTI("cpOmOutPost::ActRelease", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmOutPost::ActTouch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOutPost::ActTouch::MyDTI cpOmOutPost::ActTouch::DTI("cpOmOutPost::ActTouch", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmOutPost::ActWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOutPost::ActWarp::MyDTI cpOmOutPost::ActWarp::DTI("cpOmOutPost::ActWarp", &::cAction::DTI, 40ul, 0u, 0u);

