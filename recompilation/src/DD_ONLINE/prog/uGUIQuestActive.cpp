// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestActive.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEndContentsManager.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cLightQuestManager.h"
#include "cQuestManagerBase.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"

template <typename T>
inline void GetInstanceFromId(cGUIInstance* root, T*& result, u32 id) {
    T* instance = nullptr;
    if (root != nullptr) {
        if (root->getDuplicateId() == static_cast<u32>(-1)) {
            instance = static_cast<T*>(root->getInstanceFromId(id));
        } else {
            instance = static_cast<T*>(root->getDuplicateInstanceFromId(id));
        }
    }
    result = instance;
}

template <typename T>
inline void GetObjectFromId(cGUIInstAnimation* instance, T*& result, u32 id) {
    T* object = nullptr;
    if (instance != nullptr) {
        object = static_cast<T*>(instance->getObjectFromId(id));
    }
    result = object;
}
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
void SetMessageTime(cGUIObjMessage* pOBJ_msg_time_m_time_sec, cGUIObjMessage* pOBJ_msg_time_m_time_msec, f32 time, bool isPlus);
using u32 = unsigned int;
void SetMessagePoint(cGUIObjMessage* pOBJ_msg_point_m_point, u32 point, bool isPlus);

static const nQuest::QUEST_UI_DISP_TYPE QuestSortTableMain[5] = {
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(0),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(1),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(2),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(3),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(4),
};

static const nQuest::QUEST_UI_DISP_TYPE QuestSortTableSet[5] = {
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(1),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(0),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(2),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(3),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(4),
};

static const nQuest::QUEST_UI_DISP_TYPE QuestSortTableLight[5] = {
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(2),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(3),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(0),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(1),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(4),
};

static const MtColor TitleColorAdjustAmbientColors[2] = {
    MtColor(0x000a1414),
    MtColor(0x000a2228),
};

static const MtColor TitleTextColors[2] = {
    MtColor(0xffc8c8c8),
    MtColor(0xff91bec8),
};

inline uGUIQuestActive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestActive::MyDTI uGUIQuestActive::DTI("uGUIQuestActive", &::uGUIBase::DTI, 4272ul, 0u, 0u);

void SetMessagePoint(cGUIObjMessage* pOBJ_msg_point_m_point, u32 point, bool isPlus) {
    // workaround
    auto SetObjectMessageNoAnalyze = [](cGUIObjMessage* object, const MtString& msg) {
        if (object != nullptr) {
            object->setMessage(msg, msg.length());
        }
    };
    MtString tmpstr;
    if (point > 9999999) {
        point = 9999999;
    }
    cGUIUtility::makeNumberString(tmpstr, point, false);
    if (isPlus) {
        MtStringEx<32> tmpstr_ex("+");
        tmpstr_ex += tmpstr;
        SetObjectMessageNoAnalyze(pOBJ_msg_point_m_point, tmpstr_ex);
    } else {
        SetObjectMessageNoAnalyze(pOBJ_msg_point_m_point, tmpstr);
    }
}

void SetMessageTime(cGUIObjMessage* pOBJ_msg_time_m_time_sec, cGUIObjMessage* pOBJ_msg_time_m_time_msec, f32 time, bool isPlus) {
    // workaround
    auto SetObjectMessageNoAnalyze = [](cGUIObjMessage* object, const MtString& msg) {
        if (object != nullptr) {
            object->setMessage(msg, msg.length());
        }
    };
    MtStringEx<16> tmpstr;
    u32 tmp = static_cast<u32>(time * 100.0f);
    if (tmp > 5999999) {
        tmp = 5999999;
    }
    if (isPlus) {
        tmp /= 100;
        tmpstr.format("+%u", tmp);
        SetObjectMessageNoAnalyze(pOBJ_msg_time_m_time_sec, tmpstr);
        SetObjectMessageNoAnalyze(pOBJ_msg_time_m_time_msec, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 13));
    } else {
        const u32 ms = tmp % 100;
        tmp /= 100;
        const u32 m = tmp % 60;
        tmp /= 60;
        const u32 s = tmp;
        tmpstr.format("%u'%02u''", s, m);
        SetObjectMessageNoAnalyze(pOBJ_msg_time_m_time_sec, tmpstr);
        tmpstr.format("%02u", ms);
        SetObjectMessageNoAnalyze(pOBJ_msg_time_m_time_msec, tmpstr);
    }
}

