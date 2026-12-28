// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIHudCustomSkillPallet.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIHudCustomSkillPallet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIHudCustomSkillPallet::MyDTI uGUIHudCustomSkillPallet::DTI("uGUIHudCustomSkillPallet", &::uGUIBaseExtHud::DTI, 2352ul, 0u, 0u);

MtObject* uGUIHudCustomSkillPallet::MyDTI::newInstance() const {
    return new (16u) uGUIHudCustomSkillPallet;
}

void* uGUIHudCustomSkillPallet::operator new(size_t sz, u32 align) {
    return uGUIHudCustomSkillPallet::getAllocator()->memAlloc(sz, align, uGUIHudCustomSkillPallet::DTI.getID());
}

uGUIHudCustomSkillPallet::uGUIHudCustomSkillPallet() {
    mCustomSkillGroup = nHuman::CUSTOM_SKILL_GROUP_NONE;
    mCustomSkillGroupSwitchRequest = nHuman::CUSTOM_SKILL_GROUP_NONE;
    mEndType = 0;
    mDefaultPriority = 0;
    mINST_msg_skillsets.elems[1] = nullptr;
    mINST_msg_skillsets.elems[0] = nullptr;
}

uGUIHudCustomSkillPallet::~uGUIHudCustomSkillPallet() {
}

void uGUIHudCustomSkillPallet::initCustomSkillGroup(nHuman::CUSTOM_SKILL_GROUP customSkillGroup) {
    mCustomSkillGroup = nHuman::CUSTOM_SKILL_GROUP_NONE;
    mCustomSkillGroupSwitchRequest = customSkillGroup;
}

void uGUIHudCustomSkillPallet::switchCustomSkillGroup(nHuman::CUSTOM_SKILL_GROUP customSkillGroup) {
    mCustomSkillGroupSwitchRequest = customSkillGroup;
}

__attribute__((weak)) MT_CTSTR uGUIHudCustomSkillPallet::getLoadArcTagName(u32 arcIndex) const {
    DDON_STUB("uGUIHudCustomSkillPallet::getLoadArcTagName")
    return {};
}

__attribute__((weak)) const nGUIBaseExt::ResInfo* uGUIHudCustomSkillPallet::getGuiResInfo() const {
    DDON_STUB("uGUIHudCustomSkillPallet::getGuiResInfo")
    return nullptr;
}

t64 uGUIHudCustomSkillPallet::getGuiResUpdateTime() const {
    return 1456979929;
}

void uGUIHudCustomSkillPallet::onSetupAfterLoad() {
    setFlowAndInit(3u, false);
    setupInstances();
}

void uGUIHudCustomSkillPallet::setupInstances() {
    cGUIInstance* t0 = getInstance(41u, false);
    if (t0 != nullptr) {
        t0->setVisible(false);
        t0->setExecute(false);
        cGUIInstance* t1 = getInstance(26u, false);
        if ((mINST_msg_skillsets.elems[0] = static_cast<cGUIInstAnimation*>(t1)) != nullptr) {
            static_cast<cGUIInstAnimation*>(t1)->setSequenceId(7u);
            setObjectMessageFromId(26u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 112u), 0u, false);
            cGUIInstance* t2 = getInstance(29u, false);
            if ((mINST_msg_skillsets.elems[1] = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                static_cast<cGUIInstAnimation*>(t2)->setSequenceId(7u);
            }
            setObjectMessageFromId(29u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 111u), 0u, false);
            if (mINST_msg_skillsets.elems[0] != nullptr) {
                mDefaultPriority = mINST_msg_skillsets.elems[0]->::cGUIInstance::mPriority;
            } else {
                mDefaultPriority = 0;
            }
        } else {
            setObjectMessageFromId(26u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 112u), 0u, false);
            cGUIInstance* t2 = getInstance(29u, false);
            if ((mINST_msg_skillsets.elems[1] = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                static_cast<cGUIInstAnimation*>(t2)->setSequenceId(7u);
            }
            setObjectMessageFromId(29u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 111u), 0u, false);
            if (mINST_msg_skillsets.elems[0] != nullptr) {
                mDefaultPriority = mINST_msg_skillsets.elems[0]->::cGUIInstance::mPriority;
            } else {
                mDefaultPriority = 0;
            }
        }
    } else {
        cGUIInstance* t1 = getInstance(26u, false);
        if ((mINST_msg_skillsets.elems[0] = static_cast<cGUIInstAnimation*>(t1)) != nullptr) {
            static_cast<cGUIInstAnimation*>(t1)->setSequenceId(7u);
            setObjectMessageFromId(26u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 112u), 0u, false);
            cGUIInstance* t2 = getInstance(29u, false);
            if ((mINST_msg_skillsets.elems[1] = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                static_cast<cGUIInstAnimation*>(t2)->setSequenceId(7u);
            }
            setObjectMessageFromId(29u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 111u), 0u, false);
            if (mINST_msg_skillsets.elems[0] != nullptr) {
                mDefaultPriority = mINST_msg_skillsets.elems[0]->::cGUIInstance::mPriority;
            } else {
                mDefaultPriority = 0;
            }
        } else {
            setObjectMessageFromId(26u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 112u), 0u, false);
            cGUIInstance* t2 = getInstance(29u, false);
            if ((mINST_msg_skillsets.elems[1] = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                static_cast<cGUIInstAnimation*>(t2)->setSequenceId(7u);
            }
            setObjectMessageFromId(29u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 111u), 0u, false);
            if (mINST_msg_skillsets.elems[0] != nullptr) {
                mDefaultPriority = mINST_msg_skillsets.elems[0]->::cGUIInstance::mPriority;
            } else {
                mDefaultPriority = 0;
            }
        }
    }
}

void uGUIHudCustomSkillPallet::onShow() {
    onUpdateShow();
    this->uGUIBaseExtHud::onShow();
}

void uGUIHudCustomSkillPallet::onUpdateShow() {
    const nHuman::CUSTOM_SKILL_GROUP switch_request = mCustomSkillGroupSwitchRequest;
    if (switch_request == nHuman::CUSTOM_SKILL_GROUP_NONE) {
        return;
    }
    
    const nHuman::CUSTOM_SKILL_GROUP custom_skill_group = mCustomSkillGroup;
    const bool is_switch = (custom_skill_group != nHuman::CUSTOM_SKILL_GROUP_NONE);
    const u32 enable_seq_id = is_switch ? 1000008u : 1u;
    const u32 default_priority = mDefaultPriority;
    
    for (s32 i = 0; i < nHuman::CUSTOM_SKILL_GROUP_NUM; ++i) {
        u32 seq_id = 7u;
        u32 priority = default_priority;
        if (i == switch_request) {
            seq_id = enable_seq_id;
            priority = default_priority + 1;
        }
        cGUIInstAnimation* const inst = mINST_msg_skillsets.elems[i];
        cGUIUtility::setSequenceId(inst, seq_id, false);
        cGUIUtility::setPriority(inst, priority);
    }
    
    mCustomSkillGroup = switch_request;
    mCustomSkillGroupSwitchRequest = nHuman::CUSTOM_SKILL_GROUP_NONE;
    if (is_switch) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(482u);
    }
}

const MtDTI& uGUIHudCustomSkillPallet::getDTI() const {
    return uGUIHudCustomSkillPallet::DTI;
}

