// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIPawnExpeditionResult.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPawnExpeditionResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnExpeditionResult::MyDTI uGUIPawnExpeditionResult::DTI("uGUIPawnExpeditionResult", &::uGUIBase::DTI, 2304ul, 0u, 0u);

MtObject* uGUIPawnExpeditionResult::MyDTI::newInstance() const {
    return new (16u) uGUIPawnExpeditionResult;
}

void* uGUIPawnExpeditionResult::operator new(size_t sz, u32 align) {
    return uGUIPawnExpeditionResult::getAllocator()->memAlloc(sz, align, uGUIPawnExpeditionResult::DTI.getID());
}

uGUIPawnExpeditionResult::uGUIPawnExpeditionResult() : uGUIBase(0u, false) {
    mpDecideCtrl = nullptr;
    mFrameCounter = 0.0f;
    mpInstAnim = nullptr;
    mFlowId = 0;
    mSpotId = 0;
    mpSndRes = nullptr;
    mpGUIRes = nullptr;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIPawnExpeditionResult"), 0u, false);
}

uGUIPawnExpeditionResult::~uGUIPawnExpeditionResult() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSndRes == nullptr) {
        return;
    }
    mpSndRes->release();
    mpSndRes = nullptr;
}

void uGUIPawnExpeditionResult::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPawnExpeditionResult::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CLAN_ANNOUNCE_GUI"), 129u, 1469680256l))) == nullptr)) {
        return false;
    }
    if ((mpSndRes == nullptr) && ((mpSndRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_CLAN_22_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    loadGMD("RES_ID_PAWN_EXPEDITION_GMD", 0u);
    return true;
}

void uGUIPawnExpeditionResult::kill() {
    this->uGUIBase::kill();
}

void uGUIPawnExpeditionResult::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    cGUIInstance* t0 = getInstance(4u, false);
    mpInstAnim = static_cast<cGUIInstAnimation*>(t0);
    cGUIObject* t1 = getObjectFromId(t0, 29u);
    setMsgAnalyzerWork(0u, cGUIUtility::GetSpotName(static_cast<s32>(mSpotId)));
    setObjectMessage(t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 6u), 0u, false);
    cControl* t2 = this->uGUIBase::createControl<cControl>(1, static_cast<const u32*>(nullptr), 1);
    if ((mpDecideCtrl = t2) != nullptr) {
        t2->messageEvent[4] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIPawnExpeditionResult::evCtrlDecide);
        t2->mpMessageEventData[4] = nullptr;
        t2->mAutoDispatch = true;
        cControl* t3 = mpDecideCtrl;
        t3->messageEvent[5] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIPawnExpeditionResult::evCtrlDecide);
        t3->mpMessageEventData[5] = nullptr;
        t3->mAutoDispatch = true;
        mpDecideCtrl->setFocus(true);
        mFlowId = 1;
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
        }
        setPlayingFlow(getFlow(4u), true);
        play(0.0f);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSndRes, 15u);
    } else {
        mFlowId = 1;
        setPlayingFlow(getFlow(4u), true);
        play(0.0f);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSndRes, 15u);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPawnExpeditionResult::updateMove);
}

u32 uGUIPawnExpeditionResult::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

void uGUIPawnExpeditionResult::updateMove() {
    if (mFlowId != 3) {
        if (mFlowId == 2) {
            mFrameCounter = mFrameCounter - sMain::getInstance()->mDeltaTime;
            if (0.0f >= mFrameCounter) {
                mFlowId = 3;
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
                }
                setPlayingFlow(getFlow(5u), true);
                play(0.0f);
            }
        } else {
            if (mFlowId == 1) {
                if (isEndAnimation(static_cast<cGUIInstance*>(mpInstAnim))) {
                    mFlowId = 2;
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mFrameCounter = sMain::getInstance()->getFps() * 3.0f;
                }
            }
        }
    } else {
        if (isEndAnimation(static_cast<cGUIInstance*>(mpInstAnim))) {
            mFlowId = 4;
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                if ((t0 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPawnExpeditionResult::updateExit);
            } else {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                if ((t0 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPawnExpeditionResult::updateExit);
            }
        }
    }
}

void uGUIPawnExpeditionResult::updateExit() {
    end();
}

void uGUIPawnExpeditionResult::moveInput() {
    if (mFlowId != 2) {
        return;
    }
    if (mpDecideCtrl == nullptr) {
        return;
    }
    mpDecideCtrl->execute();
}

void uGUIPawnExpeditionResult::moveEvent() {
    if (mInputEventId != 66) {
        return;
    }
    if (mFlowId != 2) {
        return;
    }
    mFlowId = 3;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    setPlayingFlow(getFlow(5u), true);
    play(0.0f);
}

const MtDTI& uGUIPawnExpeditionResult::getDTI() const {
    return uGUIPawnExpeditionResult::DTI;
}