MtObject* uGUIQuestActive::MyDTI::newInstance() const {
    return new (16u) uGUIQuestActive;
}

void* uGUIQuestActive::operator new(size_t sz, u32 align) {
    return uGUIQuestActive::getAllocator()->memAlloc(sz, align, uGUIQuestActive::DTI.getID());
}

uGUIQuestActive::uGUIQuestActive() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mpSeRes = nullptr;
    mpINST_Null = nullptr;
    mpINST_Null_all = nullptr;
    mpINST_Null_quest = nullptr;
    mpINST_move_color = nullptr;
    mpOBJ_move_color_Null = nullptr;
    mpOBJ_move_color_ColorAdjust = nullptr;
    mpINST_partyquest = nullptr;
    mpOBJ_partyquest_m_partyquest = nullptr;
    mpOBJ_partyquest_m_name = nullptr;
    mNullX = 0.0f;
    mNullYs.fill(0.0f);
    ActiveQuestInfo invalid_active_quest_info = {nQuest::INVALID_SCHEDULE_ID, 0u, 0u};
    mActiveQuestInfos.fill(invalid_active_quest_info);
    mActiveQuestNum = 0u;
    mStep = STEP_DEFAULT;
    mNextActiveQuestInfos.fill(invalid_active_quest_info);
    mNextActiveQuestNum = 0u;
    mNextLostBitmap = 0u;
    mNextMoveBitmap = 0u;
    mNextAddBitmap = 0u;
    mNextDispIndexs.fill(0u);
    mCnt = 0.0f;
    mMode = MODE_QUEST;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestActive"), 0u, false);
}

uGUIQuestActive::~uGUIQuestActive() {
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIQuestActive::loadResource() {
    if (mpGUIRes == nullptr) {
        u32 t0 = getArcTag(0u);
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t0, rArchiveListArray::convSearchId("RES_ID_ACTIVEQUEST01_GUI"), 129u, 1436867506l))) != nullptr) {
            if (!sQuestManagerExt::getInstance()->isCycleContentsPlayNowAll()) {
                cQuestManagerBase* t1 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS);
                if (t1 != nullptr) {
                    if (static_cast<cEndContentsManager*>(t1)->isPlayNow()) {
                        if (mpSeRes == nullptr) {
                            u32 t2 = getArcTag(0u);
                            if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                                return true;
                            } else {
                                return false;
                            }
                        } else {
                            return true;
                        }
                    } else {
                        return true;
                    }
                } else {
                    return true;
                }
            } else {
                if (mpSeRes == nullptr) {
                    u32 t2 = getArcTag(0u);
                    if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return true;
                }
            }
        } else {
            return false;
        }
    } else {
        if (!sQuestManagerExt::getInstance()->isCycleContentsPlayNowAll()) {
            cQuestManagerBase* t1 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS);
            if (t1 != nullptr) {
                if (static_cast<cEndContentsManager*>(t1)->isPlayNow()) {
                    if (mpSeRes == nullptr) {
                        u32 t2 = getArcTag(0u);
                        if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        return true;
                    }
                } else {
                    return true;
                }
            } else {
                return true;
            }
        } else {
            if (mpSeRes == nullptr) {
                u32 t2 = getArcTag(0u);
                if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                    return true;
                } else {
                    return false;
                }
            } else {
                return true;
            }
        }
    }
}

