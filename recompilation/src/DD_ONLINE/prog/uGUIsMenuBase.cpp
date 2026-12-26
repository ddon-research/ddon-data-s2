// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIsMenuBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIsMenuBase::getDTI() const {
    return uGUIsMenuBase::DTI;
}

uGUIsMenuBase::uGUIsMenuBase(u32 initFlags, bool isChatSubMenu) : uGUIBase(initFlags | 1u, isChatSubMenu) {
    mSwitch = 0u;
    mMoveNum = 0;
    mVAR_change_flow = 0u;
    mVAR_sw = 0u;
    mReserveSwitch = 0xffffffffu;
    mIsReserveForce = false;
    memset(&mpSMenuObjs, 0, sizeof(mpSMenuObjs));
    mExitType = EXIT_TYPE_NONE;
    mIsDisablePointerPosReq = false;
    mpGUISystemMsg = nullptr;
    mPulldownArray.setAutoDelete(true);
}

uGUIsMenuBase::~uGUIsMenuBase() {
}

void uGUIsMenuBase::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSwitch", &mSwitch, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveNum", &mMoveNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVAR_sw", &mVAR_sw, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVAR_change_flow", &mVAR_change_flow, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReserveSwitch", &mReserveSwitch, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReserveForce", &mIsReserveForce, 1u, 0u);
}

bool uGUIsMenuBase::changeFlow(u32 sw, bool force) {
    if (mSwitch == sw) {
        if (!force) {
            return false;
        }
    }
    mSwitch = sw;
    setVariableParamFromId(mVAR_sw, sw, true);
    setChangeFlowVariable(mVAR_change_flow, true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIsMenuBase::updateInit);
    play(0.0f);
    execChangeFlow();
    return true;
}

bool uGUIsMenuBase::reserveFlow(u32 sw, bool force) {
    if (mSwitch == sw) {
        if (!force) {
            return false;
        }
    }
    if (mMoveNum != 0) {
        mReserveSwitch = sw;
        mIsReserveForce = force;
    } else {
        changeFlow(sw, force);
    }
    return true;
}

void uGUIsMenuBase::updateWaiting() {
}

void uGUIsMenuBase::move() {
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mReserveSwitch != 0xFFFFFFFFu) {
        if (mIsEndLoadResource) {
            mIsCurrentFuncExecute = false;
        }
    }
    this->uGUIBase::move();
    if (mReserveSwitch != 0xFFFFFFFFu) {
        if (mIsEndLoadResource) {
            mIsCurrentFuncExecute = true;
            changeFlow(mReserveSwitch, mIsReserveForce);
            mReserveSwitch = 0xFFFFFFFF;
        }
    }
    if (mMoveNum <= 99) {
        if (mIsEndLoadResource) {
            mMoveNum = mMoveNum + 1;
        }
    }
}

void uGUIsMenuBase::setAllFocusOffForReferenceUI() {
    u32 i = 0;
    if (mRefrenceUIArray.mLength != 0) {
        do {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->setFocus(false);
            i += 1u;
        } while (i < mRefrenceUIArray.mLength);
    }
}

void uGUIsMenuBase::setPointerPosReq(const MtVector2& pos) {
    if (!mIsDisablePointerPosReq) {
        u32 t0 = getBasePointerPriority();
        sGUI* t1 = sGUI::getInstance();
        static_cast<sGUIExt*>(t1)->setPointerPosReq(static_cast<uGUIBase*>(this), pos, t0, static_cast<sGUIExt*>(t1)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
    }
}

void uGUIsMenuBase::setPointerPosReqIgnoreZeroPos(const MtVector2& pos, u32 uPrio, bool isMove) {
    if (mIsDisablePointerPosReq) {
        return;
    }
    if (((pos.x - mPos.x) != MtVector2::Zero.x) || ((pos.y - mPos.y) != MtVector2::Zero.y)) {
        if (!isMove) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPos(pos, false);
        }
        sGUI* t0 = sGUI::getInstance();
        static_cast<sGUIExt*>(t0)->setPointerPosReq(static_cast<uGUIBase*>(this), pos, uPrio, static_cast<sGUIExt*>(t0)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
    }
}

inline uGUIsMenuBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIsMenuBase::MyDTI uGUIsMenuBase::DTI("uGUIsMenuBase", &::uGUIBase::DTI, 2400ul, 0u, 1u);

MtObject* uGUIsMenuBase::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uGUIsMenuBase::cPulldown::getDTI() const {
    return uGUIsMenuBase::cPulldown::DTI;
}

void* uGUIsMenuBase::cPulldown::operator new(size_t sz, u32 align) {
    return uGUIsMenuBase::cPulldown::getAllocator()->memAlloc(sz, align, uGUIsMenuBase::cPulldown::DTI.getID());
}

void uGUIsMenuBase::cPulldown::operator delete(void* p_addr) {
    uGUIsMenuBase::cPulldown::getAllocator()->memFree(p_addr);
}

inline uGUIsMenuBase::cPulldown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIsMenuBase::cPulldown::MyDTI uGUIsMenuBase::cPulldown::DTI("uGUIsMenuBase::cPulldown", &::MtObject::DTI, 1600ul, 0u, 0u);

MtObject* uGUIsMenuBase::cPulldown::MyDTI::newInstance() const {
    return new (16u) uGUIsMenuBase::cPulldown;
}

template MtTypedArray<uGUIsMenuBase::cPulldown>::~MtTypedArray();

