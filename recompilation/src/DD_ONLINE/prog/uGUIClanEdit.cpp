// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIClanEdit.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "uGUIBase.h"
#include "uGUIKeyConfig.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const uGUIClanEditCommon::POS_V ClanCreatePosVs[6] = {
    static_cast<const uGUIClanEditCommon::POS_V>(0),
    static_cast<const uGUIClanEditCommon::POS_V>(1),
    static_cast<const uGUIClanEditCommon::POS_V>(2),
    static_cast<const uGUIClanEditCommon::POS_V>(3),
    static_cast<const uGUIClanEditCommon::POS_V>(4),
    static_cast<const uGUIClanEditCommon::POS_V>(6),
};

static const uGUIClanEditCommon::POS_TOP ClanCreatePosTops[3] = {
    static_cast<const uGUIClanEditCommon::POS_TOP>(0),
    static_cast<const uGUIClanEditCommon::POS_TOP>(1),
    static_cast<const uGUIClanEditCommon::POS_TOP>(2),
};

static const uGUIClanEditCommon::POS_V ClanEditPosVs[7] = {
    static_cast<const uGUIClanEditCommon::POS_V>(0),
    static_cast<const uGUIClanEditCommon::POS_V>(1),
    static_cast<const uGUIClanEditCommon::POS_V>(2),
    static_cast<const uGUIClanEditCommon::POS_V>(3),
    static_cast<const uGUIClanEditCommon::POS_V>(4),
    static_cast<const uGUIClanEditCommon::POS_V>(5),
    static_cast<const uGUIClanEditCommon::POS_V>(6),
};

static const uGUIClanEditCommon::POS_TOP ClanEditPosTops[2] = {
    static_cast<const uGUIClanEditCommon::POS_TOP>(0),
    static_cast<const uGUIClanEditCommon::POS_TOP>(2),
};

const MtDTI& uGUIClanCreate::getDTI() const {
    return uGUIClanCreate::DTI;
}

void uGUIClanCreate::initFlow() {
    setFlowAndInit(3u, false);
}

void uGUIClanCreate::setupEditButtons() {
    mEditButtons.elems[0].setup(static_cast<uGUIBase*>(this), 97u);
    mEditButtons.elems[1].setup(static_cast<uGUIBase*>(this), 101u);
    mEditButtons.elems[2].setup(static_cast<uGUIBase*>(this), 100u);
    mEditButtons.elems[3].setup(static_cast<uGUIBase*>(this), 99u);
    mEditButtons.elems[4].setup(static_cast<uGUIBase*>(this), 98u);
}

void uGUIClanCreate::setupTextBoxs() {
    setupTextBox(TEXTBOX_COMMENT);
}

uGUIClanEditCommon::POS_V uGUIClanCreate::getPosV() const {
    uGUIClanEditCommon::POS_V pos_v = POS_V_NUM;
    const s32 index_pos_v = mControlMgr.getCurrentPos(CONTROL_POS_V);
    if (index_pos_v >= 0 && index_pos_v < sizeof(ClanCreatePosVs) / sizeof(ClanCreatePosVs[0])) {
        pos_v = ClanCreatePosVs[index_pos_v];
    }
    return pos_v;
}

s32 uGUIClanCreate::getIndexPosV(uGUIClanEditCommon::POS_V posV) const {
    s32 index_pos_v = -1;
    for (u32 i = 0; i < 6; i++) {
        if (ClanCreatePosVs[i] == posV) {
            index_pos_v = i;
            break;
        }
    }
    return index_pos_v;
}

s32 uGUIClanCreate::getItemNumPosV() const {
    return 6;
}

uGUIClanEditCommon::POS_TOP uGUIClanCreate::getPosTop() const {
    uGUIClanEditCommon::POS_TOP pos_top = POS_TOP_NUM;
    const s32 index_pos_top = mControlMgr.getCurrentPos(CONTROL_POS_TOP);
    if (index_pos_top >= 0 && index_pos_top < sizeof(ClanCreatePosTops) / sizeof(ClanCreatePosTops[0])) {
        pos_top = ClanCreatePosTops[index_pos_top];
    }
    return pos_top;
}

s32 uGUIClanCreate::getIntexPosTop(uGUIClanEditCommon::POS_TOP posTop) const {
    s32 index_pos_top = -1;
    for (u32 i = 0; i < 3; i++) {
        if (ClanCreatePosTops[i] == posTop) {
            index_pos_top = i;
            break;
        }
    }
    return index_pos_top;
}

s32 uGUIClanCreate::getItemNumPosTop() const {
    return 3;
}

uGUIClanEditCommon::POS_V uGUIClanCreate::getTextBoxPosV(s32 textBoxIndexPosV) const {
    return POS_V_COMMENT;
}

uGUIClanEditCommon::TEXTBOX_ID uGUIClanCreate::getTextBoxIdPosV(s32 textBoxIndexPosV) const {
    return TEXTBOX_COMMENT;
}

s32 uGUIClanCreate::getTextBoxNumPosV() const {
    return 1;
}

uGUIClanEditCommon::POS_TOP uGUIClanCreate::getEditButtonPosTop(s32 editButtonIndexPosTop) const {
    // workaround
    extern const s32 elf_ClanCreateEditButtonParams[2][2] __asm__("_ZL26ClanCreateEditButtonParams") __attribute__((visibility("hidden")));
    uGUIClanEditCommon::POS_TOP pos_top = uGUIClanEditCommon::POS_TOP_NUM;
    if (0 <= editButtonIndexPosTop && editButtonIndexPosTop < 2) {
        pos_top = static_cast<uGUIClanEditCommon::POS_TOP>(elf_ClanCreateEditButtonParams[editButtonIndexPosTop][0]);
    }
    return pos_top;
}