void uGUIQuestActive::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_HUD), true);
    setPlay(true);
    setPlayingFlow(getFlow(3u), true);
    getCastInstance(mpINST_Null, 2u);
    getCastInstance(mpINST_Null_all, 3u);
    getCastInstance(mpINST_Null_quest, 8u);
    getCastInstance(mpINST_move_color, 61u);
    {
        cGUIObjNull* object = nullptr;
        if (mpINST_move_color != nullptr) {
            object = static_cast<cGUIObjNull*>(mpINST_move_color->getObjectFromId(2u));
        }
        mpOBJ_move_color_Null = object;
    }
    {
        cGUIObjColorAdjust*& result = mpOBJ_move_color_ColorAdjust;
        cGUIObjColorAdjust* object = nullptr;
        if (mpINST_move_color != nullptr) {
            object = static_cast<cGUIObjColorAdjust*>(mpINST_move_color->getObjectFromId(3u));
        }
        result = object;
    }
    getCastInstance(mpINST_partyquest, 23u);
    getCastObjectMessage(
        mpOBJ_partyquest_m_partyquest,
        mpINST_partyquest,
        26u,
        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 2u));
    getCastObject(mpOBJ_partyquest_m_name, mpINST_partyquest, 32u);
    if (mpINST_Null_quest != nullptr) {
        mNullX = mpINST_Null_quest->getPositionX();
    }
    const f32 offset = static_cast<f32>(getVariableInitParamS32FromId(1u));
    for (u32 i = 0; i < 3; ++i) {
        Quest& quest = mQuests[i];
        quest.setup(this, mpINST_Null_quest, i != 0);
        cGUIInstNull* const null_quest = quest.mpINST_Null_quest;
        if (null_quest != nullptr) {
            const f32 y = null_quest->getPositionY() + offset * static_cast<f32>(i);
            mNullYs[i] = y;
            null_quest->setPositionY(y);
            null_quest->setVisible(false);
        }
    }
    contentSetup(mContent);
    cGUIUtility::setVisible(mpINST_Null_all, false);
    setInstNull(mpINST_Null, true);
    setNextFunc(&uGUIQuestActive::updateInit);
}

void uGUIQuestActive::Quest::setup(uGUIQuestActive* uGui, cGUIInstNull* pINST_Null_quest, bool isDuplicate) {
    if (uGui != nullptr && pINST_Null_quest != nullptr) {
        if (isDuplicate) {
            uGui->getCastDupliInstance(mpINST_Null_quest, pINST_Null_quest);
            cGUIUtility::setExecuteTree(mpINST_Null_quest, true);
        } else {
            mpINST_Null_quest = pINST_Null_quest;
        }
    
        uGui->instTitleSetupAsQuestName(mInstTitle, mpINST_Null_quest, 4u);
    
        GetInstanceFromId(mpINST_Null_quest, mpINST_fix_icon_quest, 24u);
        GetObjectFromId(mInstTitle.mpINST_anim, mpOBJ_msg_fix_title_ColorAdjust, 15u);
    
        mIconQuest.setup(uGui, mpINST_fix_icon_quest);
        mIconQuest.setSize(uGUIBase::cReferenceUIIconQuest::SIZE_SMALL);
        uGui->setSequenceId(mpINST_fix_icon_quest, 1u, true);
    
        const u32 ID_INST_msg_fix_goals[3] = { 5, 7, 6 };
        for (u32 i = 0; i < 3; i++) {
            uGui->instTitleSetupAsQuestPurpose(mPurposes[i], mpINST_Null_quest, ID_INST_msg_fix_goals[i]);
        }
    }
}

