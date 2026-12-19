// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUICaplinkMenuBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkChatGroupCreate.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkReport.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkFilter.h"
#include "uGUICaplinkMessage.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTopMenu.h"
#include "uGUIDialogTextBox.h"
#include "uGUIPopCmd01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkMenuBase::getDTI() const {
    return uGUICaplinkMenuBase::DTI;
}

uGUICaplinkMenuBase::~uGUICaplinkMenuBase() {
}

void uGUICaplinkMenuBase::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRnoSubMenu", &mRnoSubMenu, 0u, 0u);
}

void uGUICaplinkMenuBase::kill() {
    if (mpGUITextBox != nullptr) {
        mpGUITextBox->kill();
        mpGUITextBox = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    if (mpGUICaplinkProfile != nullptr) {
        mpGUICaplinkProfile->kill();
        mpGUICaplinkProfile = nullptr;
    }
    if (mpGUICaplinkMessage != nullptr) {
        mpGUICaplinkMessage->kill();
        mpGUICaplinkMessage = nullptr;
    }
    if (mpGUICaplinkFilter != nullptr) {
        mpGUICaplinkFilter->kill();
        mpGUICaplinkFilter = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUICaplinkMenuBase::updatePtr() {
    // Approximate from the ELF
    if (mpGUITextBox != nullptr) {
        if (!mpGUITextBox->isEnable()) {
            mpGUITextBox = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIPopCmd != nullptr) {
        if (!mpGUIPopCmd->isEnable()) {
            mpGUIPopCmd = nullptr;
        }
    }
    if (mpGUICaplinkProfile != nullptr) {
        if (!mpGUICaplinkProfile->isEnable()) {
            mpGUICaplinkProfile = nullptr;
        }
    }
    if (mpGUICaplinkMessage != nullptr) {
        if (!mpGUICaplinkMessage->isEnable()) {
            mpGUICaplinkMessage = nullptr;
        }
    }
    if (mpGUICaplinkFilter != nullptr) {
        if (!mpGUICaplinkFilter->isEnable()) {
            mpGUICaplinkFilter = nullptr;
        }
    }
}

void uGUICaplinkMenuBase::update() {
    this->uGUIBase::update();
}

__attribute__((weak)) void uGUICaplinkMenuBase::initProf(MT_CTSTR unique_id) {
    DDON_STUB("uGUICaplinkMenuBase::initProf")
    /* stub */
}

void uGUICaplinkMenuBase::updateProf() {
    if (mpGUICaplinkProfile != nullptr) {
        if (mpGUICaplinkProfile->mResult == RESULT_EXIT) {
            mpGUICaplinkProfile->mEndType = 0;
            mpGUICaplinkProfile->end();
            mpGUICaplinkProfile = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            returnFlow();
        }
    } else {
        mpGUICaplinkProfile = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        returnFlow();
    }
}

__attribute__((weak)) void uGUICaplinkMenuBase::initFriendRequest(MT_CTSTR unique_id, MT_CTSTR name) {
    DDON_STUB("uGUICaplinkMenuBase::initFriendRequest")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMenuBase::updateFriendRequest() {
    DDON_STUB("uGUICaplinkMenuBase::updateFriendRequest")
    /* stub */
}

void uGUICaplinkMenuBase::initAttribute(MT_CTSTR unique_id) {
    // Approximate from the ELF
    mUniqueId = unique_id;
    mRnoSubMenu = 0;
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateAttribute() {
    DDON_STUB("uGUICaplinkMenuBase::updateAttribute")
    return {};
}

void uGUICaplinkMenuBase::initTag(MT_CTSTR unique_id) {
    // Approximate from the ELF
    mUniqueId = unique_id;
    mRnoSubMenu = 0;
}

__attribute__((weak)) void uGUICaplinkMenuBase::updateTag() {
    DDON_STUB("uGUICaplinkMenuBase::updateTag")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMenuBase::initInvite(MT_CTSTR unique_id, MT_CTSTR name) {
    DDON_STUB("uGUICaplinkMenuBase::initInvite")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMenuBase::updateInvite() {
    DDON_STUB("uGUICaplinkMenuBase::updateInvite")
    /* stub */
}

void uGUICaplinkMenuBase::initReport(MT_CTSTR unique_id, s32 place) {
    // Approximate from the ELF
    mUniqueId = unique_id;
    mVal[0] = place;
    mRnoSubMenu = 0;
}

__attribute__((weak)) void uGUICaplinkMenuBase::updateReport() {
    DDON_STUB("uGUICaplinkMenuBase::updateReport")
    /* stub */
}

void uGUICaplinkMenuBase::initBeginTalk() {
    mRnoSubMenu = 0;
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateBeginTalk() {
    DDON_STUB("uGUICaplinkMenuBase::updateBeginTalk")
    return {};
}

void uGUICaplinkMenuBase::initAddTalk(s32 id_type, MT_CTSTR id) {
    // Approximate from the ELF
    mVal[0] = id_type;
    mUniqueId = id;
    mRnoSubMenu = 0;
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateAddTalk() {
    DDON_STUB("uGUICaplinkMenuBase::updateAddTalk")
    return {};
}

__attribute__((weak)) void uGUICaplinkMenuBase::initRelease(MT_CTSTR unique_id, MT_CTSTR name) {
    DDON_STUB("uGUICaplinkMenuBase::initRelease")
    /* stub */
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateRelease() {
    DDON_STUB("uGUICaplinkMenuBase::updateRelease")
    return {};
}

__attribute__((weak)) void uGUICaplinkMenuBase::initLeave(s32 id_type, MT_CTSTR id, MT_CTSTR name) {
    DDON_STUB("uGUICaplinkMenuBase::initLeave")
    /* stub */
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateLeave() {
    DDON_STUB("uGUICaplinkMenuBase::updateLeave")
    return {};
}

void uGUICaplinkMenuBase::initRename(MT_CTSTR id) {
    // Approximate from the ELF
    mUniqueId = id;
    mRnoSubMenu = 0;
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateRename() {
    DDON_STUB("uGUICaplinkMenuBase::updateRename")
    return {};
}

__attribute__((weak)) void uGUICaplinkMenuBase::initResign(MT_CTSTR id, MT_CTSTR name) {
    DDON_STUB("uGUICaplinkMenuBase::initResign")
    /* stub */
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateResign() {
    DDON_STUB("uGUICaplinkMenuBase::updateResign")
    return {};
}

__attribute__((weak)) void uGUICaplinkMenuBase::initDelete(s32 id_type, MT_CTSTR id, MT_CTSTR name) {
    DDON_STUB("uGUICaplinkMenuBase::initDelete")
    /* stub */
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateDelete() {
    DDON_STUB("uGUICaplinkMenuBase::updateDelete")
    return {};
}

void uGUICaplinkMenuBase::reqNotice(MT_CTSTR msg, MT_CTSTR analyze0, MT_CTSTR analyze1) {
    // Approximate from the ELF
    if (msg == nullptr) {
        return;
    }
    if ((*msg) == 0) {
        return;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    if ((mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false)) == nullptr) {
        return;
    }
    setSystemMsgText(msg, analyze0, analyze1);
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
    mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

__attribute__((weak)) void uGUICaplinkMenuBase::setSystemMsgText(MT_CTSTR msg, MT_CTSTR analyze0, MT_CTSTR analyze1) {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    // workaround
    *reinterpret_cast<bool*>(reinterpret_cast<u8*>(mpGUISystemMsg) + 0x226b) = false;
    if (analyze0 != nullptr && analyze1 != nullptr) {
        MtString temp;
        temp.format(msg, analyze0, analyze1);
        mpGUISystemMsg->setText(temp.ptr(), -1);
    } else if (analyze0 != nullptr) {
        MtString temp;
        temp.format(msg, analyze0);
        mpGUISystemMsg->setText(temp.ptr(), -1);
    } else {
        mpGUISystemMsg->setText(msg, -1);
    }
}

__attribute__((weak)) bool uGUICaplinkMenuBase::isEndNotice() {
    DDON_STUB("uGUICaplinkMenuBase::isEndNotice")
    return {};
}

void uGUICaplinkMenuBase::reqDialog(MT_CTSTR msg, MT_CTSTR analyze0, MT_CTSTR analyze1, s32 def_pos) {
    // Approximate from the ELF
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            setSystemMsgText(msg, analyze0, analyze1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(def_pos, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            setSystemMsgText(msg, analyze0, analyze1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(def_pos, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

s32 uGUICaplinkMenuBase::updateDialog() {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->mResult == RESULT_EXIT) {
            const s32 select = mpGUISystemMsg->getChoicePos(-1);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->mEndType = 0;
                mpGUISystemMsg->end();
            }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            return select;
        } else {
            return -1;
        }
    } else {
        return 1;
    }
}

__attribute__((weak)) void uGUICaplinkMenuBase::reqMessageDialog(MT_CTSTR title, MT_CTSTR msg, MT_CTSTR text, MT_CTSTR text_analyze, MT_CTSTR decide, MT_CTSTR cancel, bool isInput) {
    DDON_STUB("uGUICaplinkMenuBase::reqMessageDialog")
    /* stub */
}

__attribute__((weak)) s32 uGUICaplinkMenuBase::updateMessageDialog() {
    DDON_STUB("uGUICaplinkMenuBase::updateMessageDialog")
    return {};
}

__attribute__((weak)) void uGUICaplinkMenuBase::createSubMenu() {
    DDON_STUB("uGUICaplinkMenuBase::createSubMenu")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMenuBase::addSubMenu(MT_CTSTR pMsg, bool isEnable, u32 index) {
    DDON_STUB("uGUICaplinkMenuBase::addSubMenu")
    /* stub */
}

bool uGUICaplinkMenuBase::isEndSubMenu() {
    // Approximate from the ELF
    unsigned int v3_3;
    if (mpGUIPopCmd != nullptr) {
        v3_3 = 0;
    } else {
        unsigned int v2_3;
        if (mCmdVal.mLength == 0) {
            v2_3 = 0;
        } else {
            u32 v0_0 = mCmdVal.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mCmdVal.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mCmdVal.mpArray[i0_3];
                    v1_0 = mCmdVal.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    v2_3 = i0_3 + 1u;
                    break;
                }
            }
        }
        if (mCmdVal.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCmdVal.mpArray));
        }
        mCmdVal.mpArray = nullptr;
        mCmdVal.mBufsiz = 0;
        mCmdVal.mLength = 0;
        v3_3 = (v2_3 & 0xFFFFFF00u) | 1u;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_3));
}

u32 uGUICaplinkMenuBase::callbackCmd(MtObject* pCaller, MtObject* pVal) {
    // Approximate from the ELF
    if (pVal != nullptr) {
        const MtDTI& t0 = pVal->getDTI();
        MT_CTSTR v0_1 = uGUICaplinkMenuBase::cCmdVal::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                mCmdSelect = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVal) + 8);
                return 0;
            }
        }
    }
    return 0;
}

void uGUICaplinkMenuBase::setOwnerChatInfo(s32 id_type, MT_CTSTR id) {
    if (mpOwner == nullptr) {
        return;
    }
    mpOwner->setChatInfo(id_type, id);
}

void uGUICaplinkMenuBase::callPointer() {
    // Approximate from the ELF
    if (mpInstNullPointer != nullptr) {
        sGUI* spill80 = sGUI::getInstance();
        MtVector2 frame64(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(mpInstNullPointer), mPos));
        u32 t0 = getBasePointerPriority();
        u32 t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx);
        static_cast<sGUIExt*>(spill80)->setPointerPosReq(static_cast<uGUIBase*>(this), frame64, t0, t1, static_cast<const MtVector2*>(nullptr));
    } else {
        if (mpObjNullPointer != nullptr) {
            sGUI* t2 = sGUI::getInstance();
            MtVector2 frame72(getObjectScreenPos(static_cast<cGUIObject*>(mpObjNullPointer), mPos));
            u32 t3 = getBasePointerPriority();
            static_cast<sGUIExt*>(t2)->setPointerPosReq(static_cast<uGUIBase*>(this), frame72, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
        }
    }
}

inline uGUICaplinkMenuBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkMenuBase::MyDTI uGUICaplinkMenuBase::DTI("uGUICaplinkMenuBase", &::uGUIBase::DTI, 2432ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkMenuBase::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkMenuBase::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICaplinkMenuBase::cCmdVal::getDTI() const {
    return uGUICaplinkMenuBase::cCmdVal::DTI;
}

inline uGUICaplinkMenuBase::cCmdVal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkMenuBase::cCmdVal::MyDTI uGUICaplinkMenuBase::cCmdVal::DTI("uGUICaplinkMenuBase::cCmdVal", &::cUIObject::DTI, 16ul, 0u, 0u);

MtObject* uGUICaplinkMenuBase::cCmdVal::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkMenuBase::cCmdVal;
}

template MtTypedArray<uGUICaplinkMenuBase::cCmdVal>::~MtTypedArray();