uGUIClanEditCommon::EDITBUTTON_ID uGUIClanCreate::getEditButtonIdPosTop(s32 editButtonIndexPosTop) const {
    // workaround
    extern const s32 elf_ClanCreateEditButtonParams[2][2] __asm__("_ZL26ClanCreateEditButtonParams") __attribute__((visibility("hidden")));
    uGUIClanEditCommon::EDITBUTTON_ID editbutton_id = uGUIClanEditCommon::EDITBUTTON_NUM;
    if (0 <= editButtonIndexPosTop && editButtonIndexPosTop < 2) {
        editbutton_id = static_cast<uGUIClanEditCommon::EDITBUTTON_ID>(elf_ClanCreateEditButtonParams[editButtonIndexPosTop][1]);
    }
    return editbutton_id;
}

s32 uGUIClanCreate::getEditButtonNumPosTop() const {
    return 2;
}

__attribute__((weak)) MtObject* uGUIClanCreate::MyDTI::newInstance() const {
    DDON_STUB("uGUIClanCreate::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIClanEdit::getDTI() const {
    return uGUIClanEdit::DTI;
}

void uGUIClanEdit::initFlow() {
    setFlowAndInit(7u, false);
}

void uGUIClanEdit::setupEditButtons() {
    mEditButtons.elems[1].setup(static_cast<uGUIBase*>(this), 101u);
    mEditButtons.elems[2].setup(static_cast<uGUIBase*>(this), 100u);
    mEditButtons.elems[3].setup(static_cast<uGUIBase*>(this), 99u);
    mEditButtons.elems[4].setup(static_cast<uGUIBase*>(this), 98u);
}

void uGUIClanEdit::setupTextBoxs() {
    setupTextBox(TEXTBOX_COMMENT);
    setupTextBox(TEXTBOX_MESSAGE);
}

uGUIClanEditCommon::POS_V uGUIClanEdit::getPosV() const {
    uGUIClanEditCommon::POS_V pos_v = POS_V_NUM;
    const s32 index_pos_v = mControlMgr.getCurrentPos(CONTROL_POS_V);
    if (index_pos_v >= 0 && index_pos_v < sizeof(ClanEditPosVs) / sizeof(ClanEditPosVs[0])) {
        pos_v = ClanEditPosVs[index_pos_v];
    }
    return pos_v;
}

s32 uGUIClanEdit::getIndexPosV(uGUIClanEditCommon::POS_V posV) const {
    s32 index_pos_v = -1;
    for (u32 i = 0; i < 7; i++) {
        if (ClanEditPosVs[i] == posV) {
            index_pos_v = i;
            break;
        }
    }
    return index_pos_v;
}

s32 uGUIClanEdit::getItemNumPosV() const {
    return 7;
}

uGUIClanEditCommon::POS_TOP uGUIClanEdit::getPosTop() const {
    uGUIClanEditCommon::POS_TOP pos_top = POS_TOP_NUM;
    const s32 index_pos_top = mControlMgr.getCurrentPos(CONTROL_POS_TOP);
    if (index_pos_top >= 0 && index_pos_top < sizeof(ClanEditPosTops) / sizeof(ClanEditPosTops[0])) {
        pos_top = ClanEditPosTops[index_pos_top];
    }
    return pos_top;
}

s32 uGUIClanEdit::getIntexPosTop(uGUIClanEditCommon::POS_TOP posTop) const {
    s32 index_pos_top = -1;
    for (u32 i = 0; i < 2; i++) {
        if (ClanEditPosTops[i] == posTop) {
            index_pos_top = i;
            break;
        }
    }
    return index_pos_top;
}

s32 uGUIClanEdit::getItemNumPosTop() const {
    return 2;
}

uGUIClanEditCommon::POS_V uGUIClanEdit::getTextBoxPosV(s32 textBoxIndexPosV) const {
    // workaround
    extern const s32 elf_ClanEditTextBoxParams[2][2] __asm__("_ZL21ClanEditTextBoxParams") __attribute__((visibility("hidden")));
    uGUIClanEditCommon::POS_V pos_v = uGUIClanEditCommon::POS_V_NUM;
    if (0 <= textBoxIndexPosV && textBoxIndexPosV < 2) {
        pos_v = static_cast<uGUIClanEditCommon::POS_V>(elf_ClanEditTextBoxParams[textBoxIndexPosV][0]);
    }
    return pos_v;
}

uGUIClanEditCommon::TEXTBOX_ID uGUIClanEdit::getTextBoxIdPosV(s32 textBoxIndexPosV) const {
    // workaround
    extern const s32 elf_ClanEditTextBoxParams[2][2] __asm__("_ZL21ClanEditTextBoxParams") __attribute__((visibility("hidden")));
    uGUIClanEditCommon::TEXTBOX_ID textbox_id = uGUIClanEditCommon::TEXTBOX_NUM;
    if (0 <= textBoxIndexPosV && textBoxIndexPosV < 2) {
        textbox_id = static_cast<uGUIClanEditCommon::TEXTBOX_ID>(elf_ClanEditTextBoxParams[textBoxIndexPosV][1]);
    }
    return textbox_id;
}

s32 uGUIClanEdit::getTextBoxNumPosV() const {
    return 2;
}

uGUIClanEditCommon::POS_TOP uGUIClanEdit::getEditButtonPosTop(s32 editButtonIndexPosTop) const {
    return POS_TOP_NICKNAME;
}

uGUIClanEditCommon::EDITBUTTON_ID uGUIClanEdit::getEditButtonIdPosTop(s32 editButtonIndexPosTop) const {
    return EDITBUTTON_NICKNAME;
}

s32 uGUIClanEdit::getEditButtonNumPosTop() const {
    return 1;
}

__attribute__((weak)) MtObject* uGUIClanEdit::MyDTI::newInstance() const {
    DDON_STUB("uGUIClanEdit::MyDTI::newInstance")
    return nullptr;
}

uGUIClanEditCommon::~uGUIClanEditCommon() {
}

uGUIClanEditInputNameBase::~uGUIClanEditInputNameBase() {
}

const MtDTI& uGUIClanEditBase::getDTI() const {
    return uGUIClanEditBase::DTI;
}

uGUIClanEditBase::~uGUIClanEditBase() {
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

bool uGUIClanEditBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CLAN_EDIT_GUI"), 129u, 1434959476l))) == nullptr)) {
        return false;
    }
    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_CLAN_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CLAN_EDIT_GMD", 0u);
}