void uGUIQuestActive::contentSetup(uGUIQuestActive::Content& content) {
    getCastInstance<cGUIInstNull*>(content.mpINST_Null_quest00, 43);
    getCastInstance<cGUIInstAnimation*>(content.mpINST_partyquest00, 53);
    getCastObject<cGUIObjTexture*>(content.mpOBJ_partyquest00_questtext00, 53, 39);
    getCastInstance<cGUIInstAnimation*>(content.mpINST_msg_time, 54);
    setSequenceId(content.mpINST_msg_time, 1, true);
    getCastObjectMessage<cGUIObjMessage*>(content.mpOBJ_msg_time_m_ctgry, 54, 36, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 10));
    getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_time_m_time01, 54, 20);
    getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_time_m_time02, 54, 30);
    getCastObject<cGUIObjChildAnimationRoot*>(content.mpOBJ_msg_time_msg_childtime, 54, 38);
    getCastObject<cGUIObjChildAnimationRoot*>(content.mpOBJ_msg_time_msg_childtime01, 54, 42);
    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
        getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_childtime_m_time, content.mpOBJ_msg_time_msg_childtime, 8);
        getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_childtime_m_time00, content.mpOBJ_msg_time_msg_childtime, 7);
    }
    if (content.mpOBJ_msg_time_msg_childtime01 != nullptr) {
        getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_childtime01_m_time, content.mpOBJ_msg_time_msg_childtime01, 8);
        getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_childtime01_m_time00, content.mpOBJ_msg_time_msg_childtime01, 7);
    }
    getCastInstance<cGUIInstAnimation*>(content.mpINST_msg_point, 55);
    setSequenceId(content.mpINST_msg_point, 1, true);
    getCastObjectMessage<cGUIObjMessage*>(content.mpOBJ_msg_point_m_ctgry, 55, 24, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 11));
    getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_point_m_point, 55, 7);
    getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_point_m_point01, 55, 26);
    getCastObjectMessage<cGUIObjMessage*>(content.mpOBJ_msg_point_m_unit, 55, 16, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 12));
    getCastObject<cGUIObjMessage*>(content.mpOBJ_msg_point_m_point00, 55, 20);
    getCastObjectMessage<cGUIObjMessage*>(content.mpOBJ_msg_point_m_unit00, 55, 25, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 12));
    cGUIInstNull* inst_null_quest;
    getCastInstance<cGUIInstNull*>(inst_null_quest, 43);
    instTitleSetupAsQuestName(content.mInstTitle, inst_null_quest, 79);
    getCastInstance<cGUIInstAnimation*>(content.mpINST_fix_icon_quest, 48);
    content.mIconQuest.setup(this, content.mpINST_fix_icon_quest);
    content.mIconQuest.setSize(uGUIBase::cReferenceUIIconQuest::SIZE_SMALL);
    content.mIconQuest.setDisp(uGUIBase::cReferenceUIIconQuest::TYPE_CYCLE_CONTENTS, uGUIBase::cReferenceUIIconQuest::STATE_CURRENT);
    const u32 INST_msg_fix_goals[3] = {45, 46, 47};
    for (u32 i = 0; i < 3; ++i) {
        instTitleSetupAsQuestPurpose(content.mPurposes[i], inst_null_quest, INST_msg_fix_goals[i]);
    }
}

void uGUIQuestActive::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestActive::updateWait);
}

void uGUIQuestActive::kill() {
    this->uGUIBase::kill();
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuestActive::updateWait() {
    checkMode();
    
    bool is_visible = false;
    switch (mMode) {
    case MODE_QUEST:
        is_visible = updateQuest();
        break;
    case MODE_CYCLE_CONTENT:
    case MODE_END_CONTENT:
    case MODE_CLAN_DUNGEON:
        is_visible = updateContent();
        break;
    default:
        break;
    }
    
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isSpUIF(3)) {
        mCnt = 5.0f;
        is_visible = false;
    }
    
    cGUIUtility::setVisible(mpINST_Null_all, is_visible);
    
    if (is_visible) {
        cCharacterData* const char_data = sGame::getInstance()->getCharData();
        const cCharacterData::stOptionData& option_data = char_data->mCharData.mOption;
        MtVector4 color_scale(1.0f, 1.0f, 1.0f, static_cast<f32>(option_data.mAlphaHUDCmn) / 100.0f);
        cGUIUtility::setColorScale(mpINST_Null, color_scale);
    } else {
        clearAllMessages();
    }
}

