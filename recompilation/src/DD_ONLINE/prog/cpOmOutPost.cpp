// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpOmOutPost.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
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

const MtDTI& cpOmOutPost::getDTI() const {
    return cpOmOutPost::DTI;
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

void cpOmOutPost::setTouch(uDDOModel* pUnit) {
    // Approximate from the ELF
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

__attribute__((weak)) void cpOmOutPost::initAction(uOmModel* puom) {
    DDON_STUB("cpOmOutPost::initAction")
    /* stub */
}

inline cpOmOutPost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOutPost::MyDTI cpOmOutPost::DTI("cpOmOutPost", &::cpOmBase::DTI, 256ul, 0u, 0u);

MtObject* cpOmOutPost::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost;
}

const MtDTI& cpOmOutPost::ActWait::getDTI() const {
    return cpOmOutPost::ActWait::DTI;
}

__attribute__((weak)) void cpOmOutPost::ActWait::init() {
}

__attribute__((weak)) void cpOmOutPost::ActWait::move() {
}

__attribute__((weak)) void cpOmOutPost::ActWait::final() {
}

MtObject* cpOmOutPost::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActWait;
}

const MtDTI& cpOmOutPost::ActRelease::getDTI() const {
    return cpOmOutPost::ActRelease::DTI;
}

void cpOmOutPost::ActRelease::init() {
    this->cAction::mRno = 0;
}

__attribute__((weak)) void cpOmOutPost::ActRelease::move() {
    DDON_STUB("cpOmOutPost::ActRelease::move")
    /* stub */
}

__attribute__((weak)) void cpOmOutPost::ActRelease::final() {
}

MtObject* cpOmOutPost::ActRelease::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActRelease;
}

const MtDTI& cpOmOutPost::ActTouch::getDTI() const {
    return cpOmOutPost::ActTouch::DTI;
}

__attribute__((weak)) void cpOmOutPost::ActTouch::init() {
}

void cpOmOutPost::ActTouch::move() {
    // Approximate from the ELF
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
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 248)) != 0) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 248)) + 2300)) != 0) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 248)) + 1120)) == 1) {
                t0->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                t0->requestReleaseTouch(reinterpret_cast<uDDOModel*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 88)), nDDOModel::TOUCH_RELEASE_FINISH);
                static_cast<cpOmBase*>(t1)->deleteGUISingleton();
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 248) = 0;
            }
        } else {
            t0->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
            static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestMenuJump();
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 88) = 0;
            static_cast<cpOmBase*>(t1)->deleteGUISingleton();
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 248) = 0;
        }
    } else {
        t0->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        t0->requestReleaseTouch(reinterpret_cast<uDDOModel*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 88)), nDDOModel::TOUCH_RELEASE_FINISH);
        static_cast<cpOmBase*>(t1)->deleteGUISingleton();
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 248) = 0;
    }
}

void cpOmOutPost::ActTouch::final() {
    sGame::getInstance()->mDisableActionPlayer = false;
    if (mpModel == nullptr) {
        return;
    }
    mpModel->mTouchType = nDDOModel::TOUCH_OM_PL_STOP;
}

MtObject* cpOmOutPost::ActTouch::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActTouch;
}

const MtDTI& cpOmOutPost::ActWarp::getDTI() const {
    return cpOmOutPost::ActWarp::DTI;
}

void cpOmOutPost::ActWarp::init() {
    // Approximate from the ELF
    if (mpModel->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t0 = mpModel->mComponentMgr.getRootComponent()->find(cpOmOutPost::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 88);
    if (t1 == 0) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isLobbyWarpRequest(static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sGUI::getInstance()) + 39120)))) {
        return;
    }
    unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 8672);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2) + 104) = 222;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2) + 136) = 222;
}

__attribute__((weak)) void cpOmOutPost::ActWarp::move() {
    DDON_STUB("cpOmOutPost::ActWarp::move")
    /* stub */
}

void cpOmOutPost::ActWarp::final() {
    // Approximate from the ELF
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
    static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->requestMenuJump();
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 88) = 0;
    static_cast<cpOmBase*>(t0)->deleteGUISingleton();
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 248) = 0;
}

MtObject* cpOmOutPost::ActWarp::MyDTI::newInstance() const {
    return new (16u) cpOmOutPost::ActWarp;
}

