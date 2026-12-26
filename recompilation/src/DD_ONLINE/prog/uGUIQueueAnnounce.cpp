// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQueueAnnounce.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cLightQuestManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const MtColor elf_tblColorQuestState_25b4160[11] __asm__("_ZL18tblColorQuestState") __attribute__((visibility("hidden")));

static const u32 tblSEIdQuestState[23] = {
    101,
    109,
    105,
    109,
    104,
    103,
    107,
    602,
    102,
    110,
    108,
    106,
    105,
    600,
    601,
    102,
    105,
    105,
    109,
    109,
    114,
    115,
    116,
};

static const f32 tblFixFQuestType[7] = {
    0x0p+0f,
    0x1.4p+3f,
    0x1.4p+4f,
    0x1.ep+4f,
    0x1.4p+5f,
    0x1.9p+5f,
    0x1.4p+4f,
};

static const f32 tblFixFQuestState[11] = {
    0x0p+0f,
    0x1p+0f,
    0x1p+1f,
    0x1.8p+1f,
    0x1p+2f,
    0x1.4p+2f,
    0x1.8p+2f,
    0x1.2p+3f,
    0x1.cp+2f,
    0x1p+3f,
    0x1.2p+3f,
};

uGUIQueueAnnounceQuest::~uGUIQueueAnnounceQuest() {
}

uGUIQueueAnnounceQuestAllClear::~uGUIQueueAnnounceQuestAllClear() {
}

const MtDTI& uGUIQueueAnnounce::getDTI() const {
    return uGUIQueueAnnounce::DTI;
}

uGUIQueueAnnounce::uGUIQueueAnnounce() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mType = TYPE_NUM;
    mState = STATE_NUM;
    mNumber = 0;
    mScheduleId = nQuest::INVALID_SCHEDULE_ID.nQuest::SCHEDULE_ID::operator unsigned int();
    mIsFadeOut = false;
    mFadeCount = 0.0f;
    mFadeCountChk = 2.0f;
    mBaseF = mBaseF | 32u;
    mEndType = 1;
}

uGUIQueueAnnounce::~uGUIQueueAnnounce() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQueueAnnounce::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQueueAnnounce::move() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isBlackOut() || sFlag::getInstance()->chkFlag_SystemFix(5) || sFlag::getInstance()->chkFlag_SystemFix(6)) {
        return;
    }
    uGUIBase::move();
}

void uGUIQueueAnnounce::draw(cDraw* pDraw) {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isBlackOut() || sFlag::getInstance()->chkFlag_SystemFix(5) || sFlag::getInstance()->chkFlag_SystemFix(6)) {
        return;
    }
    uGUIBase::draw(pDraw);
}

void uGUIQueueAnnounce::updateExit() {
    end();
}

MtObject* uGUIQueueAnnounce::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnounce;
}

const MtDTI& uGUIQueueAnnounceCaution::getDTI() const {
    return uGUIQueueAnnounceCaution::DTI;
}

void* uGUIQueueAnnounceCaution::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnounceCaution::getAllocator()->memAlloc(sz, align, uGUIQueueAnnounceCaution::DTI.getID());
}

uGUIQueueAnnounceCaution::uGUIQueueAnnounceCaution() {
    mFadeCount = 0.0f;
    mFadeCountChk = 2.0f;
    mpOBJ_msg_announce_m_announce = nullptr;
    mpINST_anim = nullptr;
    mpINST_Null_all = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIQueueAnnounceCaution"), 0u, false);
}

uGUIQueueAnnounceCaution::~uGUIQueueAnnounceCaution() {
}

bool uGUIQueueAnnounceCaution::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ANNOUNCE_EX_GUI"), 129u, 1471250667l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQueueAnnounceCaution::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(6u), true);
    setPlay(true);
    switch (static_cast<unsigned int>(mState - 11)) {
        case 0:
        {
            setFlowAndInit(3u, false);
            mpINST_anim = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
            setObjectMessageFromId(3u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 20u), 0u, false);
            mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
            break;
        }
        case 1:
        {
            setFlowAndInit(6u, false);
            mpINST_anim = static_cast<cGUIInstAnimation*>(getInstance(6u, false));
            setObjectMessageFromId(6u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 42u), 0u, false);
            mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
            break;
        }
        case 2:
        {
            setFlowAndInit(7u, false);
            mpINST_anim = static_cast<cGUIInstAnimation*>(getInstance(7u, false));
            setObjectMessageFromId(7u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 67u), 0u, false);
            mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
            break;
        }
        case 3:
        {
            setFlowAndInit(8u, false);
            mpINST_anim = static_cast<cGUIInstAnimation*>(getInstance(8u, false));
            setObjectMessageFromId(8u, 22u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 68u), 0u, false);
            mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
            break;
        }
        default:
        {
            mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
            break;
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceCaution::updateInit);
}