void uGUIClanEditBase::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    initFlow();
    mData.mpINST_window00 = static_cast<cGUIInstAnimation*>(getInstance(2u, false));
    mData.mpINST_window_frame00 = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    mData.mpINST_Null = static_cast<cGUIInstNull*>(getInstance(6u, false));
    mData.mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(7u, false));
    mData.mpINST_emblemback = static_cast<cGUIInstAnimation*>(getInstance(9u, false));
    mData.mpINST_msg_edit00 = static_cast<cGUIInstAnimation*>(getInstance(10u, false));
    mData.mpINST_msg_textbox01 = static_cast<cGUIInstAnimation*>(getInstance(11u, false));
    mData.mpINST_msg_textbox00 = static_cast<cGUIInstAnimation*>(getInstance(12u, false));
    mData.mpINST_fix_check = static_cast<cGUIInstAnimation*>(getInstance(56u, false));
    mData.mpINST_msg_edit01 = static_cast<cGUIInstAnimation*>(getInstance(15u, false));
    mData.mpINST_msg_edit02 = static_cast<cGUIInstAnimation*>(getInstance(17u, false));
    mData.mpINST_msg_edit03 = static_cast<cGUIInstAnimation*>(getInstance(18u, false));
    mData.mpINST_msg_edit04 = static_cast<cGUIInstAnimation*>(getInstance(20u, false));
    mData.mpINST_msg_textbox02 = static_cast<cGUIInstAnimation*>(getInstance(22u, false));
    mData.mpINST_Null_emblem = static_cast<cGUIInstNull*>(getInstance(23u, false));
    mData.mpINST_checkbox = static_cast<cGUIInstAnimation*>(getInstance(84u, false));
    mData.mpINST_Null_checkbox = static_cast<cGUIInstNull*>(getInstance(83u, false));
    mData.mpINST_msg_check = static_cast<cGUIInstAnimation*>(getInstance(85u, false));
    mData.mpINST_msg_clanname = static_cast<cGUIInstAnimation*>(getInstance(34u, false));
    mData.mpINST_msg_edit05 = static_cast<cGUIInstAnimation*>(getInstance(35u, false));
    mData.mpINST_msg_textbox03 = static_cast<cGUIInstAnimation*>(getInstance(36u, false));
    mData.mpINST_msg_btn04 = static_cast<cGUIInstAnimation*>(getInstance(37u, false));
    mData.mpINST_msg_btn05 = static_cast<cGUIInstAnimation*>(getInstance(38u, false));
    mData.mpINST_msg_pop = static_cast<cGUIInstAnimation*>(getInstance(40u, false));
    cGUIInstAnimation* t0 = mData.mpINST_msg_edit00;
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 0u);
    cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(t0), 3u);
    mData.mpOBJ_msg_edit00_m_section00 = static_cast<cGUIObjMessage*>(t2);
    setObjectMessage(t2, t1, 0u, false);
    cGUIInstAnimation* t3 = mData.mpINST_msg_edit00;
    MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u);
    cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(t3), 5u);
    mData.mpOBJ_msg_edit00_m_section01 = static_cast<cGUIObjMessage*>(t5);
    setObjectMessage(t5, t4, 0u, false);
    cGUIInstAnimation* t6 = mData.mpINST_msg_edit01;
    MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u);
    cGUIObject* t8 = getObjectFromId(static_cast<cGUIInstance*>(t6), 3u);
    mData.mpOBJ_msg_edit01_m_section00 = static_cast<cGUIObjMessage*>(t8);
    setObjectMessage(t8, t7, 0u, false);
    cGUIInstAnimation* t9 = mData.mpINST_msg_edit02;
    MT_CTSTR t10 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u);
    cGUIObject* t11 = getObjectFromId(static_cast<cGUIInstance*>(t9), 3u);
    mData.mpOBJ_msg_edit02_m_section00 = static_cast<cGUIObjMessage*>(t11);
    setObjectMessage(t11, t10, 0u, false);
    cGUIInstAnimation* t12 = mData.mpINST_msg_edit03;
    MT_CTSTR t13 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u);
    cGUIObject* t14 = getObjectFromId(static_cast<cGUIInstance*>(t12), 3u);
    mData.mpOBJ_msg_edit03_m_section00 = static_cast<cGUIObjMessage*>(t14);
    setObjectMessage(t14, t13, 0u, false);
    cGUIInstAnimation* t15 = mData.mpINST_msg_edit04;
    MT_CTSTR t16 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 5u);
    cGUIObject* t17 = getObjectFromId(static_cast<cGUIInstance*>(t15), 3u);
    mData.mpOBJ_msg_edit04_m_section00 = static_cast<cGUIObjMessage*>(t17);
    setObjectMessage(t17, t16, 0u, false);
    cGUIInstAnimation* t18 = mData.mpINST_msg_edit05;
    MT_CTSTR t19 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
    cGUIObject* t20 = getObjectFromId(static_cast<cGUIInstance*>(t18), 3u);
    mData.mpOBJ_msg_edit05_m_section00 = static_cast<cGUIObjMessage*>(t20);
    setObjectMessage(t20, t19, 0u, false);
    cGUIObject* t21 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_check), 2u);
    mData.mpOBJ_msg_check_m_keyword = static_cast<cGUIObjMessage*>(t21);
    setObjectMessage(t21, "12", 0u, false);
    cGUIObject* t22 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_clanname), 8u);
    mData.mpOBJ_msg_clanname_m_keywordedit = static_cast<cGUIObjMessage*>(t22);
    setObjectMessage(t22, "14", 0u, false);
    if (mData.mpOBJ_msg_clanname_m_keywordedit != nullptr) {
        mData.mpOBJ_msg_clanname_m_keywordedit->mMsgAttr = mData.mpOBJ_msg_clanname_m_keywordedit->mMsgAttr & 0xFFFFFFF7u;
        cGUIObject* t23 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_clanname), 4u);
        mData.mpOBJ_msg_clanname_m_abbreviate = static_cast<cGUIObjMessage*>(t23);
        setObjectMessage(t23, "14", 0u, false);
        if (mData.mpOBJ_msg_clanname_m_abbreviate != nullptr) {
            mData.mpOBJ_msg_clanname_m_abbreviate->mMsgAttr = mData.mpOBJ_msg_clanname_m_abbreviate->mMsgAttr & 0xFFFFFFF7u;
            cGUIObject* t24 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 3u);
            mData.mpOBJ_msg_pop_m_section00 = static_cast<cGUIObjMessage*>(t24);
            setObjectMessage(t24, "15", 0u, false);
            cGUIObject* t25 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 6u);
            mData.mpOBJ_msg_pop_m_text = static_cast<cGUIObjMessage*>(t25);
            setObjectMessage(t25, "16", 0u, false);
            setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u), 0u, false);
            setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, false);
            setupInstances();
            setupObjects();
            setupRefrenceUIs();
            setupControls();
        } else {
            cGUIObject* t24 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 3u);
            mData.mpOBJ_msg_pop_m_section00 = static_cast<cGUIObjMessage*>(t24);
            setObjectMessage(t24, "15", 0u, false);
            cGUIObject* t25 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 6u);
            mData.mpOBJ_msg_pop_m_text = static_cast<cGUIObjMessage*>(t25);
            setObjectMessage(t25, "16", 0u, false);
            setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u), 0u, false);
            setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, false);
            setupInstances();
            setupObjects();
            setupRefrenceUIs();
            setupControls();
        }
    } else {
        cGUIObject* t23 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_clanname), 4u);
        mData.mpOBJ_msg_clanname_m_abbreviate = static_cast<cGUIObjMessage*>(t23);
        setObjectMessage(t23, "14", 0u, false);
        if (mData.mpOBJ_msg_clanname_m_abbreviate != nullptr) {
            mData.mpOBJ_msg_clanname_m_abbreviate->mMsgAttr = mData.mpOBJ_msg_clanname_m_abbreviate->mMsgAttr & 0xFFFFFFF7u;
            cGUIObject* t24 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 3u);
            mData.mpOBJ_msg_pop_m_section00 = static_cast<cGUIObjMessage*>(t24);
            setObjectMessage(t24, "15", 0u, false);
            cGUIObject* t25 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 6u);
            mData.mpOBJ_msg_pop_m_text = static_cast<cGUIObjMessage*>(t25);
            setObjectMessage(t25, "16", 0u, false);
            setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u), 0u, false);
            setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, false);
            setupInstances();
            setupObjects();
            setupRefrenceUIs();
            setupControls();
        } else {
            cGUIObject* t24 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 3u);
            mData.mpOBJ_msg_pop_m_section00 = static_cast<cGUIObjMessage*>(t24);
            setObjectMessage(t24, "15", 0u, false);
            cGUIObject* t25 = getObjectFromId(static_cast<cGUIInstance*>(mData.mpINST_msg_pop), 6u);
            mData.mpOBJ_msg_pop_m_text = static_cast<cGUIObjMessage*>(t25);
            setObjectMessage(t25, "16", 0u, false);
            setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u), 0u, false);
            setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, false);
            setupInstances();
            setupObjects();
            setupRefrenceUIs();
            setupControls();
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanEditBase::updateInit);
}