__attribute__((weak)) void uGUIQuestActive::checkMode() {
    DDON_STUB("uGUIQuestActive::checkMode")
    /* stub */
}

__attribute__((weak)) bool uGUIQuestActive::updateQuest() {
    DDON_STUB("uGUIQuestActive::updateQuest")
    return {};
}

bool uGUIQuestActive::updateContent() {
    if (!isReceiveContentTimer()) {
        return false;
    }
    
    contentCheckAnimationAddPoint(mContent);
    contentCheckAnimationAddTime(mContent);
    
    const bool is_disp_point = isDispContentPoint();
    if (is_disp_point) {
        const u32 point = getContentPoint();
        contentSetPoint(mContent, point);
    }
    setInstanceVisible(mContent.mpINST_msg_point, is_disp_point);
    
    const bool is_disp_timer = isDispContentTimer();
    if (is_disp_timer) {
        const f32 time = getContentTime();
        contentSetTime(mContent, time);
    }
    setInstanceVisible(mContent.mpINST_msg_time, is_disp_timer);
    
    const bool is_disp_info = isDispContentInfo();
    if (is_disp_info) {
        f32 quest_text_frame = 0.0f;
        switch (mMode) {
        case MODE_CYCLE_CONTENT:
            quest_text_frame = 0.0f;
            break;
        case MODE_END_CONTENT:
            quest_text_frame = 1.0f;
            break;
        case MODE_CLAN_DUNGEON:
            quest_text_frame = 2.0f;
            break;
        default:
            break;
        }
        cGUIUtility::setCurrentFrame(mContent.mpOBJ_partyquest00_questtext00, quest_text_frame, true);
    
        instTitleSetMessage(mContent.mInstTitle, getContentName());
    
        const u32 purpose_num = getContentPurposeNum();
        for (u32 i = 0; i < purpose_num; i++) {
            InstTitle& purpose = mContent.mPurposes[i];
            const MT_CTSTR msg = getContentPurpose(i);
            instTitleSetMessage(purpose, msg);
            setInstanceVisible(purpose.mpINST_anim, true);
        }
        for (u32 i = purpose_num; i < MAX_CONTENT_PURPOSE_NUM; i++) {
            InstTitle& purpose = mContent.mPurposes[i];
            setInstanceVisible(purpose.mpINST_anim, false);
            purpose.clearMessage();
        }
    }
    
    setInstanceVisible(mContent.mpINST_Null_quest00, is_disp_info);
    setInstanceVisible(mContent.mpINST_partyquest00, is_disp_info);
    return true;
}

void uGUIQuestActive::clearAllMessages() {
    if (mQuests.elems[0].mInstTitle.mpOBJ_msg != nullptr) {
        mQuests.elems[0].mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[0].mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mQuests.elems[0].mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[0].mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mQuests.elems[0].mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[0].mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mQuests.elems[0].mPurposes.elems[2].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mInstTitle.mpOBJ_msg != nullptr) {
        mQuests.elems[1].mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mQuests.elems[1].mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mQuests.elems[1].mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mQuests.elems[1].mPurposes.elems[2].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mInstTitle.mpOBJ_msg != nullptr) {
        mQuests.elems[2].mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mQuests.elems[2].mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mQuests.elems[2].mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mQuests.elems[2].mPurposes.elems[2].mpOBJ_msg->clearMessage();
    }
    mContent.clearAllMessages();
}