void uGUIQueueAnnounceCaution::updateInit() {
    setSequenceId(mpINST_anim, 2u, true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceCaution::updateIn);
    if (static_cast<int>(mState) > -1) {
        if (static_cast<unsigned int>(mState) <= 22) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, tblSEIdQuestState[mState]);
        }
    }
}

void uGUIQueueAnnounceCaution::updateIn() {
    if (!isEndAnimation(static_cast<cGUIInstance*>(mpINST_anim))) {
        return;
    }
    setSequenceId(mpINST_anim, 1u, true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceCaution::updateWait);
}

void uGUIQueueAnnounceCaution::updateWait() {
    mFadeCount = mFadeCount + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
    if (mFadeCount >= mFadeCountChk) {
        setSequenceId(mpINST_anim, 3u, true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceCaution::updateOut);
        mIsFadeOut = true;
    }
}

void uGUIQueueAnnounceCaution::updateOut() {
    if (!isEndAnimation(static_cast<cGUIInstance*>(mpINST_anim))) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceCaution::updateExit);
}

MtObject* uGUIQueueAnnounceCaution::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnounceCaution;
}

const MtDTI& uGUIQueueAnnouncePawn::getDTI() const {
    return uGUIQueueAnnouncePawn::DTI;
}

void* uGUIQueueAnnouncePawn::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnouncePawn::getAllocator()->memAlloc(sz, align, uGUIQueueAnnouncePawn::DTI.getID());
}

uGUIQueueAnnouncePawn::uGUIQueueAnnouncePawn() {
    mFrameCount = 0.0f;
    mFrameCountMax = 2.0f;
    mpOBJ_fix_pawn_f_pawnfont01_m_num = nullptr;
    mpOBJ_fix_pawn_f_pawnfont00_m_num = nullptr;
    mpOBJ_fix_pawn_f_pawnfont02_f_num = nullptr;
    mpOBJ_fix_pawn_f_pawnfont01_f_num = nullptr;
    mpOBJ_fix_pawn_f_pawnfont00_f_num = nullptr;
    mpOBJ_fix_pawn_f_pawnfont02 = nullptr;
    mpOBJ_fix_pawn_f_pawnfont01 = nullptr;
    mpOBJ_fix_pawn_f_pawnfont00 = nullptr;
    mpOBJ_fix_pawn_f_ColorAdjust00 = nullptr;
    mpOBJ_msg_fix_anounce_f_ColorAdjust01 = nullptr;
    mpOBJ_msg_fix_anounce_f_ColorAdjust00 = nullptr;
    mpOBJ_msg_fix_anounce_f_Null = nullptr;
    mpOBJ_msg_fix_anounce_m_anounce = nullptr;
    mpINST_msg_fix_anounce = nullptr;
    mpINST_fix_pawn = nullptr;
    mpINST_Null_all = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIQueueAnnouncePawn"), 0u, false);
}

uGUIQueueAnnouncePawn::~uGUIQueueAnnouncePawn() {
}