void uGUIClanEditBase::kill() {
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

void uGUIClanEditBase::move() {
    this->uGUIBase::move();
}

void uGUIClanEditBase::initFlow() {
}

void uGUIClanEditBase::setupInstances() {
}

void uGUIClanEditBase::setupObjects() {
}

void uGUIClanEditBase::setupRefrenceUIs() {
}

void uGUIClanEditBase::setupButton() {
    struct ButtonParam {
        u32 mInstId;
        u32 mMsgId;
    };
    const ButtonParam button_params[BUTTON_NUM] = {
        { 37, 14 },
        { 38, 15 },
    };
    for (u32 i = 0; i < BUTTON_NUM; i++) {
        const ButtonParam& button_param = button_params[i];
        cGUIInstance* const instance = getInstance(button_param.mInstId, false);
        const MT_CTSTR text = getGMDMsg(button_param.mMsgId, 0);
        mButtons[i].setup(this, instance, text, -1.0f);
    }
}

void uGUIClanEditBase::setupControls() {
    mControlMgr.setup(static_cast<uGUIBase*>(this));
    mControlMgr.mIsChildPosTransfar = false;
}

__attribute__((weak)) void uGUIClanEditBase::setupButtonControl(u32 controlId, u32 parentId, s32 movePos, s32 initPos) {
    DDON_STUB("uGUIClanEditBase::setupButtonControl")
    /* stub */
}

u32 uGUIClanEditBase::evCtrlMove(cControl::Message* msg) {
    return onEvCtrlMove(msg);
}

u32 uGUIClanEditBase::evCtrlDecide(cControl::Message* msg) {
    return onEvCtrlDecide(msg);
}

u32 uGUIClanEditBase::evCtrlCancel(cControl::Message* msg) {
    return onEvCtrlCancel(msg);
}

u32 uGUIClanEditBase::onEvCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIClanEditBase::onEvCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIClanEditBase::onEvCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIClanEditBase::updateInit() {
    onUpdateInit();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanEditBase::updateWait);
}

void uGUIClanEditBase::updateWait() {
    onUpdateWait();
}

void uGUIClanEditBase::onUpdateInit() {
}

void uGUIClanEditBase::onUpdateWait() {
}

MtObject* uGUIClanEditBase::MyDTI::newInstance() const {
    return new (16u) uGUIClanEditBase;
}

const MtDTI& uGUIClanEditCommon::getDTI() const {
    return uGUIClanEditCommon::DTI;
}

uGUIClanEditCommon::uGUIClanEditCommon() : mpINST_Null_checklist00(nullptr), mClanParamDay(0u), mClanEmblemParam() {
}

