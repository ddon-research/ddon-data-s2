// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGUIQueueAnnounce.h"
#include "../../MT/MtAllocator.h"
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
#include "nQuest.h"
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

__attribute__((noinline)) uGUIQueueAnnounceQuest::~uGUIQueueAnnounceQuest() {
    // Approximate from the ELF
}

__attribute__((noinline)) uGUIQueueAnnounceQuestAllClear::~uGUIQueueAnnounceQuestAllClear() {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::~uGUIQueueAnnounceQuestAllClear")
    /* stub */
}

const MtDTI& uGUIQueueAnnounce::getDTI() const {
    return uGUIQueueAnnounce::DTI;
}

uGUIQueueAnnounce::uGUIQueueAnnounce() : uGUIBase(0u, false) {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIQueueAnnounce::move() {
    DDON_STUB("uGUIQueueAnnounce::move")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounce::draw(cDraw* pDraw) {
    DDON_STUB("uGUIQueueAnnounce::draw")
    /* stub */
}

void uGUIQueueAnnounce::updateExit() {
    end();
}

inline uGUIQueueAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounce::MyDTI uGUIQueueAnnounce::DTI("uGUIQueueAnnounce", &::uGUIBase::DTI, 2816ul, 0u, 0u);

MtObject* uGUIQueueAnnounce::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIQueueAnnounce;
}

const MtDTI& uGUIQueueAnnounceCaution::getDTI() const {
    return uGUIQueueAnnounceCaution::DTI;
}

void* uGUIQueueAnnounceCaution::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnounceCaution::getAllocator()->memAlloc(sz, align, uGUIQueueAnnounceCaution::DTI.getID());
}

uGUIQueueAnnounceCaution::uGUIQueueAnnounceCaution() {
    // Approximate from the ELF
    mFadeCount = 0.0f;
    mFadeCountChk = 2.0f;
    mpOBJ_msg_announce_m_announce = nullptr;
    mpINST_anim = nullptr;
    mpINST_Null_all = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIQueueAnnounceCaution"), 0u, false);
}

uGUIQueueAnnounceCaution::~uGUIQueueAnnounceCaution() {
    // Approximate from the ELF
}

bool uGUIQueueAnnounceCaution::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ANNOUNCE_EX_GUI"), 129u, 1471250667l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQueueAnnounceCaution::setup() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIQueueAnnounceCaution::updateInit() {
    DDON_STUB("uGUIQueueAnnounceCaution::updateInit")
    /* stub */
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

__attribute__((weak)) void uGUIQueueAnnounceCaution::updateOut() {
    DDON_STUB("uGUIQueueAnnounceCaution::updateOut")
    /* stub */
}

inline uGUIQueueAnnounceCaution::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounceCaution::MyDTI uGUIQueueAnnounceCaution::DTI("uGUIQueueAnnounceCaution", &::uGUIQueueAnnounce::DTI, 2848ul, 0u, 0u);

MtObject* uGUIQueueAnnounceCaution::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIQueueAnnounceCaution;
}

const MtDTI& uGUIQueueAnnouncePawn::getDTI() const {
    return uGUIQueueAnnouncePawn::DTI;
}

void* uGUIQueueAnnouncePawn::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnouncePawn::getAllocator()->memAlloc(sz, align, uGUIQueueAnnouncePawn::DTI.getID());
}

uGUIQueueAnnouncePawn::uGUIQueueAnnouncePawn() {
    // Approximate from the ELF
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
    // Approximate from the ELF
}

bool uGUIQueueAnnouncePawn::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ANOUNCE_PAWN_GUI"), 129u, 1419490000l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIQueueAnnouncePawn::setup() {
    DDON_STUB("uGUIQueueAnnouncePawn::setup")
    /* stub */
}

void uGUIQueueAnnouncePawn::moveAfter() {
    this->uGUIBase::moveAfter();
    if (!mIsEndLoadResource) {
        return;
    }
    setFixFrame();
}