bool uGUIQueueAnnouncePawn::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ANOUNCE_PAWN_GUI"), 129u, 1419490000l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQueueAnnouncePawn::setup() {
    this->uGUIBase::setup();
    if (mIsEndLoadResource) {
        mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
        mpINST_fix_pawn = static_cast<cGUIInstAnimation*>(getInstance(6u, false));
        mpINST_msg_fix_anounce = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
        mpOBJ_msg_fix_anounce_m_anounce = static_cast<cGUIObjMessage*>(getObjectFromId(3u, 2u));
        mpOBJ_msg_fix_anounce_f_Null = static_cast<cGUIObjNull*>(getObjectFromId(3u, 17u));
        mpOBJ_msg_fix_anounce_f_ColorAdjust00 = static_cast<cGUIObjColorAdjust*>(getObjectFromId(3u, 16u));
        mpOBJ_msg_fix_anounce_f_ColorAdjust01 = static_cast<cGUIObjColorAdjust*>(getObjectFromId(3u, 8u));
        mpOBJ_fix_pawn_f_ColorAdjust00 = static_cast<cGUIObjColorAdjust*>(getObjectFromId(6u, 8u));
        mpOBJ_fix_pawn_f_pawnfont00 = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(6u, 22u));
        mpOBJ_fix_pawn_f_pawnfont01 = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(6u, 23u));
        mpOBJ_fix_pawn_f_pawnfont02 = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(6u, 21u));
        cGUIObject* v0_9;
        if (mpOBJ_fix_pawn_f_pawnfont00 == nullptr) {
            v0_9 = nullptr;
        } else {
            if (mpOBJ_fix_pawn_f_pawnfont00->mpChildRoot == nullptr) {
                v0_9 = nullptr;
            } else {
                v0_9 = mpOBJ_fix_pawn_f_pawnfont00->mpChildRoot->getObjectFromId(4u);
            }
        }
        mpOBJ_fix_pawn_f_pawnfont00_f_num = static_cast<cGUIObjTexture*>(v0_9);
        cGUIObject* v1_0;
        if (mpOBJ_fix_pawn_f_pawnfont01 == nullptr) {
            v1_0 = nullptr;
        } else {
            if (mpOBJ_fix_pawn_f_pawnfont01->mpChildRoot == nullptr) {
                v1_0 = nullptr;
            } else {
                v1_0 = mpOBJ_fix_pawn_f_pawnfont01->mpChildRoot->getObjectFromId(4u);
            }
        }
        mpOBJ_fix_pawn_f_pawnfont01_f_num = static_cast<cGUIObjTexture*>(v1_0);
        cGUIObject* v2_0;
        if (mpOBJ_fix_pawn_f_pawnfont02 == nullptr) {
            v2_0 = nullptr;
        } else {
            if (mpOBJ_fix_pawn_f_pawnfont02->mpChildRoot == nullptr) {
                v2_0 = nullptr;
            } else {
                v2_0 = mpOBJ_fix_pawn_f_pawnfont02->mpChildRoot->getObjectFromId(4u);
            }
        }
        mpOBJ_fix_pawn_f_pawnfont02_f_num = static_cast<cGUIObjTexture*>(v2_0);
        cGUIObject* v3_0;
        if (mpOBJ_fix_pawn_f_pawnfont00 == nullptr) {
            v3_0 = nullptr;
        } else {
            if (mpOBJ_fix_pawn_f_pawnfont00->mpChildRoot == nullptr) {
                v3_0 = nullptr;
            } else {
                v3_0 = mpOBJ_fix_pawn_f_pawnfont00->mpChildRoot->getObjectFromId(8u);
            }
        }
        mpOBJ_fix_pawn_f_pawnfont00_m_num = static_cast<cGUIObjMessage*>(v3_0);
        cGUIObject* v4_0;
        if (mpOBJ_fix_pawn_f_pawnfont01 == nullptr) {
            v4_0 = nullptr;
        } else {
            if (mpOBJ_fix_pawn_f_pawnfont01->mpChildRoot == nullptr) {
                v4_0 = nullptr;
            } else {
                v4_0 = mpOBJ_fix_pawn_f_pawnfont01->mpChildRoot->getObjectFromId(8u);
            }
        }
        mpOBJ_fix_pawn_f_pawnfont01_m_num = static_cast<cGUIObjMessage*>(v4_0);
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(6u), true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnouncePawn::updateInit);
    }
}

void uGUIQueueAnnouncePawn::moveAfter() {
    this->uGUIBase::moveAfter();
    if (!mIsEndLoadResource) {
        return;
    }
    setFixFrame();
}

void uGUIQueueAnnouncePawn::updateInit() {
    setPlay(true);
    if (static_cast<unsigned int>(mState - 15) <= 4) {
        const MT_CTSTR msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 22; case 1u: return 25; case 2u: return 24; case 3u: return 23; case 4u: return 21; default: return 22; } }(static_cast<unsigned int>(mState - 15)));
        if (msg != nullptr) {
            if (mpOBJ_msg_fix_anounce_m_anounce != nullptr) {
                setMsgAnalyzerWork(0u, &mName.mStr[0]);
                setObjectMessage(static_cast<cGUIObject*>(mpOBJ_msg_fix_anounce_m_anounce), msg, 0u, false);
            }
        }
        setPlayingFlow(getFlow(6u), true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnouncePawn::updateIn);
        if (static_cast<int>(mState) > -1) {
            if (static_cast<unsigned int>(mState) <= 22) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, tblSEIdQuestState[mState]);
            }
        }
    } else {
        setPlayingFlow(getFlow(6u), true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnouncePawn::updateIn);
        if (static_cast<int>(mState) > -1) {
            if (static_cast<unsigned int>(mState) <= 22) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, tblSEIdQuestState[mState]);
            }
        }
    }
}

void uGUIQueueAnnouncePawn::updateIn() {
    if (!isEndFlowAnimation(false)) {
        return;
    }
    setPlayingFlow(getFlow(3u), true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnouncePawn::updateWait);
    mFrameCount = 0.0f;
    if (mState == STATE_NEXT_STAGE) {
        mFrameCountMax = sMain::getInstance()->mFps * static_cast<float>(mNumber);
    } else {
        mFrameCountMax = sMain::getInstance()->getFps() + sMain::getInstance()->getFps();
    }
}

