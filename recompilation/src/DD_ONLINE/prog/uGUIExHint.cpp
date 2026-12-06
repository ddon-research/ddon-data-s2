// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIExHint.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIExHint::getDTI() const {
    return uGUIExHint::DTI;
}

__attribute__((weak)) void uGUIExHint::Move() {
    DDON_STUB("uGUIExHint::Move")
    /* stub */
}

uGUIExHint::~uGUIExHint() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIExHint::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_EX_HINT_GUI"), 129u, 1430107465l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_EX_HINT_GMD", 0u);
}

void uGUIExHint::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    mpINST_msg_hint = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    mpOBJ_msg_hint_m_hint = static_cast<cGUIObjMessage*>(getObjectFromId(3u, 2u));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateInit);
}

void uGUIExHint::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIExHint::updateExit() {
    end();
}

void uGUIExHint::updateInit() {
    // Approximate from the ELF
    if (!mInputGuideMonitor.checkUpdate()) {
        if (mRequestMsgId != mMsgId) {
            if (mRequestMsgId <= 3u) {
                cGUIObjMessage* t0 = mpOBJ_msg_hint_m_hint;
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], mRequestMsgId);
                if (t0 != nullptr) {
                    if (t1 != nullptr) {
                        t0->setMessage(t1, static_cast<unsigned int>(strlen(t1)));
                        mMsgId = mRequestMsgId;
                        cGUIInstAnimation* t2 = mpINST_msg_hint;
                        if (t2 != nullptr) {
                            t2->setSequenceId(1u);
                            t2->setSequenceId(2u);
                        }
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                    } else {
                        t0->clearMessage();
                        mMsgId = mRequestMsgId;
                        cGUIInstAnimation* t2 = mpINST_msg_hint;
                        if (t2 != nullptr) {
                            t2->setSequenceId(1u);
                            t2->setSequenceId(2u);
                        }
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                    }
                } else {
                    mMsgId = mRequestMsgId;
                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                    if (t2 != nullptr) {
                        t2->setSequenceId(1u);
                        t2->setSequenceId(2u);
                    }
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                }
            } else {
                mMsgId = mRequestMsgId;
                cGUIInstAnimation* t2 = mpINST_msg_hint;
                if (t2 != nullptr) {
                    t2->setSequenceId(1u);
                    t2->setSequenceId(2u);
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
            }
        } else {
            cGUIInstAnimation* t2 = mpINST_msg_hint;
            if (t2 != nullptr) {
                t2->setSequenceId(1u);
                t2->setSequenceId(2u);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
        }
    } else {
        if (mRequestMsgId <= 3u) {
            cGUIObjMessage* t0 = mpOBJ_msg_hint_m_hint;
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], mRequestMsgId);
            if (t0 != nullptr) {
                if (t1 != nullptr) {
                    t0->setMessage(t1, static_cast<unsigned int>(strlen(t1)));
                    mMsgId = mRequestMsgId;
                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                    if (t2 != nullptr) {
                        t2->setSequenceId(1u);
                        t2->setSequenceId(2u);
                    }
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                } else {
                    t0->clearMessage();
                    mMsgId = mRequestMsgId;
                    cGUIInstAnimation* t2 = mpINST_msg_hint;
                    if (t2 != nullptr) {
                        t2->setSequenceId(1u);
                        t2->setSequenceId(2u);
                    }
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
                }
            } else {
                mMsgId = mRequestMsgId;
                cGUIInstAnimation* t2 = mpINST_msg_hint;
                if (t2 != nullptr) {
                    t2->setSequenceId(1u);
                    t2->setSequenceId(2u);
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
            }
        } else {
            mMsgId = mRequestMsgId;
            cGUIInstAnimation* t2 = mpINST_msg_hint;
            if (t2 != nullptr) {
                t2->setSequenceId(1u);
                t2->setSequenceId(2u);
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIExHint::updateMain);
        }
    }
}

__attribute__((weak)) void uGUIExHint::updateMain() {
    DDON_STUB("uGUIExHint::updateMain")
    /* stub */
}

inline uGUIExHint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIExHint::MyDTI uGUIExHint::DTI("uGUIExHint", &::uGUIBase::DTI, 2288ul, 0u, 0u);

uGUIExHint* uGUIExHint::mpInstance;

__attribute__((weak)) MtObject* uGUIExHint::MyDTI::newInstance() const {
    DDON_STUB("uGUIExHint::MyDTI::newInstance")
    return nullptr;
}