__attribute__((weak)) s32 uGUIClanEditCommon::getSMenuCursorY() {
    DDON_STUB("uGUIClanEditCommon::getSMenuCursorY")
    return {};
}

void uGUIClanEditCommon::setupInstances() {
    mpActiveBar = mData.mpINST_window_frame00;
    mpINST_Null_checklist00 = static_cast<cGUIInstNull*>(getInstance(26u, false));
}

__attribute__((weak)) void uGUIClanEditCommon::setupRefrenceUIs() {
    DDON_STUB("uGUIClanEditCommon::setupRefrenceUIs")
    /* stub */
}

__attribute__((weak)) void uGUIClanEditCommon::setupCheckList() {
    DDON_STUB("uGUIClanEditCommon::setupCheckList")
    /* stub */
}

__attribute__((weak)) void uGUIClanEditCommon::setupTextBox(uGUIClanEditCommon::TEXTBOX_ID textBoxId) {
    DDON_STUB("uGUIClanEditCommon::setupTextBox")
    /* stub */
}

void uGUIClanEditCommon::setupControls() {
    mControlMgr.setup(static_cast<uGUIBase*>(this));
    mControlMgr.mIsChildPosTransfar = false;
    setupControlPosV();
    setupControlPosTop();
    setupButtonControl(2u, 0u, getIndexPosV(POS_V_BUTTON), 1);
}

__attribute__((weak)) void uGUIClanEditCommon::setupControlPosV() {
    DDON_STUB("uGUIClanEditCommon::setupControlPosV")
    /* stub */
}

__attribute__((weak)) void uGUIClanEditCommon::setupControlPosTop() {
    DDON_STUB("uGUIClanEditCommon::setupControlPosTop")
    /* stub */
}