void uGUIQueueAnnouncePawn::updateWait() {
    mFrameCount = getDeltaTime() + mFrameCount;
    if (mFrameCount >= mFrameCountMax) {
        mFrameCount = mFrameCountMax;
        setPlayingFlow(getFlow(7u), true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnouncePawn::updateOut);
        mIsFadeOut = true;
    }
}

void uGUIQueueAnnouncePawn::updateOut() {
    if (!isEndFlowAnimation(false)) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnouncePawn::updateExit);
}

__attribute__((weak)) void uGUIQueueAnnouncePawn::setFixFrame() {
    DDON_STUB("uGUIQueueAnnouncePawn::setFixFrame")
    /* stub */
}

MtObject* uGUIQueueAnnouncePawn::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnouncePawn;
}

const MtDTI& uGUIQueueAnnounceQuest::getDTI() const {
    return uGUIQueueAnnounceQuest::DTI;
}

void* uGUIQueueAnnounceQuest::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnounceQuest::getAllocator()->memAlloc(sz, align, uGUIQueueAnnounceQuest::DTI.getID());
}

uGUIQueueAnnounceQuest::uGUIQueueAnnounceQuest() {
    mpINST_Null_questanounce = nullptr;
    mpINST_msg_fix_quest = nullptr;
    mpOBJ_msg_quest_m_questname = nullptr;
    mpOBJ_msg_quest_m_questlog = nullptr;
    mpOBJ_msg_fix_quest_f_local00 = nullptr;
    mpOBJ_msg_fix_quest_f_local01 = nullptr;
    mpOBJ_msg_fix_quest_ColorAdjust_font = nullptr;
    mpOBJ_msg_fix_quest_Null_ef = nullptr;
    mpOBJ_msg_fix_quest_Null_crest = nullptr;
    mpOBJ_msg_fix_quest_f_bg02 = nullptr;
    mpOBJ_msg_fix_quest_f_bg04 = nullptr;
    mpOBJ_msg_fix_quest_Null_reward = nullptr;
    mpInstNullItems = nullptr;
    mpInstNullIconItem = nullptr;
    mpOBJ_msg_fix_quest_f_base01 = nullptr;
    mpOBJ_msg_fix_quest_f_base03 = nullptr;
    mItemNum = 0u;
    mIconItemOfsX = 0.0f;
    for (u32 i = 0; i < 5; i++) {
        mIconItem[i].pInstNull = nullptr;
    }
    setArcTag(rArchiveListArray::convTagId("uGUIQueueAnnounceQuest"), 0u, false);
}

bool uGUIQueueAnnounceQuest::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUESTLOG_GUI"), 129u, 1473740270l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQueueAnnounceQuest::setup() {
    uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_ANNOUNCE_HIGH), true);
        setPlay(true);
        getCastInstance(mpINST_Null_questanounce, 4);
        getCastInstance(mpINST_msg_fix_quest, 2);
        applyCast(mpOBJ_msg_quest_m_questname, getObjectFromId(2, 2));
        if (mState == STATE_DISCOVER) {
            MtStringEx<256> quest_name;
            quest_name.format(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 463), mName.ptr());
            setObjectMessage(mpOBJ_msg_quest_m_questname, quest_name, 0, false);
        } else {
            setObjectMessage(mpOBJ_msg_quest_m_questname, mName, 0, false);
        }
        setMsgAnalyzerScheduleId(mScheduleId);
        cLightQuestManager::cLightQuestInfo* pInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(nQuest::SCHEDULE_ID(mScheduleId));
        if (pInfo != nullptr) {
            setMsgAnalyzerWork(0, static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestTargetNumNow(nQuest::SCHEDULE_ID(mScheduleId)));
            setMsgAnalyzerWork(1, pInfo->mNum);
        } else if (mQueueAnnounceData.mDeliverItemId != 0) {
            setMsgAnalyzerWork(0, mQueueAnnounceData.mDeliverItemId);
            setMsgAnalyzerWork(1, mQueueAnnounceData.mDeliverItemNum);
            setMsgAnalyzerWork(2, mQueueAnnounceData.mDeliverItemNum);
        }
        getCastObjectMessage(mpOBJ_msg_quest_m_questlog, 2, 4, mInfo);
        getCastObject(mpOBJ_msg_fix_quest_f_local00, 2, 67);
        getCastObject(mpOBJ_msg_fix_quest_f_local01, 2, 18);
        getCastObject(mpOBJ_msg_fix_quest_ColorAdjust_font, 2, 17);
        getCastObject(mpOBJ_msg_fix_quest_Null_ef, 2, 64);
        getCastObject(mpOBJ_msg_fix_quest_Null_crest, 2, 57);
        getCastObject(mpOBJ_msg_fix_quest_f_bg02, 2, 49);
        getCastObject(mpOBJ_msg_fix_quest_f_bg04, 2, 53);
        getCastObject(mpOBJ_msg_fix_quest_Null_reward, 2, 69);
        getCastInstance(mpInstNullItems, 24);
        getCastInstance(mpInstNullIconItem, 9);
        setInstanceVisible(mpInstNullItems, false);
        setInstanceVisible(mpInstNullIconItem, false);
        getCastObject(mpOBJ_msg_fix_quest_f_base01, 2, 31);
        getCastObject(mpOBJ_msg_fix_quest_f_base03, 2, 73);
        mIconItemOfsX = getVariableInitParamS32FromId(3);
        setupReward();
        if (mQueueAnnounceData.mState == STATE_PARTY_REWARD) {
            sQuestManagerExt::getInstance()->notifyPartyReward();
        }
        setNextFunc(&uGUIQueueAnnounceQuest::updateInit);
    }
}

