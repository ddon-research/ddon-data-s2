// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUITutorialAnnounce.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sTutorialGuide.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUITutorialAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUITutorialAnnounce::MyDTI uGUITutorialAnnounce::DTI("uGUITutorialAnnounce", &::uGUIBase::DTI, 2560ul, 0u, 0u);

MtObject* uGUITutorialAnnounce::MyDTI::newInstance() const {
    return new (16u) uGUITutorialAnnounce;
}

void* uGUITutorialAnnounce::operator new(size_t sz, u32 align) {
    return uGUITutorialAnnounce::getAllocator()->memAlloc(sz, align, uGUITutorialAnnounce::DTI.getID());
}

uGUITutorialAnnounce::uGUITutorialAnnounce() : uGUIBase(0u, false) {
    memset(static_cast<void*>(&mpGUIRes), 0, 140ul);
    mDispObjMsgEntry = false;
    mDispObjMsg = false;
    mDispObjMsgPt = false;
    mAnnounceType = sGUIExt::ANNOUNCE_TYPE_NONE;
    mDispObjIcon = false;
    mDispObjIconPt = false;
    mDispObjIconEntry = false;
    mDispObjIconMatching = false;
    mBaseF = mBaseF | 16u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUITutorialAnnounce"), 0u, false);
}

uGUITutorialAnnounce::~uGUITutorialAnnounce() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUITutorialAnnounce::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUITutorialAnnounce::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TUTORIAL_ANNOUNCE_GUI"), 129u, 1439441373l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUITutorialAnnounce::setup() {
    DDON_STUB("uGUITutorialAnnounce::setup")
    /* stub */
}

void uGUITutorialAnnounce::ctrlVisible() {
    if (mpObj_Null_icon != nullptr) {
        mpObj_Null_icon->setVisible(mDispObjIcon);
    }
    if (mpObj_Null_icon_pt != nullptr) {
        mpObj_Null_icon_pt->setVisible(mDispObjIconPt);
    }
    if (mpObj_Null_icon_entry != nullptr) {
        mpObj_Null_icon_entry->setVisible(mDispObjIconEntry);
    }
    if (mpObj_Null_icon_matching != nullptr) {
        mpObj_Null_icon_matching->setVisible(mDispObjIconMatching);
    }
    if (mpObj_Null_msg != nullptr) {
        mpObj_Null_msg->setVisible(mDispObjMsg);
    }
    if (mpObj_Null_msg_pt != nullptr) {
        mpObj_Null_msg_pt->setVisible(mDispObjMsgPt);
    }
    if (mpObj_Null_entry != nullptr) {
        mpObj_Null_entry->setVisible(mDispObjMsgEntry);
    }
    setLineFrame(mLineFrame);
}

void uGUITutorialAnnounce::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUITutorialAnnounce::updateWait);
}

void uGUITutorialAnnounce::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUITutorialAnnounce::move() {
    this->uGUIBase::move();
    if (*reinterpret_cast<uGUIQueueAnnounce* const*>(
            // workaround
            reinterpret_cast<const u8*>(static_cast<sGUIExt*>(sGUI::getInstance())) + 0x3250
        ) != nullptr && getInstNull() != nullptr) {
        MtVector4 v4ColScale = getInstNull()->getColorScale();
        v4ColScale.w = 0.5f;
        getInstNull()->setColorScale(v4ColScale);
    }
}

void uGUITutorialAnnounce::updateWait() {
    bool bDrawOld = isDraw();
    bool bDraw = static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuOpenEnable(true);
    if (!bDrawOld && bDraw) {
        setDraw(true);
        setSequenceId(mpInstAnnounce, 2, true);
        ctrlVisible();
    } else {
        setDraw(bDraw);
    }
    if (mpInstAnnounce != nullptr && getSequenceId(mpInstAnnounce) == 2 && mpInstAnnounce->isAnimationEnd()) {
        setSequenceId(mpInstAnnounce, 1, true);
        ctrlVisible();
        mBtnGuide.setVisible(true);
    }
}

void uGUITutorialAnnounce::setLineFrame(f32 frame) {
    if (mpObj_line_top00 != nullptr) {
        mpObj_line_top00->setCurrentFrame(frame, true);
    }
    if (mpObj_line_top01 != nullptr) {
        mpObj_line_top01->setCurrentFrame(frame, true);
    }
    if (mpObj_line_top02 != nullptr) {
        mpObj_line_top02->setCurrentFrame(frame, true);
    }
    if (mpObj_line_top03 != nullptr) {
        mpObj_line_top03->setCurrentFrame(frame, true);
    }
    if (mpObj_line_top10 != nullptr) {
        mpObj_line_top10->setCurrentFrame(frame, true);
    }
    if (mpObj_line_top11 != nullptr) {
        mpObj_line_top11->setCurrentFrame(frame, true);
    }
    if (mpObj_line_top12 != nullptr) {
        mpObj_line_top12->setCurrentFrame(frame, true);
    }
    if (mpObj_line_top13 == nullptr) {
        return;
    }
    mpObj_line_top13->setCurrentFrame(frame, true);
}

const MtDTI& uGUITutorialAnnounce::getDTI() const {
    return uGUITutorialAnnounce::DTI;
}