u32 uGUIQuestActive::getActiveQuestInfos(uGUIQuestActive::ActiveQuestInfos& activeQuestInfos) {
    u32 quest_num = 0;
    bool is_disp_quest_guide = true;
    bool is_quest_guide_auto = true;
    cCharacterData* const character_data = sGame::getInstance()->getCharData();
    const cCharacterData::stOptionData& option_data = character_data->getOptionData();
    is_disp_quest_guide = option_data.mIsDispQuestGuide;
    is_quest_guide_auto = option_data.mIsQuestGuideAuto;
    if (is_disp_quest_guide) {
        for (u32 quest_i = 0; quest_i < 3; quest_i++) {
            activeQuestInfos[quest_i].reset();
            const u32 schedule_id = sQuestManagerExt::getInstance()->getActiveQuest(quest_i);
            if (nQuest::isDispActiveQuest(nQuest::SCHEDULE_ID(schedule_id))) {
                if (schedule_id != nQuest::INVALID_SCHEDULE_ID) {
                    activeQuestInfos[quest_num].set(schedule_id, quest_i, quest_num);
                    quest_num++;
                }
            }
        }
        if (is_quest_guide_auto) {
            cCharacterData* pData = sGame::getInstance()->getCharData();
            if (sQuestManagerExt::getInstance()->getActiveQuestDispType() == nQuest::QUEST_UI_DISP_TYPE_MAIN) {
                const nQuest::QUEST_UI_DISP_TYPE* sort_table = QuestSortTableMain;
                if (pData->getOptionData().mIsQuestGuideAuto) {
                    switch (pData->getOptionData().mQuestGuidePrio) {
                    case nQuest::QUEST_UI_DISP_TYPE_LIGHT:
                        sort_table = QuestSortTableLight;
                        break;
                    case nQuest::QUEST_UI_DISP_TYPE_SET:
                        sort_table = QuestSortTableSet;
                        break;
                    default:
                        break;
                    }
                }
                for (u32 i = 0; i < 5 && quest_num < 3; i++) {
                    const nQuest::QUEST_TYPE quest_type = nQuest::getQuestType(sort_table[i]);
                    nQuest::GUIActiveDataArray listIndex;
                    sQuestManagerExt::getInstance()->getOrderQuestActiveDataList(quest_type, listIndex);
                    for (u32 i = 0; i < listIndex.length() && quest_num < 3; i++) {
                        if (listIndex[i]->isOrder()) {
                            if (!sQuestManagerExt::getInstance()->isActiveQuest(listIndex[i]->getScheduleId(), nullptr, -1)) {
                                activeQuestInfos[quest_num].set(listIndex[i]->getScheduleId(), 3, quest_num);
                                quest_num++;
                            }
                        }
                    }
                    listIndex.deleteAll(-1);
                }
            }
        }
    }
    return quest_num;
}

__attribute__((weak)) void uGUIQuestActive::updateDisp(const uGUIQuestActive::ActiveQuestInfos& activeQuestInfos, u32 activeQuestNum) {
    DDON_STUB("uGUIQuestActive::updateDisp")
    /* stub */
}

void uGUIQuestActive::contentCheckAnimationAddTime(uGUIQuestActive::Content& content) {
    if (content.mpINST_msg_time == nullptr) {
        return;
    }
    if (content.mpINST_msg_time->getSequenceId() != 0xF4243) {
        return;
    }
    if (!isEndAnimation(static_cast<cGUIInstance*>(content.mpINST_msg_time))) {
        return;
    }
    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
        u32 t0 = content.mpOBJ_msg_time_msg_childtime->getChildSequenceId();
        if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
            f32 t1 = content.mpOBJ_msg_time_msg_childtime->getChildAnimationCurrentFrame();
            setSequenceId(content.mpINST_msg_time, 1u, true);
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t0);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(t1);
                }
            }
        } else {
            setSequenceId(content.mpINST_msg_time, 1u, true);
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t0);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
                }
            }
        }
    } else {
        setSequenceId(content.mpINST_msg_time, 1u, true);
        if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
            content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(0u);
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
            }
        }
    }
}

void uGUIQuestActive::contentSetPoint(uGUIQuestActive::Content& content, u32 point) {
    if (content.mpINST_msg_point == nullptr || content.mpINST_msg_point->getSequenceId() != 1000003u) {
        cGUIObjMessage* const t1 = content.mpOBJ_msg_point_m_point;
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(point > 9999999u ? 9999999u : point), false);
        if (t1 != nullptr) {
            t1->setMessage(str.ptr(), str.length());
        }
    } else {
        cGUIObjMessage* const t2 = content.mpOBJ_msg_point_m_point01;
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(point > 9999999u ? 9999999u : point), false);
        if (t2 != nullptr) {
            t2->setMessage(str.ptr(), str.length());
        }
    }
}