void uGUIQueueAnnounceQuest::setQueueAnnoucneData(sGUIExt::stQueueAnnounce* pData) {
    if (pData == nullptr) {
        return;
    }
    mQueueAnnounceData.mEnable = pData->mEnable;
    mQueueAnnounceData.mScheduleId = pData->mScheduleId;
    mQueueAnnounceData.mType = pData->mType;
    mQueueAnnounceData.mState = pData->mState;
    mQueueAnnounceData.mName = pData->mName;
    mQueueAnnounceData.mInfo = pData->mInfo;
    mQueueAnnounceData.mNumber = pData->mNumber;
    memcpy(mQueueAnnounceData.mRewardItem, pData->mRewardItem, sizeof(mQueueAnnounceData.mRewardItem));
    mQueueAnnounceData.mRandRewardNum = pData->mRandRewardNum;
    mQueueAnnounceData.mChargeRewardNum = pData->mChargeRewardNum;
    mQueueAnnounceData.mDeliverItemId = pData->mDeliverItemId;
    mQueueAnnounceData.mDeliverItemNum = pData->mDeliverItemNum;
    setScheduleId(mQueueAnnounceData.mScheduleId);
}

void uGUIQueueAnnounceQuest::updateInit() {
    if (static_cast<int>(mState) > -1) {
        if (static_cast<unsigned int>(mState) <= 22) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, tblSEIdQuestState[mState]);
        }
    }
    setFlowAndInit(4u, false);
    setSequenceId(mpINST_msg_fix_quest, 2u, true);
    if (mpInstNullItems != nullptr) {
        if (mItemNum == 0) {
            mpInstNullItems->setVisible(false);
            mpInstNullItems->setExecuteTree(false);
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuest::updateIn);
    updateDisp();
}

void uGUIQueueAnnounceQuest::updateIn() {
    if (isEndFlowAnimation(false)) {
        setFlowAndInit(3u, false);
        if (mpInstNullItems != nullptr) {
            if (mItemNum == 0) {
                mpInstNullItems->setVisible(false);
                mpInstNullItems->setExecuteTree(false);
            }
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuest::updateWait);
    }
    updateDisp();
}

void uGUIQueueAnnounceQuest::updateWait() {
    mFadeCount = mFadeCount + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
    if (mFadeCount >= mFadeCountChk) {
        setFlowAndInit(5u, false);
        setSequenceId(mpINST_msg_fix_quest, 3u, true);
        if (mpInstNullItems != nullptr) {
            if (mItemNum == 0) {
                mpInstNullItems->setVisible(false);
                mpInstNullItems->setExecuteTree(false);
            }
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuest::updateOut);
    }
    updateDisp();
}

void uGUIQueueAnnounceQuest::updateOut() {
    mIsFadeOut = true;
    if (isEndFlowAnimation(true)) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuest::updateExit);
    }
    updateDisp();
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::updateDisp() {
    DDON_STUB("uGUIQueueAnnounceQuest::updateDisp")
    /* stub */
}

void uGUIQueueAnnounceQuest::evEnd() {
    this->uGUI::evEnd();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuest::updateExit);
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::setupReward() {
    DDON_STUB("uGUIQueueAnnounceQuest::setupReward")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::setupItem(u32 uItemNo, bool bIsClose, bool bIsCharges) {
    DDON_STUB("uGUIQueueAnnounceQuest::setupItem")
    /* stub */
}

MtObject* uGUIQueueAnnounceQuest::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnounceQuest;
}

const MtDTI& uGUIQueueAnnounceQuestAllClear::getDTI() const {
    return uGUIQueueAnnounceQuestAllClear::DTI;
}

void* uGUIQueueAnnounceQuestAllClear::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnounceQuestAllClear::getAllocator()->memAlloc(sz, align, uGUIQueueAnnounceQuestAllClear::DTI.getID());
}