void uGUIClanEditCommon::moveInput() {
    if (isWindowActive()) {
        if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanEditCommon::updateWait)) {
            if (mCheckList.isVisible()) {
                mCheckList.execute();
                return;
            } else {
                if (getTextBoxNumPosV() > 0) {
                    for (s32 textbox_id = 0;;) {
                        if (mTextBoxs.elems[(static_cast<unsigned int>(textbox_id) <= 1) ? textbox_id : 0].isWakeupKeyboard()) {
                            mTextBoxs.elems[(static_cast<unsigned int>(textbox_id) <= 1) ? textbox_id : 0].execute();
                            return;
                        } else {
                            if ((textbox_id + 1) < getTextBoxNumPosV()) {
                                textbox_id = textbox_id + 1;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    mControlMgr.offAllFocus();
    mControlMgr.setCategoryFocus(0u, true);
    mControlMgr.moveInput();
    mCloseButton.execute();
}

void uGUIClanEditCommon::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 55) {
        if (getInputEvent() != 4) {
            if (getInputEvent() == 5) {
                onCancel();
            }
        } else {
            evDecide();
        }
    } else {
        if (getInputEvent() != 56) {
            if (getInputEvent() == 57) {
                if (getPosV() == POS_V_TIME) {
                    if (mCheckList.mPage == 1) {
                        mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, mClanParamDay, 0u, false);
                    } else {
                        mCheckList.setVisible(false);
                        if (mData.mpINST_window_frame00 != nullptr) {
                            mData.mpINST_window_frame00->setVisible(true);
                        }
                    }
                } else {
                    mCheckList.setVisible(false);
                    if (mData.mpINST_window_frame00 != nullptr) {
                        mData.mpINST_window_frame00->setVisible(true);
                    }
                }
            } else {
                if (getInputEvent() == 67) {
                    evDecide();
                }
            }
        } else {
            evCheckListDecide();
        }
    }
}

u32 uGUIClanEditCommon::onEvCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent((static_cast<unsigned int>(getPosV() - 1) <= 4) ? 67u : 4u);
    return 0;
}

void uGUIClanEditCommon::evDecide() {
    // Approximate from the ELF
    const POS_V pos_v = getPosV();
    if (getTextBoxNumPosV() > 0) {
        for (int i0_3 = 0;;) {
            TEXTBOX_ID t0 = getTextBoxIdPosV(i0_3);
            if (mTextBoxs.elems[(static_cast<unsigned int>(t0) <= 1) ? t0 : TEXTBOX_COMMENT].isWakeupKeyboard()) {
                mTextBoxs.elems[(static_cast<unsigned int>(t0) <= 1) ? t0 : TEXTBOX_COMMENT].closeKeyboard(true);
                if (pos_v == POS_V_BUTTON) {
                    if (mControlMgr.getCurrentPos(2u) == 0) {
                        onDecide();
                    }
                }
                return;
            } else {
                if ((i0_3 + 1) < getTextBoxNumPosV()) {
                    i0_3 += 1;
                } else {
                    break;
                }
            }
        }
    }
    if (pos_v != POS_V_BUTTON) {
        if (static_cast<unsigned int>(pos_v - 4) > 1) {
            if (static_cast<unsigned int>(pos_v - 1) <= 2) {
                mCheckList.setForm(static_cast<cReferenceUICheckListForClan::FORM>(pos_v), sMenu::getInstance()->mMenuEditClan.mpClanParam, 0u, false);
                mCheckList.setVisible(true);
                if (mpINST_Null_checklist00 != nullptr) {
                    mpINST_Null_checklist00->setPositionX(mCheckListPositions.elems[(static_cast<unsigned int>(pos_v - 1) <= 2) ? static_cast<unsigned int>(pos_v - 1) : 0u].x);
                    if (mpINST_Null_checklist00 != nullptr) {
                        mpINST_Null_checklist00->setPositionY(mCheckListPositions.elems[(static_cast<unsigned int>(pos_v - 1) <= 2) ? static_cast<unsigned int>(pos_v - 1) : 0u].y);
                    }
                }
                if (mData.mpINST_window_frame00 != nullptr) {
                    mData.mpINST_window_frame00->setVisible(false);
                }
            }
        } else {
            mTextBoxs.elems[((((pos_v & -2) == 4) ? static_cast<unsigned int>(pos_v - 4) : 2u) <= 1u) ? (((pos_v & -2) == 4) ? static_cast<unsigned int>(pos_v - 4) : 2u) : 0u].wakeupKeyboard();
        }
    } else {
        if (mControlMgr.getCurrentPos(2u) == 0) {
            onDecide();
        }
    }
}

void uGUIClanEditCommon::evCheckListDecide() {
    // Approximate from the ELF
    CDataClanParam* const clan_param = sMenu::getInstance()->mMenuEditClan.mpClanParam;
    if (clan_param == nullptr) {
        mCheckList.setVisible(false);
        if (mData.mpINST_window_frame00 != nullptr) {
            mData.mpINST_window_frame00->setVisible(true);
        }
        return;
    } else {
        POS_V t0 = getPosV();
        if (t0 != POS_V_FEATURE) {
            if (t0 == POS_V_TIME) {
                if (mCheckList.getPage() == 1) {
                    clan_param->m_ClanUserParam.m_unActiveTime = 0;
                    for (unsigned int i0_3 = 0;;) {
                        if (i0_3 >= mCheckList.mCheckBoxNum) {
                            break;
                        } else {
                            if (!mCheckList.isCheck(static_cast<s32>(i0_3))) {
                                i0_3 += 1u;
                            } else {
                                clan_param->m_ClanUserParam.m_unActiveTime = static_cast<unsigned int>(static_cast<unsigned long>(clan_param->m_ClanUserParam.m_unActiveTime) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i0_3 + 1u) & 31)));
                                break;
                            }
                        }
                    }
                    clan_param->m_ClanUserParam.m_unActiveDays = mClanParamDay;
                    mCheckList.setVisible(false);
                    if (mData.mpINST_window_frame00 != nullptr) {
                        mData.mpINST_window_frame00->setVisible(true);
                    }
                    return;
                } else {
                    if (mCheckList.getPage() != 0) {
                        mCheckList.setVisible(false);
                        if (mData.mpINST_window_frame00 != nullptr) {
                            mData.mpINST_window_frame00->setVisible(true);
                        }
                        return;
                    } else {
                        mClanParamDay = 0;
                        unsigned int i2_3 = 0;
                        unsigned int v3_3;
                        for (;;) {
                            if (i2_3 >= mCheckList.mCheckBoxNum) {
                                mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, clan_param, 1u, false);
                                return;
                            } else {
                                if (!mCheckList.isCheck(static_cast<s32>(i2_3))) {
                                    i2_3 += 1u;
                                } else {
                                    v3_3 = i2_3 + 1u;
                                    break;
                                }
                            }
                        }
                        mClanParamDay = static_cast<unsigned int>(static_cast<unsigned long>(mClanParamDay) | (1ul << static_cast<unsigned long>(v3_3 & 31u)));
                        mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, clan_param, 1u, false);
                        return;
                    }
                }
            } else {
                if (t0 != POS_V_MOTTO) {
                    mCheckList.setVisible(false);
                    if (mData.mpINST_window_frame00 != nullptr) {
                        mData.mpINST_window_frame00->setVisible(true);
                    }
                    return;
                } else {
                    clan_param->m_ClanUserParam.m_unMotto = 0;
                    if (mCheckList.mCheckBoxNum == 0) {
                        mCheckList.setVisible(false);
                        if (mData.mpINST_window_frame00 != nullptr) {
                            mData.mpINST_window_frame00->setVisible(true);
                        }
                        return;
                    } else {
                        for (unsigned int i4_3 = 0;;) {
                            if (mCheckList.isCheck(static_cast<s32>(i4_3))) {
                                clan_param->m_ClanUserParam.m_unMotto = static_cast<unsigned int>(static_cast<unsigned long>(clan_param->m_ClanUserParam.m_unMotto) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i4_3 + 1u) & 31)));
                            }
                            if ((i4_3 + 1u) < mCheckList.mCheckBoxNum) {
                                i4_3 += 1u;
                            } else {
                                break;
                            }
                        }
                        mCheckList.setVisible(false);
                        if (mData.mpINST_window_frame00 != nullptr) {
                            mData.mpINST_window_frame00->setVisible(true);
                        }
                        return;
                    }
                }
            }
        } else {
            clan_param->m_ClanUserParam.m_unCharacteristic = 0;
            if (mCheckList.mCheckBoxNum == 0) {
                mCheckList.setVisible(false);
                if (mData.mpINST_window_frame00 != nullptr) {
                    mData.mpINST_window_frame00->setVisible(true);
                }
                return;
            } else {
                for (unsigned int i7_3 = 0;;) {
                    if (mCheckList.isCheck(static_cast<s32>(i7_3))) {
                        clan_param->m_ClanUserParam.m_unCharacteristic = static_cast<unsigned int>(static_cast<unsigned long>(clan_param->m_ClanUserParam.m_unCharacteristic) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i7_3 + 1u) & 31)));
                    }
                    if ((i7_3 + 1u) < mCheckList.mCheckBoxNum) {
                        i7_3 += 1u;
                    } else {
                        break;
                    }
                }
                mCheckList.setVisible(false);
                if (mData.mpINST_window_frame00 != nullptr) {
                    mData.mpINST_window_frame00->setVisible(true);
                }
                return;
            }
        }
    }
}

__attribute__((weak)) void uGUIClanEditCommon::updateFocus() {
    DDON_STUB("uGUIClanEditCommon::updateFocus")
    /* stub */
}

__attribute__((weak)) void uGUIClanEditCommon::updateDisp() {
    DDON_STUB("uGUIClanEditCommon::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIClanEditCommon::onUpdateInit() {
    DDON_STUB("uGUIClanEditCommon::onUpdateInit")
    /* stub */
}

void uGUIClanEditCommon::onUpdateWait() {
    updateFocus();
    if (mRefrenceUIArray.mLength == 0) {
        updateDisp();
        mClanEmblem.updateArcLoader(getDeltaTime());
        return;
    }
    u32 i = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->update();
        i += 1u;
    } while (i < mRefrenceUIArray.mLength);
    updateDisp();
    mClanEmblem.updateArcLoader(getDeltaTime());
}

