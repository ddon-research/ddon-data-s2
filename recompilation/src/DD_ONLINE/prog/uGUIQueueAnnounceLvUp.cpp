// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIQueueAnnounceLvUp.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "uGUIBase.h"
#include "uGUIQueueAnnounce.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIQueueAnnounceLvUp::getDTI() const {
    return uGUIQueueAnnounceLvUp::DTI;
}

void* uGUIQueueAnnounceLvUp::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnounceLvUp::getAllocator()->memAlloc(sz, align, uGUIQueueAnnounceLvUp::DTI.getID());
}

uGUIQueueAnnounceLvUp::uGUIQueueAnnounceLvUp() {
    mFadeCount = 0.0f;
    mLevelName.mStr[0] = 0;
    mCraftRank = 0;
    mLevelName.mLength = 0;
    mpOBJ_msg_joblv_symbol00 = nullptr;
    mpOBJ_msg_joblv_craft = nullptr;
    mpOBJ_msg_joblv_m_lvup = nullptr;
    mpINST_msg_joblv = nullptr;
    mpINST_Null = nullptr;
    mpGUIRes = nullptr;
    mFadeCountChk = 3.0f;
    mEndType = 0;
    setArcTag(rArchiveListArray::convTagId("uGUIQueueAnnounceLvUp"), 0u, false);
}

uGUIQueueAnnounceLvUp::~uGUIQueueAnnounceLvUp() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIQueueAnnounceLvUp::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_LV_UP_GUI"), 129u, 1419496719l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQueueAnnounceLvUp::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    setPlay(true);
    setChangeFlowVariable(2u, false);
    mpINST_Null = static_cast<cGUIInstNull*>(getInstance(5u, false));
    cGUIInstance* t0 = getInstance(2u, false);
    mpINST_msg_joblv = static_cast<cGUIInstAnimation*>(t0);
    mpOBJ_msg_joblv_m_lvup = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 2u));
    mpOBJ_msg_joblv_craft = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_joblv), 19u));
    mpOBJ_msg_joblv_symbol00 = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_joblv), 23u));
    if (mState == STATE_JOB_LVUP) {
        mLevelName.format("%d", mNumber);
        setObjectMessage(static_cast<cGUIObject*>(mpOBJ_msg_joblv_m_lvup), &mLevelName.mStr[0], 0u, false);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 451u);
        STATE t2 = mState;
        if (mpOBJ_msg_joblv_craft != nullptr) {
            mpOBJ_msg_joblv_craft->setVisible(t2 != STATE_JOB_LVUP);
        }
        if (mpOBJ_msg_joblv_symbol00 != nullptr) {
            mpOBJ_msg_joblv_symbol00->setVisible(t2 == STATE_JOB_LVUP);
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateInit);
    } else {
        mLevelName.format("%d", mCraftRank);
        setObjectMessage(static_cast<cGUIObject*>(mpOBJ_msg_joblv_m_lvup), &mLevelName.mStr[0], 0u, false);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(1u, 3u);
        STATE t2 = mState;
        if (mpOBJ_msg_joblv_craft != nullptr) {
            mpOBJ_msg_joblv_craft->setVisible(t2 != STATE_JOB_LVUP);
        }
        if (mpOBJ_msg_joblv_symbol00 != nullptr) {
            mpOBJ_msg_joblv_symbol00->setVisible(t2 == STATE_JOB_LVUP);
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateInit);
    }
}

void uGUIQueueAnnounceLvUp::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQueueAnnounceLvUp::updateInit() {
    if (mpINST_msg_joblv != nullptr) {
        setSequenceId(mpINST_msg_joblv, 2u, true);
        STATE t0 = mState;
        if (mpOBJ_msg_joblv_craft != nullptr) {
            mpOBJ_msg_joblv_craft->setVisible(t0 != STATE_JOB_LVUP);
        }
        if (mpOBJ_msg_joblv_symbol00 != nullptr) {
            mpOBJ_msg_joblv_symbol00->setVisible(t0 == STATE_JOB_LVUP);
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateIn);
    } else {
        STATE t0 = mState;
        if (mpOBJ_msg_joblv_craft != nullptr) {
            mpOBJ_msg_joblv_craft->setVisible(t0 != STATE_JOB_LVUP);
        }
        if (mpOBJ_msg_joblv_symbol00 != nullptr) {
            mpOBJ_msg_joblv_symbol00->setVisible(t0 == STATE_JOB_LVUP);
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateIn);
    }
}

void uGUIQueueAnnounceLvUp::updateIn() {
    if (!mIsFlowEnd) {
        return;
    }
    if (mpINST_msg_joblv != nullptr) {
        setSequenceId(mpINST_msg_joblv, 1u, true);
        STATE t0 = mState;
        if (mpOBJ_msg_joblv_craft != nullptr) {
            mpOBJ_msg_joblv_craft->setVisible(t0 != STATE_JOB_LVUP);
        }
        if (mpOBJ_msg_joblv_symbol00 != nullptr) {
            mpOBJ_msg_joblv_symbol00->setVisible(t0 == STATE_JOB_LVUP);
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateWait);
    } else {
        STATE t0 = mState;
        if (mpOBJ_msg_joblv_craft != nullptr) {
            mpOBJ_msg_joblv_craft->setVisible(t0 != STATE_JOB_LVUP);
        }
        if (mpOBJ_msg_joblv_symbol00 != nullptr) {
            mpOBJ_msg_joblv_symbol00->setVisible(t0 == STATE_JOB_LVUP);
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateWait);
    }
}

void uGUIQueueAnnounceLvUp::updateWait() {
    mFadeCount = mFadeCount + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
    if (mFadeCountChk > mFadeCount) {
    } else {
        if (mpINST_msg_joblv != nullptr) {
            setSequenceId(mpINST_msg_joblv, 3u, true);
            setChangeFlowVariable(2u, true);
            STATE t0 = mState;
            if (mpOBJ_msg_joblv_craft != nullptr) {
                mpOBJ_msg_joblv_craft->setVisible(t0 != STATE_JOB_LVUP);
            }
            if (mpOBJ_msg_joblv_symbol00 != nullptr) {
                mpOBJ_msg_joblv_symbol00->setVisible(t0 == STATE_JOB_LVUP);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateOut);
        } else {
            setChangeFlowVariable(2u, true);
            STATE t0 = mState;
            if (mpOBJ_msg_joblv_craft != nullptr) {
                mpOBJ_msg_joblv_craft->setVisible(t0 != STATE_JOB_LVUP);
            }
            if (mpOBJ_msg_joblv_symbol00 != nullptr) {
                mpOBJ_msg_joblv_symbol00->setVisible(t0 == STATE_JOB_LVUP);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateOut);
        }
    }
}

void uGUIQueueAnnounceLvUp::updateOut() {
    if (!mIsFlowEnd) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceLvUp::updateExit);
}

void uGUIQueueAnnounceLvUp::updateExit() {
    end();
}

inline uGUIQueueAnnounceLvUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounceLvUp::MyDTI uGUIQueueAnnounceLvUp::DTI("uGUIQueueAnnounceLvUp", &::uGUIBase::DTI, 2896ul, 0u, 0u);

MtObject* uGUIQueueAnnounceLvUp::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnounceLvUp;
}