uGUIQueueAnnounceQuestAllClear::uGUIQueueAnnounceQuestAllClear() {
    mpINST_Null_questanounce = nullptr;
    mpINST_msg_fix_quest = nullptr;
    memset(mpOBJ_msg_quest_m_questname, 0, sizeof(mpOBJ_msg_quest_m_questname));
    mpOBJ_msg_fix_quest_f_local00 = nullptr;
    mpOBJ_msg_fix_quest_f_local01 = nullptr;
    mpOBJ_msg_fix_quest_ColorAdjust_font = nullptr;
    mpOBJ_msg_fix_quest_Null_ef = nullptr;
    mpOBJ_msg_fix_quest_Null_crest = nullptr;
    mpOBJ_msg_fix_quest_Null_reward = nullptr;
    mpOBJ_msg_fix_quest_f_bg02 = nullptr;
    mpOBJ_msg_fix_quest_f_bg04 = nullptr;
    mpOBJ_msg_fix_quest_f_base01 = nullptr;
    mpOBJ_msg_fix_quest_f_base03 = nullptr;
    claerAnsetQueueAnnoucneData();
    setArcTag(rArchiveListArray::convTagId("uGUIQueueAnnounceQuest"), 0u, false);
}

bool uGUIQueueAnnounceQuestAllClear::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUESTLOG_GUI"), 129u, 1473740270l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQueueAnnounceQuestAllClear::setup() {
    // Approximate from the ELF
    this->uGUIBase::setup();
    if (mIsEndLoadResource) {
        mType = TYPE_BOARD;
        mState = STATE_ALL_CLEAR;
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(6u), true);
        setPlay(true);
        play(0.0f);
        mpINST_Null_questanounce = static_cast<cGUIInstNull*>(getInstance(4u, false));
        mpINST_msg_fix_quest = static_cast<cGUIInstAnimation*>(getInstance(2u, false));
        mpOBJ_msg_quest_m_questname[0] = static_cast<cGUIObjMessage*>(getObjectFromId(2u, 2u));
        mpOBJ_msg_quest_m_questname[1] = static_cast<cGUIObjMessage*>(getObjectFromId(2u, 83u));
        mpOBJ_msg_quest_m_questname[2] = static_cast<cGUIObjMessage*>(getObjectFromId(2u, 84u));
        mpOBJ_msg_quest_m_questname[3] = static_cast<cGUIObjMessage*>(getObjectFromId(2u, 85u));
        unsigned int i0_10 = 0;
        unsigned int i0_11 = 0;
        unsigned int v1_9;
        unsigned int v4_3;
        for (;;) {
            if (!mQueueAnnounceData[i0_11].mEnable) {
                v1_9 = i0_10;
            } else {
                setObjectMessage(static_cast<cGUIObject*>(mpOBJ_msg_quest_m_questname[i0_10]), mQueueAnnounceData[i0_11].mName.ptr(), 0u, false);
                mQueueAnnounceData[i0_11].mEnable = false;
                if ((i0_10 + 1u) > 3u) {
                    break;
                } else {
                    v1_9 = i0_10 + 1u;
                }
            }
            if ((i0_11 + 1u) <= 15u) {
                i0_10 = v1_9;
                i0_11 += 1u;
            } else {
                if (v1_9 > 3u) {
                    break;
                } else {
                    v4_3 = v1_9;
                    for (;;) {
                        setObjectMessage(static_cast<cGUIObject*>(mpOBJ_msg_quest_m_questname[v4_3]), "", 0u, false);
                        if ((v4_3 + 1u) != 4) {
                            v4_3 = v4_3 + 1u;
                        } else {
                            goto loop_c165e0_end;
                        }
                    }
                }
                break;
            }
        }
        loop_c165e0_end:;
        mpOBJ_msg_fix_quest_f_local00 = static_cast<cGUIObjTexture*>(getObjectFromId(2u, 67u));
        mpOBJ_msg_fix_quest_f_local01 = static_cast<cGUIObjTexture*>(getObjectFromId(2u, 18u));
        mpOBJ_msg_fix_quest_ColorAdjust_font = static_cast<cGUIObjColorAdjust*>(getObjectFromId(2u, 17u));
        mpOBJ_msg_fix_quest_Null_ef = static_cast<cGUIObjNull*>(getObjectFromId(2u, 64u));
        mpOBJ_msg_fix_quest_Null_crest = static_cast<cGUIObjNull*>(getObjectFromId(2u, 57u));
        mpOBJ_msg_fix_quest_f_bg02 = static_cast<cGUIObjTexture*>(getObjectFromId(2u, 49u));
        mpOBJ_msg_fix_quest_f_bg04 = static_cast<cGUIObjTexture*>(getObjectFromId(2u, 53u));
        mpOBJ_msg_fix_quest_Null_reward = static_cast<cGUIObjNull*>(getObjectFromId(2u, 69u));
        setInstanceVisible(getInstance(24u, false), false);
        setInstanceVisible(getInstance(9u, false), false);
        mpOBJ_msg_fix_quest_f_base01 = static_cast<cGUIObjTexture*>(getObjectFromId(2u, 31u));
        mpOBJ_msg_fix_quest_f_base03 = static_cast<cGUIObjTexture*>(getObjectFromId(2u, 73u));
        mFadeCountChk = 1.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateInit);
    }
}