void uGUIClanEditCommon::onDecide() {
    applyTextboxMessage();
}

void uGUIClanEditCommon::onCancel() {
    applyTextboxMessage();
}

__attribute__((weak)) void uGUIClanEditCommon::applyTextboxMessage() {
    DDON_STUB("uGUIClanEditCommon::applyTextboxMessage")
    /* stub */
}

MtObject* uGUIClanEditCommon::MyDTI::newInstance() const {
    return nullptr;
}

uGUIClanCreate::~uGUIClanCreate() {
}

uGUIClanEdit::~uGUIClanEdit() {
}

const MtDTI& uGUIClanEditInputName::getDTI() const {
    return uGUIClanEditInputName::DTI;
}

s32 uGUIClanEditInputName::getSMenuCursorY() {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    if (pos_v == 1) {
        const s32 button_id = mControlMgr.getCurrentPos(1u);
        if (button_id == 1) {
            return (sMenu::mpInstance)->mMenuSetClanName.cMenuBase::getIndexFromMenuId(2);
        } else {
            if (button_id == 0) {
                return (sMenu::mpInstance)->mMenuSetClanName.cMenuBase::getIndexFromMenuId(1);
            } else {
                return (sMenu::mpInstance)->mMenuSetClanName.cMenuBase::getIndexFromMenuId(0);
            }
        }
    } else {
        return (sMenu::mpInstance)->mMenuSetClanName.cMenuBase::getIndexFromMenuId(0);
    }
}

void uGUIClanEditInputName::setupInstances() {
    cGUIInstance* t0 = getInstance(11u, false);
    if (t0 == nullptr) {
        return;
    }
    t0->setVisible(false);
}

void uGUIClanEditInputName::setupObjects() {
    setObjectMessageFromId(40u, 6u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 16u), 0u, false);
    setObjectMessageFromId(106u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 17u), 0u, false);
}

void uGUIClanEditInputName::setupTextBox() {
    MtFloat2 textbox_size(static_cast<f32>(getVariableInitParamS32FromId(6)), static_cast<f32>(getVariableInitParamS32FromId(10)));
    mTextBox.setup(this, getInstance(12, false), textbox_size, sMenu::getInstance()->mMenuSetClanName.mClanName, 12, true);
}

void uGUIClanEditInputName::onDecide() {
    setMessage();
}

void uGUIClanEditInputName::setMessage() {
    snprintf(&(sMenu::mpInstance)->mMenuSetClanName.mClanName[0], 13ul, "%s", mTextBox.mMsg.ptr());
}

void uGUIClanEditInputName::setButtonEnable(s32 buttonId) {
    if (buttonId == 0) {
        mButtons.elems[(static_cast<unsigned int>(buttonId) <= 1) ? static_cast<unsigned int>(buttonId) : 0u].setEnable(sMenu::getInstance()->mMenuSetClanName.isEnableMenu(1));
    } else {
        mButtons.elems[(static_cast<unsigned int>(buttonId) <= 1) ? static_cast<unsigned int>(buttonId) : 0u].setEnable(true);
    }
}

MtObject* uGUIClanEditInputName::MyDTI::newInstance() const {
    return new (16u) uGUIClanEditInputName;
}

const MtDTI& uGUIClanEditInputNameBase::getDTI() const {
    return uGUIClanEditInputNameBase::DTI;
}

void uGUIClanEditInputNameBase::initFlow() {
    setFlowAndInit(6u, false);
}

void uGUIClanEditInputNameBase::setupRefrenceUIs() {
    setupTextBox();
    setupButton();
}

void uGUIClanEditInputNameBase::setupControls() {
    uGUIClanEditBase::setupControls();
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, 0, 0, 2, 0);
    mControlMgr.setEvent(0, &uGUIClanEditInputNameBase::evCtrlMove, nGUIExt::TRG_UP, this);
    mControlMgr.setEvent(0, &uGUIClanEditInputNameBase::evCtrlMove, nGUIExt::TRG_DOWN, this);
    mControlMgr.setEvent(0, &uGUIClanEditInputNameBase::evCtrlDecide, nGUIExt::TRG_DECIDE, this);
    mControlMgr.setEvent(0, &uGUIClanEditInputNameBase::evCtrlCancel, nGUIExt::TRG_CANCEL, this);
    mControlMgr.setEvent(0, &uGUIClanEditInputNameBase::evCtrlDecide, nGUIExt::MOUSE_LCLICK, this, 4);
    cControl* const control_pos_v = mControlMgr.getControl(0);
    if (control_pos_v != nullptr) {
        mTextBox.addMouseTouchList(control_pos_v, 0, -1, true);
    }
    setupButtonControl(1, 0, 1, 0);
}

void uGUIClanEditInputNameBase::setupTextBox() {
}

void uGUIClanEditInputNameBase::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanEditInputNameBase::updateWait))) {
        return;
    }
    if (mTextBox.isWakeupKeyboard()) {
        mTextBox.execute();
    } else {
        mControlMgr.offAllFocus();
        mControlMgr.setCategoryFocus(0u, true);
        mControlMgr.moveInput();
    }
}

void uGUIClanEditInputNameBase::moveEvent() {
    if (getInputEvent() != 4) {
        if (getInputEvent() == 67) {
            s32 t0 = mControlMgr.getCurrentPos(0u);
            if (mTextBox.isWakeupKeyboard()) {
                mTextBox.closeKeyboard(true);
                if (t0 == 1) {
                    if (mControlMgr.getCurrentPos(1u) == 0) {
                        onDecide();
                    }
                }
            } else {
                if (t0 == 1) {
                    if (mControlMgr.getCurrentPos(1u) == 0) {
                        onDecide();
                    }
                } else {
                    if (t0 == 0) {
                        mTextBox.wakeupKeyboard(1);
                    }
                }
            }
        }
    } else {
        s32 t0 = mControlMgr.getCurrentPos(0u);
        if (mTextBox.isWakeupKeyboard()) {
            mTextBox.closeKeyboard(true);
            if (t0 == 1) {
                if (mControlMgr.getCurrentPos(1u) == 0) {
                    onDecide();
                }
            }
        } else {
            if (t0 == 1) {
                if (mControlMgr.getCurrentPos(1u) == 0) {
                    onDecide();
                }
            } else {
                if (t0 == 0) {
                    mTextBox.wakeupKeyboard(1);
                }
            }
        }
    }
}