void uGUIQuestActive::contentSetTime(uGUIQuestActive::Content& content, f32 time) {
    if (cGUIUtility::getSequenceId(content.mpINST_msg_time) == 1000003u) {
        SetMessageTime(content.mpOBJ_msg_childtime01_m_time, content.mpOBJ_msg_childtime01_m_time00, time, false);
    } else {
        SetMessageTime(content.mpOBJ_msg_childtime_m_time, content.mpOBJ_msg_childtime_m_time00, time, false);
    }
    const u32 seq_id = cGUIUtility::getSequenceId(content.mpOBJ_msg_time_msg_childtime);
    if (60.0f > time) {
        const s32 time_seconds = static_cast<s32>(time);
        const s32 last_time_seconds = static_cast<s32>(content.mLastTime);
        if (time_seconds < last_time_seconds) {
            if (seq_id != 1000004u) {
                auto* child = content.mpOBJ_msg_time_msg_childtime;
                if (child != nullptr) {
                    cGUIUtility::setSequenceId(child, 1000004u, false);
                    child->setChildAnimationCurrentFrame(0.0f);
                }
                requestMissionSe(4);
            } else {
                requestMissionSe(5);
            }
        }
    } else if (seq_id != 1u) {
        auto* child = content.mpOBJ_msg_time_msg_childtime;
        if (child != nullptr) {
            cGUIUtility::setSequenceId(child, 1u, false);
            child->setChildAnimationCurrentFrame(0.0f);
        }
    }
    content.mLastTime = time;
}

void uGUIQuestActive::Quest::setScheduleId(uGUIQuestActive* uGui, const uGUIQuestActive::ActiveQuestInfo& activeQuestInfo) {
    const nQuest::SCHEDULE_ID schedule_id(activeQuestInfo.mScheduleId);
    mIconQuest.setSdlId(schedule_id, 1, nullptr);
    const MT_CTSTR quest_name = sQuestManagerExt::getInstance()->getQuestName(sQuestManagerExt::getInstance()->getQuestId(schedule_id));
    setTitle(uGui, quest_name);
    u32 purpose_num = 1;
    u32 purpose_i = 0;
    uGUIQuestActive::InstTitle& purpose = mPurposes[purpose_i];
    const MT_CTSTR purpose_text = sQuestManagerExt::getInstance()->getQuestPartyPurposeMsg(sQuestManagerExt::getInstance()->getQuestId(schedule_id));
    uGui->setMsgAnalyzerScheduleId(schedule_id);
    cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(schedule_id);
    if (pInfo != nullptr) {
        uGui->setMsgAnalyzerWork(0, static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestTargetNumNow(schedule_id));
        uGui->setMsgAnalyzerWork(1, pInfo->mNum);
    }
    uGui->instTitleSetMessage(purpose, purpose_text);
    for (u32 i = purpose_num; i < MAX_PURPOSE_NUM; ++i) {
        uGUIQuestActive::InstTitle& purpose = mPurposes[i];
        cGUIUtility::setVisible(purpose.mpINST_anim, false);
        purpose.clearMessage();
    }
}

void uGUIQuestActive::evAddPoint(u32 point) {
    if (mContent.mpINST_msg_point != nullptr) {
        if (mContent.mpINST_msg_point->getSequenceId() == 0xF4243) {
            u32 t0 = mContent.mAddPoint;
            mContent.mAddPoint = point + t0;
            SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, point + t0, true);
        } else {
            setSequenceId(mContent.mpINST_msg_point, 0xF4243u, true);
            mContent.mAddPoint = point;
            if (mpSeRes != nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 2u);
                SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, mContent.mAddPoint, true);
            } else {
                SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, point, true);
            }
        }
    } else {
        setSequenceId(static_cast<cGUIInstAnimation*>(nullptr), 0xF4243u, true);
        mContent.mAddPoint = point;
        if (mpSeRes != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 2u);
            SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, mContent.mAddPoint, true);
        } else {
            SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, point, true);
        }
    }
}