void uGUIQueueAnnounceQuestAllClear::setQueueAnnoucneData(sGUIExt::stQueueAnnounce* pData) {
    for (u32 i = 0; i < 16; i++) {
        if (!mQueueAnnounceData[i].mEnable) {
            mQueueAnnounceData[i].mEnable = true;
            mQueueAnnounceData[i].mScheduleId = pData->mScheduleId;
            mQueueAnnounceData[i].mType = pData->mType;
            mQueueAnnounceData[i].mState = pData->mState;
            mQueueAnnounceData[i].mName = pData->mName;
            mQueueAnnounceData[i].mInfo = pData->mInfo;
            mQueueAnnounceData[i].mNumber = pData->mNumber;
            memcpy(mQueueAnnounceData[i].mRewardItem, pData->mRewardItem, sizeof(mQueueAnnounceData[i].mRewardItem));
            mQueueAnnounceData[i].mRandRewardNum = pData->mRandRewardNum;
            mQueueAnnounceData[i].mChargeRewardNum = pData->mChargeRewardNum;
            mQueueAnnounceData[i].mDeliverItemId = pData->mDeliverItemId;
            mQueueAnnounceData[i].mDeliverItemNum = pData->mDeliverItemNum;
            break;
        }
    }
}

void uGUIQueueAnnounceQuestAllClear::updateInit() {
    if (static_cast<int>(mState) > -1) {
        if (static_cast<unsigned int>(mState) <= 22) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, tblSEIdQuestState[mState]);
        }
    }
    setFlowAndInit(4u, false);
    setSequenceId(mpINST_msg_fix_quest, 2u, true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateIn);
    updateDisp();
}

void uGUIQueueAnnounceQuestAllClear::updateIn() {
    if (isEndFlowAnimation(false)) {
        setFlowAndInit(3u, false);
        mFadeCount = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateWait);
    }
    updateDisp();
}

void uGUIQueueAnnounceQuestAllClear::updateWait() {
    mFadeCount += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->mFps;
    if (mFadeCount >= mFadeCountChk) {
        if (isAnsetQueueAnnoucneData()) {
            mFadeCount = 0.0f;
            setSequenceId(mpINST_msg_fix_quest, 0xf4245, true);
            mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIQueueAnnounceQuestAllClear::updateQuestOut);
        } else {
            setFlowAndInit(5, false);
            setSequenceId(mpINST_msg_fix_quest, 3, true);
            mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIQueueAnnounceQuestAllClear::updateOut);
        }
    }
    updateDisp();
}

void uGUIQueueAnnounceQuestAllClear::updateOut() {
    mIsFadeOut = true;
    if (isEndFlowAnimation(true)) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateExit);
    }
    updateDisp();
}

void uGUIQueueAnnounceQuestAllClear::updateQuestIn() {
    mFadeCount = mFadeCount + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
    if (mFadeCount >= 0.16666667f) {
        mFadeCount = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateWait);
    }
    updateDisp();
}

void uGUIQueueAnnounceQuestAllClear::updateQuestOut() {
    // Approximate from the ELF
    mFadeCount = mFadeCount + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
    if (mFadeCount >= 0.16666667f) {
        unsigned int i0_8 = 0;
        unsigned int i0_9 = 0;
        unsigned int v1_7;
        unsigned int v4_3;
        for (;;) {
            if (!mQueueAnnounceData[i0_8].mEnable) {
                v1_7 = i0_9;
            } else {
                setObjectMessage(static_cast<cGUIObject*>(mpOBJ_msg_quest_m_questname[i0_9]), mQueueAnnounceData[i0_8].mName.ptr(), 0u, false);
                mQueueAnnounceData[i0_8].mEnable = false;
                if ((i0_9 + 1u) > 3u) {
                    break;
                } else {
                    v1_7 = i0_9 + 1u;
                }
            }
            if ((i0_8 + 1u) <= 15u) {
                i0_8 += 1u;
                i0_9 = v1_7;
            } else {
                if (v1_7 > 3u) {
                    break;
                } else {
                    v4_3 = v1_7;
                    for (;;) {
                        setObjectMessage(static_cast<cGUIObject*>(mpOBJ_msg_quest_m_questname[v4_3]), "", 0u, false);
                        if ((v4_3 + 1u) != 4) {
                            v4_3 = v4_3 + 1u;
                        } else {
                            goto loop_c16bb0_end;
                        }
                    }
                }
                break;
            }
        }
        loop_c16bb0_end:;
        mFadeCount = 0.0f;
        setSequenceId(mpINST_msg_fix_quest, 0xF4244u, true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateQuestIn);
    }
    updateDisp();
}