__attribute__((weak)) void uGUIQueueAnnouncePawn::updateInit() {
    DDON_STUB("uGUIQueueAnnouncePawn::updateInit")
    /* stub */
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

__attribute__((weak)) void uGUIQueueAnnouncePawn::updateOut() {
    DDON_STUB("uGUIQueueAnnouncePawn::updateOut")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnouncePawn::setFixFrame() {
    DDON_STUB("uGUIQueueAnnouncePawn::setFixFrame")
    /* stub */
}

inline uGUIQueueAnnouncePawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnouncePawn::MyDTI uGUIQueueAnnouncePawn::DTI("uGUIQueueAnnouncePawn", &::uGUIQueueAnnounce::DTI, 2944ul, 0u, 0u);

MtObject* uGUIQueueAnnouncePawn::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIQueueAnnouncePawn;
}

const MtDTI& uGUIQueueAnnounceQuest::getDTI() const {
    return uGUIQueueAnnounceQuest::DTI;
}

void* uGUIQueueAnnounceQuest::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnounceQuest::getAllocator()->memAlloc(sz, align, uGUIQueueAnnounceQuest::DTI.getID());
}

bool uGUIQueueAnnounceQuest::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUESTLOG_GUI"), 129u, 1473740270l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::setup() {
    DDON_STUB("uGUIQueueAnnounceQuest::setup")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::setQueueAnnoucneData(sGUIExt::stQueueAnnounce* pData) {
    DDON_STUB("uGUIQueueAnnounceQuest::setQueueAnnoucneData")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::updateInit() {
    DDON_STUB("uGUIQueueAnnounceQuest::updateInit")
    /* stub */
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

__attribute__((weak)) void uGUIQueueAnnounceQuest::updateOut() {
    DDON_STUB("uGUIQueueAnnounceQuest::updateOut")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::updateDisp() {
    DDON_STUB("uGUIQueueAnnounceQuest::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::evEnd() {
    DDON_STUB("uGUIQueueAnnounceQuest::evEnd")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::setupReward() {
    DDON_STUB("uGUIQueueAnnounceQuest::setupReward")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuest::setupItem(u32 uItemNo, bool bIsClose, bool bIsCharges) {
    DDON_STUB("uGUIQueueAnnounceQuest::setupItem")
    /* stub */
}

inline uGUIQueueAnnounceQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounceQuest::MyDTI uGUIQueueAnnounceQuest::DTI("uGUIQueueAnnounceQuest", &::uGUIQueueAnnounce::DTI, 6736ul, 0u, 0u);

MtObject* uGUIQueueAnnounceQuest::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnounceQuest;
}

const MtDTI& uGUIQueueAnnounceQuestAllClear::getDTI() const {
    return uGUIQueueAnnounceQuestAllClear::DTI;
}

void* uGUIQueueAnnounceQuestAllClear::operator new(size_t sz, u32 align) {
    return uGUIQueueAnnounceQuestAllClear::getAllocator()->memAlloc(sz, align, uGUIQueueAnnounceQuestAllClear::DTI.getID());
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

__attribute__((weak)) void uGUIQueueAnnounceQuestAllClear::setQueueAnnoucneData(sGUIExt::stQueueAnnounce* pData) {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::setQueueAnnoucneData")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuestAllClear::updateInit() {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::updateInit")
    /* stub */
}

void uGUIQueueAnnounceQuestAllClear::updateIn() {
    if (isEndFlowAnimation(false)) {
        setFlowAndInit(3u, false);
        mFadeCount = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQueueAnnounceQuestAllClear::updateWait);
    }
    updateDisp();
}

__attribute__((weak)) void uGUIQueueAnnounceQuestAllClear::updateWait() {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuestAllClear::updateOut() {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::updateOut")
    /* stub */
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

__attribute__((weak)) void uGUIQueueAnnounceQuestAllClear::updateDisp() {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuestAllClear::evEnd() {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::evEnd")
    /* stub */
}

__attribute__((weak)) void uGUIQueueAnnounceQuestAllClear::claerAnsetQueueAnnoucneData() {
    DDON_STUB("uGUIQueueAnnounceQuestAllClear::claerAnsetQueueAnnoucneData")
    /* stub */
}

inline uGUIQueueAnnounceQuestAllClear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQueueAnnounceQuestAllClear::MyDTI uGUIQueueAnnounceQuestAllClear::DTI("uGUIQueueAnnounceQuestAllClear", &::uGUIQueueAnnounce::DTI, 4736ul, 0u, 0u);

MtObject* uGUIQueueAnnounceQuestAllClear::MyDTI::newInstance() const {
    return new (16u) uGUIQueueAnnounceQuestAllClear;
}