u32 uGUIClanEditInputNameBase::onEvCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent((mControlMgr.getCurrentPos(0u) == 0) ? 67u : 4u);
    return 0;
}

void uGUIClanEditInputNameBase::onUpdateInit() {
    onUpdateWait();
}

void uGUIClanEditInputNameBase::onUpdateWait() {
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->setFocus(false);
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    s32 t0 = mControlMgr.getCurrentPos(0u);
    if (t0 == 1) {
        s32 t1 = mControlMgr.getCurrentPos(1u);
        mButtons.elems[(static_cast<unsigned int>(t1) <= 1) ? static_cast<unsigned int>(t1) : 0u].setFocus(true);
    } else {
        if (t0 == 0) {
            mTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
        }
    }
    setMessage();
    setButtonEnable(0);
    setButtonEnable(1);
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i2_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i2_3)])->update();
            if ((i2_3 + 1u) < mRefrenceUIArray.mLength) {
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUIClanEditInputNameBase::onDecide() {
}

MtObject* uGUIClanEditInputNameBase::MyDTI::newInstance() const {
    return new (16u) uGUIClanEditInputNameBase;
}

const MtDTI& uGUIClanEditInputNickname::getDTI() const {
    return uGUIClanEditInputNickname::DTI;
}

s32 uGUIClanEditInputNickname::getSMenuCursorY() {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    if (pos_v == 1) {
        const s32 button_id = mControlMgr.getCurrentPos(1u);
        if (button_id == 1) {
            return (sMenu::mpInstance)->mMenuSetClanNickName.cMenuBase::getIndexFromMenuId(2);
        } else {
            if (button_id == 0) {
                return (sMenu::mpInstance)->mMenuSetClanNickName.cMenuBase::getIndexFromMenuId(1);
            } else {
                return (sMenu::mpInstance)->mMenuSetClanNickName.cMenuBase::getIndexFromMenuId(0);
            }
        }
    } else {
        return (sMenu::mpInstance)->mMenuSetClanNickName.cMenuBase::getIndexFromMenuId(0);
    }
}

void uGUIClanEditInputNickname::setupInstances() {
    cGUIInstance* t0 = getInstance(12u, false);
    if (t0 == nullptr) {
        return;
    }
    t0->setVisible(false);
}

void uGUIClanEditInputNickname::setupObjects() {
    setObjectMessageFromId(40u, 6u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u), 0u, false);
    setObjectMessageFromId(106u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u), 0u, false);
}

void uGUIClanEditInputNickname::setupTextBox() {
    const f32 t1 = static_cast<f32>(getVariableInitParamS32FromId(7u));
    const f32 t2 = static_cast<f32>(getVariableInitParamS32FromId(10u));
    MtFloat2 textbox_size;
    textbox_size.x = t1;
    textbox_size.y = t2;
    mTextBox.setup(this, getInstance(11u, false), textbox_size,
                   sMenu::mpInstance->mMenuSetClanNickName.mClanNickName, 3u, true);
}

void uGUIClanEditInputNickname::onDecide() {
    setMessage();
}

void uGUIClanEditInputNickname::setMessage() {
    snprintf(&(sMenu::mpInstance)->mMenuSetClanNickName.mClanNickName[0], 4ul, "%s", mTextBox.mMsg.ptr());
}

void uGUIClanEditInputNickname::setButtonEnable(s32 buttonId) {
    if (buttonId == 0) {
        mButtons.elems[(static_cast<unsigned int>(buttonId) <= 1) ? static_cast<unsigned int>(buttonId) : 0u].setEnable(sMenu::getInstance()->mMenuSetClanNickName.isEnableMenu(1));
    } else {
        mButtons.elems[(static_cast<unsigned int>(buttonId) <= 1) ? static_cast<unsigned int>(buttonId) : 0u].setEnable(true);
    }
}

MtObject* uGUIClanEditInputNickname::MyDTI::newInstance() const {
    return new (16u) uGUIClanEditInputNickname;
}

inline uGUIClanEditBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanEditBase::MyDTI uGUIClanEditBase::DTI("uGUIClanEditBase", &::uGUIBase::DTI, 4560ul, 0u, 0u);

inline uGUIClanEditInputNameBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanEditInputNameBase::MyDTI uGUIClanEditInputNameBase::DTI("uGUIClanEditInputNameBase", &::uGUIClanEditBase::DTI, 4912ul, 0u, 0u);

inline uGUIClanEditInputName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanEditInputName::MyDTI uGUIClanEditInputName::DTI("uGUIClanEditInputName", &::uGUIClanEditInputNameBase::DTI, 4912ul, 0u, 0u);

inline uGUIClanEditInputNickname::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanEditInputNickname::MyDTI uGUIClanEditInputNickname::DTI("uGUIClanEditInputNickname", &::uGUIClanEditInputNameBase::DTI, 4912ul, 0u, 0u);

inline uGUIClanEditCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanEditCommon::MyDTI uGUIClanEditCommon::DTI("uGUIClanEditCommon", &::uGUIClanEditBase::DTI, 7568ul, 0u, 1u);

inline uGUIClanCreate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanCreate::MyDTI uGUIClanCreate::DTI("uGUIClanCreate", &::uGUIClanEditCommon::DTI, 7568ul, 0u, 0u);

inline uGUIClanEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanEdit::MyDTI uGUIClanEdit::DTI("uGUIClanEdit", &::uGUIClanEditCommon::DTI, 7568ul, 0u, 0u);