void uGUIQueueAnnounceQuestAllClear::updateDisp() {
    static const bool crest_visible[] = {true, false, true, false, false, true, false, true, true, false, true};
    f32 fix_frame = 0.0f;
    if (mState >= 0 && mState < sizeof(tblFixFQuestState) / sizeof(tblFixFQuestState[0])) {
        fix_frame = 0.0f;
        if (mType < sizeof(tblFixFQuestType) / sizeof(tblFixFQuestType[0])) {
            fix_frame = tblFixFQuestType[mType] + tblFixFQuestState[mState];
        }
        const bool is_crest_visible = crest_visible[mState];
        if (mpOBJ_msg_fix_quest_f_local00 != nullptr) {
            mpOBJ_msg_fix_quest_f_local00->setVisible(is_crest_visible);
        }
        if (mpOBJ_msg_fix_quest_Null_ef != nullptr) {
            mpOBJ_msg_fix_quest_Null_ef->setVisible(is_crest_visible);
        }
        if (mpOBJ_msg_fix_quest_Null_crest != nullptr) {
            mpOBJ_msg_fix_quest_Null_crest->setVisible(is_crest_visible);
        }
        if (mpOBJ_msg_fix_quest_ColorAdjust_font != nullptr) {
            mpOBJ_msg_fix_quest_ColorAdjust_font->setAmbientColor(::elf_tblColorQuestState_25b4160[mState]);
        }
    }
    if (mpOBJ_msg_fix_quest_f_local00 != nullptr) {
        mpOBJ_msg_fix_quest_f_local00->setCurrentFrame(fix_frame, true);
    }
    if (mpOBJ_msg_fix_quest_f_local01 != nullptr) {
        mpOBJ_msg_fix_quest_f_local01->setCurrentFrame(fix_frame, true);
    }
    if (mpOBJ_msg_fix_quest_f_bg02 != nullptr) {
        mpOBJ_msg_fix_quest_f_bg02->setCurrentFrame(fix_frame, true);
    }
    if (mpOBJ_msg_fix_quest_f_bg04 != nullptr) {
        mpOBJ_msg_fix_quest_f_bg04->setCurrentFrame(fix_frame, true);
    }
    if (mpOBJ_msg_fix_quest_Null_reward != nullptr) {
        mpOBJ_msg_fix_quest_Null_reward->setVisible(false);
    }
    if (mpOBJ_msg_fix_quest_f_base01 != nullptr) {
        mpOBJ_msg_fix_quest_f_base01->setVisible(false);
    }
    if (mpOBJ_msg_fix_quest_f_base03 != nullptr) {
        mpOBJ_msg_fix_quest_f_base03->setVisible(true);
    }
}

void uGUIQueueAnnounceQuestAllClear::evEnd() {
    this->uGUI::evEnd();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateExit);
}

void uGUIQueueAnnounceQuestAllClear::claerAnsetQueueAnnoucneData() {
    for (u32 i = 0; i < 16; i++) {
        mQueueAnnounceData[i].clear();
    }
}

MtObject* uGUIQueueAnnounceQuestAllClear::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnounceQuestAllClear;
}

inline uGUIQueueAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounce::MyDTI uGUIQueueAnnounce::DTI("uGUIQueueAnnounce", &::uGUIBase::DTI, 2816ul, 0u, 0u);

inline uGUIQueueAnnounceQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounceQuest::MyDTI uGUIQueueAnnounceQuest::DTI("uGUIQueueAnnounceQuest", &::uGUIQueueAnnounce::DTI, 6736ul, 0u, 0u);

inline uGUIQueueAnnounceCaution::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounceCaution::MyDTI uGUIQueueAnnounceCaution::DTI("uGUIQueueAnnounceCaution", &::uGUIQueueAnnounce::DTI, 2848ul, 0u, 0u);

inline uGUIQueueAnnouncePawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnouncePawn::MyDTI uGUIQueueAnnouncePawn::DTI("uGUIQueueAnnouncePawn", &::uGUIQueueAnnounce::DTI, 2944ul, 0u, 0u);

inline uGUIQueueAnnounceQuestAllClear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounceQuestAllClear::MyDTI uGUIQueueAnnounceQuestAllClear::DTI("uGUIQueueAnnounceQuestAllClear", &::uGUIQueueAnnounce::DTI, 4736ul, 0u, 0u);