void uGUIQuestActive::evAddTime(f32 time) {
    contentEventAddTime(mContent, time);
}

void uGUIQuestActive::contentEventAddTime(uGUIQuestActive::Content& content, f32 time) {
    if (cGUIUtility::getSequenceId(content.mpINST_msg_time) != 1000003) {
        contentSetTimeSeqId(content, 1000003);
        content.mAddTime = time;
        requestMissionSe(3);
    } else {
        content.mAddTime += time;
    }
    SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, content.mAddTime, true);
}

void uGUIQuestActive::instTitleSetupAsQuestName(uGUIQuestActive::InstTitle& instTitle, cGUIInstNull* pINST_Null_quest, u32 instanceId) {
    if (pINST_Null_quest != nullptr) {
        GetInstanceFromId(pINST_Null_quest, instTitle.mpINST_anim, instanceId);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_msg, 6u);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_null_base, 10u);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_left, 17u);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_center, 18u);
    }
}

void uGUIQuestActive::instTitleSetupAsQuestPurpose(uGUIQuestActive::InstTitle& instTitle, cGUIInstNull* pINST_Null_quest, u32 instanceId) {
    if (pINST_Null_quest != nullptr) {
        GetInstanceFromId(pINST_Null_quest, instTitle.mpINST_anim, instanceId);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_msg, 6u);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_null_base, 8u);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_left, 10u);
        GetObjectFromId(instTitle.mpINST_anim, instTitle.mpOBJ_center, 11u);
    }
}

void uGUIQuestActive::Quest::setTitle(uGUIQuestActive* uGui, MT_CTSTR title) {
    bool is_title_visible = false;
    if (uGui != nullptr && title != nullptr) {
        if (title[0] != '\0') {
        is_title_visible = true;
        uGui->instTitleSetMessage(mInstTitle, title);
        }
    }
    cGUIUtility::setVisible(mInstTitle.mpINST_anim, is_title_visible);
    if (!is_title_visible) {
        mInstTitle.clearMessage();
    }
}

void uGUIQuestActive::Content::clearAllMessages() {
    if (mpOBJ_msg_time_m_time01 != nullptr) {
        mpOBJ_msg_time_m_time01->clearMessage();
    }
    if (mpOBJ_msg_time_m_time02 != nullptr) {
        mpOBJ_msg_time_m_time02->clearMessage();
    }
    if (mpOBJ_msg_childtime_m_time != nullptr) {
        mpOBJ_msg_childtime_m_time->clearMessage();
    }
    if (mpOBJ_msg_childtime_m_time00 != nullptr) {
        mpOBJ_msg_childtime_m_time00->clearMessage();
    }
    if (mpOBJ_msg_childtime01_m_time != nullptr) {
        mpOBJ_msg_childtime01_m_time->clearMessage();
    }
    if (mpOBJ_msg_childtime01_m_time00 != nullptr) {
        mpOBJ_msg_childtime01_m_time00->clearMessage();
    }
    if (mpOBJ_msg_point_m_point != nullptr) {
        mpOBJ_msg_point_m_point->clearMessage();
    }
    if (mpOBJ_msg_point_m_point01 != nullptr) {
        mpOBJ_msg_point_m_point01->clearMessage();
    }
    if (mpOBJ_msg_point_m_point00 != nullptr) {
        mpOBJ_msg_point_m_point00->clearMessage();
    }
    if (mInstTitle.mpOBJ_msg != nullptr) {
        mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mPurposes.elems[2].mpOBJ_msg->clearMessage();
        return;
    }
}

const MtDTI& uGUIQuestActive::getDTI() const {
    return uGUIQuestActive::DTI;
}

template MtTypedArray<nQuest::cGUIActiveData>::~MtTypedArray();

