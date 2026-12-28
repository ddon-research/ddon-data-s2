// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIEntryBoardRecruit.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuEntryBoard.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
static const u32 INST_ID_NULL_ICON_JOB[7] = {
    47,
    73,
    76,
    79,
    82,
    85,
    88,
};
}

namespace {
static const u32 INST_ID_FIX_JOB[7] = {
    49,
    75,
    78,
    81,
    84,
    87,
    90,
};
}

namespace {
static const u32 INST_ID_MSG_JOBNUM[7] = {
    72,
    74,
    77,
    80,
    83,
    86,
    89,
};
}

inline uGUIEntryBoardRecruit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardRecruit::MyDTI uGUIEntryBoardRecruit::DTI("uGUIEntryBoardRecruit", &::uGUIsMenuBase::DTI, 11408ul, 0u, 0u);

MtObject* uGUIEntryBoardRecruit::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardRecruit;
}

uGUIEntryBoardRecruit::uGUIEntryBoardRecruit() : uGUIsMenuBase(0u, false) {
    memset(&mDataInst, 0, sizeof(mDataInst));
    memset(&mDataObj, 0, sizeof(mDataObj));
    mpGUIRes = nullptr;
    mpButtonCtrl = nullptr;
    mpVCtrl = nullptr;
    mpHCtrl = nullptr;
    mpClickCtrk = nullptr;
    mProc = PR_MAIN;
    mPopRecruitOffset = MtVector3::Zero;
    mRecruitNum = 7;
    mDrawRecruitNo = -1;
    mSelectRecruitNo = -1;
    mIsJobDecide = false;
    mTextBoxInputType = 2;
    mItemRankMin = 1;
    mIsPullDown = false;
    for (u32 i = 0; i < EBR_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_WINDOW);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIEntryBoardRecruit"), 0, false);
}

uGUIEntryBoardRecruit::~uGUIEntryBoardRecruit() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIEntryBoardRecruit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ENTRYBOARD_RECRUIT_GUI"), 129u, 1465387047l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(rArchiveListArray::convTagId("uGUIEntryBoard"), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

void uGUIEntryBoardRecruit::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    getCastInstance(mDataInst.mouse_collision, 10);
    getCastInstance(mDataInst.msg_btn00, 12);
    getCastInstance(mDataInst.msg_btn01, 13);
    getCastInstance(mDataInst.msg_numbox00, 45);
    getCastInstance(mDataInst.msg_numbox01, 46);
    getCastInstance(mDataInst.msg_btn_emphasis, 64);
    getCastInstance(mDataInst.checkbox02, 65);
    getCastInstance(mDataInst.msg_checkbox00, 67);
    getCastInstance(mDataInst.checkbox00, 68);
    getCastInstance(mDataInst.msg_checkbox01, 70);
    getCastInstance(mDataInst.checkbox01, 71);
    getCastInstance(mDataInst.msg_textbox00, 92);
    getCastInstance(mDataInst.msg_textbox01, 96);
    getCastInstance(mDataInst.msg_txt, 116);
    getCastInstance(mDataInst.checkbox03, 123);
    getCastInstance(mDataInst.msg_numbox, 124);
    getCastInstance(mDataInst.Null_irjob, 128);
    getCastInstance(mDataInst.checkbox0, 129);
    getCastInstance(mDataInst.checkbox1, 130);
    getCastInstance(mDataInst.checkbox2, 131);
    getCastInstance(mDataInst.fix_job2[0], 132);
    getCastInstance(mDataInst.fix_job2[1], 136);
    getCastInstance(mDataInst.fix_job2[2], 137);
    for (u32 i = 0; i < 7; i++) {
        getCastInstance(mDataInst.Null_icon_job[i], INST_ID_NULL_ICON_JOB[i]);
        getCastInstance(mDataInst.fix_job[i], INST_ID_FIX_JOB[i]);
    }
    getCastObjectMessage(mDataObj.msg_top_m_top00, 5, 2, getGMDMsg(25, 0));
    getCastObjectMessage(mDataObj.msg_header_m_header00, 97, 11, getGMDMsg(26, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[0], 67, 2, getGMDMsg(67, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[1], 70, 2, getGMDMsg(68, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[2], 60, 2, getGMDMsg(29, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt, 116, 2, getGMDMsg(48, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt01, 117, 2, getGMDMsg(49, 0));
    getCastObjectMessage(mDataObj.msg_checkbox03, 122, 2, getGMDMsg(87, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt0, 125, 2, getGMDMsg(48, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt1, 127, 3, getGMDMsg(90, 0));
    getCastObjectMessage(mDataObj.msg_checkbox[0], 139, 2, getGMDMsg(91, 0));
    getCastObjectMessage(mDataObj.msg_checkbox[1], 140, 2, getGMDMsg(92, 0));
    getCastObjectMessage(mDataObj.msg_checkbox[2], 141, 2, getGMDMsg(93, 0));
    mRefButton2.setup(this, mDataInst.msg_btn_emphasis, getGMDMsg(31, 0), -1.0f);
    mRefButtons[0].setup(this, mDataInst.msg_btn00, getGMDMsg(32, 0), -1.0f);
    mRefButtons[1].setup(this, mDataInst.msg_btn01, getGMDMsg(33, 0), -1.0f);
    s32 job_lv_min = sMenu::getInstance()->getMenuEntryBoardItem()->getJobLimitLvMin();
    s32 job_lv_max = sMenu::getInstance()->getMenuEntryBoardItem()->getJobLimitLvMax();
    s32 ir = 1;
    MT_CTSTR password = "";
    MT_CTSTR comment = "";
    u32 ir_type = 0;
    nNet::stEntryBoardItemInfo* const info = sMenu::getInstance()->getMenuEntryBoardItem()->getBoardInfo();
    if (info != nullptr) {
        job_lv_min = info->jobLevelMin;
        job_lv_max = info->jobLevelMax;
        ir = info->requiredItemRank;
        password = info->password;
        comment = info->comment;
        u32 type = info->itemRankType;
        cContextInstHm* pInstHm = sContextManager::getInstance()->getContextMyPlayer();
        ir_type = type != 1;
        if (type == 1) {
            mItemRankMin = cContextInterface::getContextEquipConst(pInstHm).getItemRankAverage();
        } else {
            mItemRankMin = cContextInterface::getContextEquipConst(pInstHm).getMainWeaponItemRank();
        }
    }
    mRefNumBoxs[0].setup(this, mDataInst.msg_numbox00, sMenu::getInstance()->getMenuEntryBoardItem()->getJobLimitLvMin(), sMenu::getInstance()->getMenuEntryBoardItem()->getJobLimitLvMax(), job_lv_min);
    mRefNumBoxs[1].setup(this, mDataInst.msg_numbox01, sMenu::getInstance()->getMenuEntryBoardItem()->getJobLimitLvMin(), sMenu::getInstance()->getMenuEntryBoardItem()->getJobLimitLvMax(), job_lv_max);
    mRefNumBox.setup(this, mDataInst.msg_numbox, 1, mItemRankMin, ir);
    mRefTextBoxs[0].setup(this, mDataInst.msg_textbox00, MtFloat2(getVariableInitParamS32FromId(4), getVariableInitParamS32FromId(5)), password, 4, true);
    mRefTextBoxs[1].setup(this, mDataInst.msg_textbox01, MtFloat2(getVariableInitParamS32FromId(6), getVariableInitParamS32FromId(7)), comment, 36, true);
    mRefCheckBoxs[0].setup(this, mDataInst.checkbox00);
    mRefCheckBoxs[1].setup(this, mDataInst.checkbox01);
    mRefCheckBoxs[2].setup(this, mDataInst.checkbox02);
    mRefCheckBox.setup(this, mDataInst.checkbox03);
    mRefCheckBoxs2[0].setup(this, mDataInst.checkbox0);
    mRefCheckBoxs2[1].setup(this, mDataInst.checkbox1);
    mRefCheckBoxs2[2].setup(this, mDataInst.checkbox2);
    for (u32 i = 0; i < 7; i++) {
        mRefIconJob[i].setup(this, mDataInst.fix_job[i]);
        mRefIconJob[i].noBaseSequence();
        setupRecruitMemberNum();
        iconRefresh();
        mRefJobButton[i].setup(this, INST_ID_MSG_JOBNUM[i], 0, 2, getGMDMsgValNum(30, 0, i + 1, -1, -1));
    }
    for (u32 i = 0; i < 3; i++) {
        mRefIconJob2[i].setup(this, mDataInst.fix_job2[i]);
        mRefIconJob2[i].noBaseSequence();
    }
    mRefIconJob2[0].setRole(1);
    mRefIconJob2[1].setRole(2);
    mRefIconJob2[2].setRole(3);
    cGUIInstance* pPulldown = getInstance(120, false);
    cGUIInstance* pMaskPulldown = getInstance(143, false);
    cGUIInstance* pWindow = getInstance(145, false);
    cGUIInstance* pCursor = getInstance(150, false);
    cGUIInstance* pMaskPulldownList = getInstance(146, false);
    cGUIInstance* pMsgList = getInstance(149, false);
    cGUIInstance* pNullPullScrollId = getInstance(144, false);
    cGUIInstance* pNullScroll01Id = getInstance(147, false);
    f32 uiWidth = getVariableInitParamS32FromId(12);
    s32 visibleSize = 2;
    mRefPullDown.setup(this, pPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, pMsgList, pNullPullScrollId, pNullScroll01Id, getInstance(151, false), uiWidth, visibleSize);
    mRefPullDown.addMessage(getGMDMsg(88, 0), true);
    mRefPullDown.addMessage(getGMDMsg(89, 0), true);
    mRefPullDown.setIdx(ir_type);
    const f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
    setPos(sMenu::getInstance()->getMenuEntryBoardItemList()->getRecruitPos() * scale);
    mPopRecruitOffset.x = getVariableInitParamS32FromId(9);
    mPopRecruitOffset.y = getVariableInitParamS32FromId(8);
    {
        cControl* pCtrl = createControl<cControl>(1, nullptr, 1);
        mpButtonCtrl = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setUsePresetSE(true);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlCancel, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlStart, static_cast<nGUIExt::MSG_REASON>(8), nullptr);
            pCtrl->setPresetSE(8, 4);
            pCtrl->setFocus(true);
        }
    }
    {
        cVerticalList* pCtrl = createControl<cVerticalList>(12, nullptr, 12);
        mpVCtrl = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setUsePresetSE(true);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlUpDown, static_cast<nGUIExt::MSG_REASON>(0), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlUpDown, static_cast<nGUIExt::MSG_REASON>(1), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlNumBoxMoveL, static_cast<nGUIExt::MSG_REASON>(2), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlNumBoxMoveR, static_cast<nGUIExt::MSG_REASON>(3), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlOver, static_cast<nGUIExt::MSG_REASON>(36), nullptr);
            pCtrl->setTrgLoop(true);
            pCtrl->setFocus(true);
        }
    }
    {
        cHorizontalList* pCtrl = createControl<cHorizontalList>(1, nullptr, 1);
        mpHCtrl = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setUsePresetSE(true);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlCursorLeft, static_cast<nGUIExt::MSG_REASON>(2), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlCursorRight, static_cast<nGUIExt::MSG_REASON>(3), nullptr);
            pCtrl->setTrgLoop(true);
            pCtrl->setFocus(true);
        }
    }
    {
        cVerticalList* pCtrl = createControl<cVerticalList>(23, nullptr, 23);
        mpClickCtrk = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setCtrlF(8);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlOver, static_cast<nGUIExt::MSG_REASON>(36), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardRecruit::evCtrlOut, static_cast<nGUIExt::MSG_REASON>(35), nullptr);
            mRefButton2.addMouseTouchList(pCtrl, 0, -1, true);
            mRefCheckBoxs[0].addMouseTouchListDefault(pCtrl, 1, -1);
            mRefNumBoxs[0].addMouseTouchList(pCtrl, 2);
            mRefNumBoxs[1].addMouseTouchList(pCtrl, 3);
            mRefNumBox.addMouseTouchList(pCtrl, 19);
            mRefCheckBoxs[1].addMouseTouchListDefault(pCtrl, 4, -1);
            for (u32 i = 0; i < 7; i++) {
                mRefJobButton[i].addMouseTouchListDefault(pCtrl, i + 5, -1);
            }
            mRefCheckBoxs[2].addMouseTouchListDefault(pCtrl, 12, -1);
            mRefTextBoxs[0].addMouseTouchList(pCtrl, 13, -1, true);
            mRefTextBoxs[1].addMouseTouchList(pCtrl, 14, -1, true);
            mRefButtons[0].addMouseTouchList(pCtrl, 15, -1, true);
            mRefButtons[1].addMouseTouchList(pCtrl, 16, -1, true);
            mRefCheckBox.addMouseTouchListDefault(pCtrl, 17, -1);
            mRefCheckBoxs2[0].addMouseTouchListDefault(pCtrl, 20, -1);
            mRefCheckBoxs2[1].addMouseTouchListDefault(pCtrl, 21, -1);
            mRefCheckBoxs2[2].addMouseTouchListDefault(pCtrl, 22, -1);
            mRefPullDown.addMouseTouchListDefault(pCtrl, 18, -1);
            pCtrl->setTrgLoop(true);
            pCtrl->setFocus(true);
        }
    }
    mGuide.setup(this, getInstance(118, false), 0.0f);
    const cReferenceUIBtnGuide::stGuideBtnData tblEBRGuide[1] = { cReferenceUIBtnGuide::stGuideBtnData(cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM) };
    for (u32 i = 0; i < 1; i++) {
        mTblGuide[i].copy(tblEBRGuide[i]);
    }
    mGuide.setGuideTable(mTblGuide);
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    setNextFunc(&uGUIEntryBoardRecruit::updateInit);
}

void uGUIEntryBoardRecruit::setupRecruitMemberNum() {
    u32 v0_1;
    if (sMenu::getInstance()->mMenuEntryBoardItem.mpBoardInfo == nullptr) {
        v0_1 = 1;
    } else {
        v0_1 = sMenu::getInstance()->mMenuEntryBoardItem.mpBoardInfo->memberNum - 1u;
    }
    mRecruitNum = v0_1;
    if (mRefIconJob.elems[0].mpInstance != nullptr) {
        mRefIconJob.elems[0].mpInstance->setVisible(v0_1 != 0);
    }
    if (mRefJobButton.elems[0].mpInstance != nullptr) {
        mRefJobButton.elems[0].mpInstance->setVisible(v0_1 != 0);
    }
    u32 v3_7 = mRecruitNum;
    if (mRefIconJob.elems[1].mpInstance != nullptr) {
        mRefIconJob.elems[1].mpInstance->setVisible(v3_7 > 1u);
    }
    if (mRefJobButton.elems[1].mpInstance != nullptr) {
        mRefJobButton.elems[1].mpInstance->setVisible(v3_7 > 1u);
    }
    u32 v5_7 = mRecruitNum;
    if (mRefIconJob.elems[2].mpInstance != nullptr) {
        mRefIconJob.elems[2].mpInstance->setVisible(v5_7 > 2u);
    }
    if (mRefJobButton.elems[2].mpInstance != nullptr) {
        mRefJobButton.elems[2].mpInstance->setVisible(v5_7 > 2u);
    }
    u32 v7_7 = mRecruitNum;
    if (mRefIconJob.elems[3].mpInstance != nullptr) {
        mRefIconJob.elems[3].mpInstance->setVisible(v7_7 > 3u);
    }
    if (mRefJobButton.elems[3].mpInstance != nullptr) {
        mRefJobButton.elems[3].mpInstance->setVisible(v7_7 > 3u);
    }
    u32 v9_7 = mRecruitNum;
    if (mRefIconJob.elems[4].mpInstance != nullptr) {
        mRefIconJob.elems[4].mpInstance->setVisible(v9_7 > 4u);
    }
    if (mRefJobButton.elems[4].mpInstance != nullptr) {
        mRefJobButton.elems[4].mpInstance->setVisible(v9_7 > 4u);
    }
    u32 v11_7 = mRecruitNum;
    if (mRefIconJob.elems[5].mpInstance != nullptr) {
        mRefIconJob.elems[5].mpInstance->setVisible(v11_7 > 5u);
    }
    if (mRefJobButton.elems[5].mpInstance != nullptr) {
        mRefJobButton.elems[5].mpInstance->setVisible(v11_7 > 5u);
    }
    u32 v13_7 = mRecruitNum;
    if (mRefIconJob.elems[6].mpInstance != nullptr) {
        mRefIconJob.elems[6].mpInstance->setVisible(v13_7 > 6u);
    }
    if (mRefJobButton.elems[6].mpInstance != nullptr) {
        mRefJobButton.elems[6].mpInstance->setVisible(v13_7 > 6u);
    }
    if (mpVCtrl != nullptr) {
        if (mpHCtrl != nullptr) {
            if (mpVCtrl->mCurrentPos == 8) {
                mpHCtrl->resetItemNum(static_cast<s32>((static_cast<int>(mRecruitNum) <= 0) ? 1u : mRecruitNum), static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
                return;
            }
        }
    }
}

__attribute__((weak)) void uGUIEntryBoardRecruit::iconRefresh() {
    DDON_STUB("uGUIEntryBoardRecruit::iconRefresh")
    /* stub */
}

u32 uGUIEntryBoardRecruit::evCtrlDecide(cControl::Message* msg) {
    u32 input_event = INPUTEVENT_SMENU_DECIDE;
    const s32 idxV = mpVCtrl != nullptr ? mpVCtrl->getCurrentPos() : 0;
    const s32 idxH = mpHCtrl != nullptr ? mpHCtrl->getCurrentPos() : 0;
    switch (idxV) {
    case 2:
    case 3:
    case 5:
        input_event = 0;
        break;
    case 4:
    case 9:
        if (idxH == 1) {
            input_event = INPUTEVENT_DECIDE;
        }
        break;
    case 6: {
        input_event = 0;
        nNet::stEntryBoardItemInfo* const info = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
        if (info != nullptr) {
            nJob::E_ROLE_TYPE idx[ROLE_MAX] = {nJob::ROLE_TYPE_ATTACKER, nJob::ROLE_TYPE_HEALER, nJob::ROLE_TYPE_TANK};
            u32 role = info->itemRankCheckRoleType;
            nJob::E_ROLE_TYPE type = idx[idxH];
            if (nNet::checkRollBit(role, type)) {
                nNet::clearRollBit(role, type);
            } else {
                nNet::setRollBit(role, type);
            }
            info->itemRankCheckRoleType = role;
        }
        break;
    }
    case 8:
        mIsJobDecide = true;
        mSelectRecruitNo = idxH + 1;
        setupPopRecruit(mSelectRecruitNo);
        break;
    case 10:
        input_event = INPUTEVENT_DECIDE;
        break;
    }
    setInputEvent(input_event);
    return 0;
}

u32 uGUIEntryBoardRecruit::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEntryBoardRecruit::evCtrlStart(cControl::Message* msg) {
    const s32 idxV = mpVCtrl->getCurrentPos();
    switch (idxV) {
        case 2:
        case 3:
            setInputEvent(69);
            break;
        case 5:
            setInputEvent(72);
            break;
    }
    return 1;
}

u32 uGUIEntryBoardRecruit::evCtrlUpDown(cControl::Message* msg) {
    sMenu* t0 = sMenu::getInstance();
    t0->mMenuEntryBoardItem.mRecruitNo = -1;
    mDrawRecruitNo = -1;
    mSelectRecruitNo = -1;
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos == 8) {
            const s32 idxH = mpHCtrl->getCurrentPos();
            mSelectRecruitNo = idxH + 1;
            mDrawRecruitNo = mSelectRecruitNo;
            t0->mMenuEntryBoardItem.mRecruitNo = mDrawRecruitNo;
            setInputEvent(1u);
            return 0;
        }
    }
    setInputEvent(1u);
    return 0;
}

u32 uGUIEntryBoardRecruit::evCtrlNumBoxMoveL(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
            if (((44u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                setInputEvent(70u);
            }
        }
    }
    return 1;
}

u32 uGUIEntryBoardRecruit::evCtrlNumBoxMoveR(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
            if (((44u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                setInputEvent(71u);
            }
        }
    }
    return 1;
}

u32 uGUIEntryBoardRecruit::evCtrlOver(cControl::Message* msg) {
    return static_cast<unsigned int>(msg->mouse_hit_id - 5) > 6;
}

u32 uGUIEntryBoardRecruit::evCtrlCursorLeft(cControl::Message* msg) {
    for (unsigned int i0_2 = 0; i0_2 <= 1u; i0_2 += 1u) {
        if (mRefNumBoxs.elems[i0_2].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            return 1;
        }
    }
    if (mpVCtrl != nullptr) {
        setInputEvent(66u);
        return 0;
    } else {
        return 1;
    }
}

u32 uGUIEntryBoardRecruit::evCtrlCursorRight(cControl::Message* msg) {
    for (unsigned int i0_2 = 0; i0_2 <= 1u; i0_2 += 1u) {
        if (mRefNumBoxs.elems[i0_2].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            return 1;
        }
    }
    if (mpVCtrl != nullptr) {
        setInputEvent(67u);
        return 0;
    } else {
        return 1;
    }
}

__attribute__((weak)) u32 uGUIEntryBoardRecruit::evCtrlClick(cControl::Message* msg) {
    DDON_STUB("uGUIEntryBoardRecruit::evCtrlClick")
    return {};
}

u32 uGUIEntryBoardRecruit::evCtrlOut(cControl::Message* msg) {
    return static_cast<unsigned int>(msg->mouse_hit_id - 5) > 6;
}

void uGUIEntryBoardRecruit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEntryBoardRecruit::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoardRecruit::updateWait);
}

void uGUIEntryBoardRecruit::updateWait() {
    if (mTextBoxInputType >= 0 && mTextBoxInputType < 2) {
        uGUIBase::cReferenceUITextBox& textbox = mRefTextBoxs[mTextBoxInputType];
        if (textbox.isEndKeyboard()) {
            onCloseTextBox(mTextBoxInputType);
            mTextBoxInputType = 2;
        }
    }
    
    setupRecruitMemberNum();
    
    updatePopRecruit();
    
    const s32 idxV = mpVCtrl ? mpVCtrl->getCurrentPos() : 0;
    const s32 idxH = mpHCtrl ? mpHCtrl->getCurrentPos() : 0;
    
    u32 dispBit = 0;
    
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    
    switch (idxV) {
    case 0:
        mRefButton2.setFocus(true);
        break;
    case 1:
        mRefCheckBoxs[0].setFocus(true);
        break;
    case 2:
        mRefNumBoxs[0].setFocus(true);
        dispBit = EBR_INP_NUM;
        break;
    case 3:
        mRefNumBoxs[1].setFocus(true);
        dispBit = EBR_INP_NUM;
        break;
    case 4:
        if (idxH == 0) {
            mRefCheckBox.setFocus(true);
        } else {
            mRefPullDown.setFocus(true);
        }
        break;
    case 5:
        mRefNumBox.setFocus(true);
        break;
    case 6:
        mRefCheckBoxs2[idxH].setFocus(true);
        break;
    case 7:
        mRefCheckBoxs[1].setFocus(true);
        break;
    case 8:
        mRefJobButton[idxH].setFocus(true);
        break;
    case 9:
        if (idxH == 0) {
            mRefCheckBoxs[2].setFocus(true);
        } else {
            mRefTextBoxs[0].setFocus(true);
        }
        break;
    case 10:
        mRefTextBoxs[1].setFocus(true);
        break;
    case 11:
        mRefButtons[idxH].setFocus(true);
        break;
    }
    
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
    
    mGuide.setDispBit(dispBit);
}

void uGUIEntryBoardRecruit::onCloseTextBox(s32 textboxInputType) {
    nNet::stEntryBoardItemInfo* const info = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
    if (info == nullptr) {
        return;
    }
    switch (textboxInputType) {
    case 0: {
        const MT_CTSTR password = mRefTextBoxs.elems[0].getMessage();
        MT_CHAR work[128];
        bool is_valid_text = true;
        snprintf(work, sizeof(work), "%s", password);
        for (u32 j = 0; j < 4; j++) {
            if (!isdigit(work[j])) {
                is_valid_text = false;
                break;
            }
        }
        if (is_valid_text) {
            snprintf(info->password, sizeof(info->password), "%s", password);
        } else {
            info->password[0] = '\0';
        }
        break;
    }
    case 1: {
        const MT_CTSTR comment = mRefTextBoxs.elems[1].getMessage();
        MtString replaceWord;
        cGUIUtility::replaceNGWord(replaceWord, comment, 0);
        snprintf(info->comment, sizeof(info->comment), "%s", replaceWord.ptr());
        break;
    }
    }
}

void uGUIEntryBoardRecruit::updatePopRecruit() {
        const bool isMouseOver = mpClickCtrk && mpClickCtrk->mMouseExec.mIsMouseOver;
        if (isMouseOver && static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse() && !mIsJobDecide) {
            const s32 pos = mpClickCtrk->getMouseOverPos();
            if (pos >= 5 && static_cast<u32>(pos) < 5 + RECRUIT_MAX) {
                const s32 req = pos - 4;
                if (mDrawRecruitNo != req) {
                    mDrawRecruitNo = req;
                    sMenu::getInstance()->mMenuEntryBoardItem.mRecruitNo = req;
                }
            }
        } else {
            // workaround
            if (reinterpret_cast<const unsigned char*>(sGUI::getInstance())[0x360] && !mIsJobDecide) {
                mSelectRecruitNo = -1;
            }
            if (mSelectRecruitNo == -1) {
                hidePopRecruit();
            } else if (mDrawRecruitNo != mSelectRecruitNo) {
                mDrawRecruitNo = mSelectRecruitNo;
                sMenu::getInstance()->mMenuEntryBoardItem.mRecruitNo = mDrawRecruitNo;
            }
        }
        if (mDrawRecruitNo > 0) {
            const f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
            const MtVector2 null_pos = getInstanceScreenPos(mDataInst.Null_icon_job[mDrawRecruitNo - 1], mPos);
            const MtVector3 pos(mPopRecruitOffset.x * scale + null_pos.x,
                                mPopRecruitOffset.y * scale + null_pos.y, 0.0f);
            sMenu::getInstance()->mMenuEntryBoardItem.mPopRecruitPos = pos;
        }
        mIsJobDecide = false;
}

__attribute__((weak)) void uGUIEntryBoardRecruit::moveInput() {
    DDON_STUB("uGUIEntryBoardRecruit::moveInput")
    /* stub */
}

void uGUIEntryBoardRecruit::itemSizeReset() {
    switch (static_cast<unsigned int>(mpVCtrl->getCurrentPos() - 4)) {
        case 0:
        {
            if (mpHCtrl != nullptr) {
                mpHCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
            }
            break;
        }
        case 2:
        {
            if (mpHCtrl != nullptr) {
                mpHCtrl->resetItemNum(3, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
            }
            break;
        }
        case 4:
        {
            if (mpHCtrl != nullptr) {
                mpHCtrl->resetItemNum(static_cast<s32>((static_cast<int>(mRecruitNum) <= 0) ? 1u : mRecruitNum), static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
            }
            break;
        }
        case 5:
        {
            if (mpHCtrl != nullptr) {
                mpHCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
            }
            break;
        }
        case 7:
        {
            if (mpHCtrl != nullptr) {
                mpHCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
            }
            break;
        }
        default:
        {
            if (mpHCtrl != nullptr) {
                mpHCtrl->resetItemNum(1, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
            }
            break;
        }
    }
}

void uGUIEntryBoardRecruit::moveEvent() {
    if (mRefPullDown.moveEvent()) {
        return;
    } else {
        mRefNumBoxs.elems[0].moveEvent();
        if (mRefNumBoxs.elems[0].getModeOld() != mRefNumBoxs.elems[0].mMode) {
            if (mRefNumBoxs.elems[0].getModeOld() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                nNet::stEntryBoardItemInfo* t0 = sMenu::getInstance()->mMenuEntryBoardItem.mpBoardInfo;
                if (t0 != nullptr) {
                    s32 t1 = mRefNumBoxs.elems[0].getNum();
                    t0->jobLevelMin = static_cast<u32>(t1);
                    if (mRefNumBoxs.elems[1].mCurrentNum < t1) {
                        mRefNumBoxs.elems[1].setNum(t1);
                        t0->jobLevelMax = static_cast<u32>(t1);
                    }
                }
            }
        }
        mRefNumBoxs.elems[1].moveEvent();
        if (mRefNumBoxs.elems[1].mModeOld != mRefNumBoxs.elems[1].mMode) {
            if (mRefNumBoxs.elems[1].mModeOld == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                nNet::stEntryBoardItemInfo* t2 = sMenu::getInstance()->mMenuEntryBoardItem.mpBoardInfo;
                if (t2 != nullptr) {
                    s32 t3 = mRefNumBoxs.elems[1].getNum();
                    t2->jobLevelMax = static_cast<u32>(t3);
                    if (t3 < mRefNumBoxs.elems[0].mCurrentNum) {
                        mRefNumBoxs.elems[0].setNum(t3);
                        t2->jobLevelMin = static_cast<u32>(t3);
                    }
                }
            }
        }
        mRefNumBox.moveEvent();
        if (mRefNumBox.getModeOld() != mRefNumBox.mMode) {
            if (mRefNumBox.getModeOld() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                if (sMenu::getInstance()->mMenuEntryBoardItem.mpBoardInfo != nullptr) {
                    sMenu::getInstance()->mMenuEntryBoardItem.mpBoardInfo->requiredItemRank = (static_cast<int>(mItemRankMin) < mRefNumBox.getNum()) ? static_cast<unsigned short>(mItemRankMin) : static_cast<unsigned short>(mRefNumBox.getNum());
                }
            }
        }
        cReferenceUINumBox* v3_2;
        switch (getInputEvent() - 66u) {
            case 0:
            {
                for (unsigned int i5_1 = 0; i5_1 <= 1u; i5_1 += 1u) {
                    if (mRefNumBoxs.elems[i5_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                        return;
                    }
                }
                goto region_a82036;
            }
            case 1:
            {
                for (unsigned int i4_1 = 0;;) {
                    if (mRefNumBoxs.elems[i4_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                        return;
                    } else {
                        if ((i4_1 + 1u) <= 1u) {
                            i4_1 += 1u;
                        } else {
                            goto region_a82036;
                        }
                    }
                }
                break;
            }
            case 2:
            {
                evDecide();
                return;
            }
            case 3:
            {
                if (mpVCtrl != nullptr) {
                    if (mpVCtrl->getCurrentPos() != 5) {
                        if (mpVCtrl->getCurrentPos() != 3) {
                            if (mpVCtrl->getCurrentPos() != 2) {
                                return;
                            } else {
                                v3_2 = reinterpret_cast<cReferenceUINumBox*>(&mRefNumBoxs);
                            }
                        } else {
                            v3_2 = &mRefNumBoxs.elems[1];
                        }
                    } else {
                        v3_2 = &mRefNumBox;
                    }
                } else {
                    return;
                }
                break;
            }
            case 4:
            {
                evNumBoxMoveL();
                return;
            }
            case 5:
            {
                evNumBoxMoveR();
                return;
            }
            case 6:
            {
                if (mpVCtrl != nullptr) {
                    if (mpVCtrl->getCurrentPos() != 5) {
                        if (mpVCtrl->getCurrentPos() != 3) {
                            if (mpVCtrl->getCurrentPos() != 2) {
                                return;
                            } else {
                                v3_2 = reinterpret_cast<cReferenceUINumBox*>(&mRefNumBoxs);
                            }
                        } else {
                            v3_2 = &mRefNumBoxs.elems[1];
                        }
                    } else {
                        v3_2 = &mRefNumBox;
                    }
                } else {
                    return;
                }
                break;
            }
            default:
            {
                return;
            }
        }
        v3_2->setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
        return;
        region_a82036:;
        if (mpVCtrl != nullptr) {
            sMenu* t4 = sMenu::getInstance();
            t4->mMenuEntryBoardItem.mRecruitNo = -1;
            mDrawRecruitNo = -1;
            mSelectRecruitNo = -1;
            if (mpVCtrl->mCurrentPos == 8) {
                s32 t5 = mpHCtrl->getCurrentPos();
                mSelectRecruitNo = t5 + 1;
                mDrawRecruitNo = mSelectRecruitNo;
                t4->mMenuEntryBoardItem.mRecruitNo = mDrawRecruitNo;
            }
        }
        return;
    }
}

void uGUIEntryBoardRecruit::evDecide() {
    const s32 idxV = mpVCtrl != nullptr ? mpVCtrl->getCurrentPos() : 0;
    const s32 idxH = mpHCtrl != nullptr ? mpHCtrl->getCurrentPos() : 0;
    if (idxV == 10) {
        if (mTextBoxInputType == 2) {
            uGUIBase::cReferenceUITextBox& textbox = mRefTextBoxs[1];
            textbox.wakeupKeyboard(2, textbox.mMsg.ptr());
            mTextBoxInputType = 1;
        }
    } else if (idxV == 9) {
        if (idxH == 1 && mTextBoxInputType == 2) {
            uGUIBase::cReferenceUITextBox& textbox = mRefTextBoxs[0];
            textbox.wakeupKeyboard(0, textbox.mMsg.ptr());
            mTextBoxInputType = 0;
        }
    } else if (idxV == 4) {
        if (idxH == 1) {
            mRefPullDown.wakeup();
            mIsPullDown = true;
        }
    }
}

void uGUIEntryBoardRecruit::evNumBoxMoveL() {
    if (mpVCtrl == nullptr) {
        return;
    }
    const s32 idxV = mpVCtrl->getCurrentPos();
    if (idxV != 5) {
        if (idxV == 3) {
            mRefNumBoxs.elems[1].pushLArrow(-1);
            nNet::stEntryBoardItemInfo* t0 = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
            if (t0 != nullptr) {
                s32 t1 = mRefNumBoxs.elems[1].getNum();
                t0->jobLevelMax = static_cast<u32>(t1);
                if (t1 < mRefNumBoxs.elems[0].mCurrentNum) {
                    mRefNumBoxs.elems[0].setNum(t1);
                    t0->jobLevelMin = static_cast<u32>(t1);
                }
            }
        } else {
            if (idxV == 2) {
                mRefNumBoxs.elems[0].pushLArrow(-1);
                nNet::stEntryBoardItemInfo* t2 = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
                if (t2 != nullptr) {
                    s32 t3 = mRefNumBoxs.elems[0].getNum();
                    t2->jobLevelMin = static_cast<u32>(t3);
                    if (mRefNumBoxs.elems[1].mCurrentNum < t3) {
                        mRefNumBoxs.elems[1].setNum(t3);
                        t2->jobLevelMax = static_cast<u32>(t3);
                    }
                }
            }
        }
    } else {
        mRefNumBox.pushLArrow(-1);
        if (sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo() != nullptr) {
            sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo()->requiredItemRank = (static_cast<int>(mItemRankMin) < mRefNumBox.getNum()) ? static_cast<unsigned short>(mItemRankMin) : static_cast<unsigned short>(mRefNumBox.getNum());
        }
    }
}

void uGUIEntryBoardRecruit::evNumBoxMoveR() {
    if (mpVCtrl == nullptr) {
        return;
    }
    const s32 idxV = mpVCtrl->getCurrentPos();
    if (idxV != 5) {
        if (idxV == 3) {
            mRefNumBoxs.elems[1].pushRArrow(1);
            nNet::stEntryBoardItemInfo* t0 = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
            if (t0 != nullptr) {
                s32 t1 = mRefNumBoxs.elems[1].getNum();
                t0->jobLevelMax = static_cast<u32>(t1);
                if (t1 < mRefNumBoxs.elems[0].mCurrentNum) {
                    mRefNumBoxs.elems[0].setNum(t1);
                    t0->jobLevelMin = static_cast<u32>(t1);
                }
            }
        } else {
            if (idxV == 2) {
                mRefNumBoxs.elems[0].pushRArrow(1);
                nNet::stEntryBoardItemInfo* t2 = sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo();
                if (t2 != nullptr) {
                    s32 t3 = mRefNumBoxs.elems[0].getNum();
                    t2->jobLevelMin = static_cast<u32>(t3);
                    if (mRefNumBoxs.elems[1].mCurrentNum < t3) {
                        mRefNumBoxs.elems[1].setNum(t3);
                        t2->jobLevelMax = static_cast<u32>(t3);
                    }
                }
            }
        }
    } else {
        mRefNumBox.pushRArrow(1);
        if (sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo() != nullptr) {
            sMenu::getInstance()->mMenuEntryBoardItem.getBoardInfo()->requiredItemRank = (static_cast<int>(mItemRankMin) < mRefNumBox.getNum()) ? static_cast<unsigned short>(mItemRankMin) : static_cast<unsigned short>(mRefNumBox.getNum());
        }
    }
}

s32 uGUIEntryBoardRecruit::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIEntryBoardRecruit::getSMenuCursorY() {
    if (mpVCtrl == nullptr || mpHCtrl == nullptr) {
        return DISABLE_IDX;
    }
    s32 ret = 17;
    const s32 idxV = mpVCtrl->mCurrentPos;
    const s32 idxH = mpHCtrl->mCurrentPos;
    switch (idxV) {
    case 0:
        ret = 11;
        break;
    case 1:
        ret = 6;
        break;
    case 2:
        ret = 4;
        break;
    case 3:
        ret = 5;
        break;
    case 4:
        ret = idxH == 0 ? 12 : 13;
        break;
    case 5:
    case 6:
        ret = 17;
        break;
    case 7:
        ret = 8;
        break;
    case 8:
        ret = 9;
        break;
    case 9:
        ret = idxH == 0 ? 1 : 0;
        break;
    case 10:
        ret = 7;
        break;
    case 11:
        ret = idxH == 0 ? 16 : 17;
        break;
    default:
        break;
    }
    return sMenu::getInstance()->mMenuEntryBoardItem.getConvertCursorIdx(ret);
}

void uGUIEntryBoardRecruit::cancelTextBox() {
    if (sMenu::getInstance()->mMenuEntryBoardItem.mMenuRno[0] == 3) {
        mRefTextBoxs.elems[0].setMessage("");
        mRefTextBoxs.elems[0].closeKeyboard(true);
    }
    if (sMenu::getInstance()->mMenuEntryBoardItem.mMenuRno[0] != 5) {
        return;
    }
    mRefTextBoxs.elems[1].setMessage("");
    mRefTextBoxs.elems[1].closeKeyboard(true);
}

__attribute__((weak)) bool uGUIEntryBoardRecruit::isEndTextBox() {
    DDON_STUB("uGUIEntryBoardRecruit::isEndTextBox")
    return {};
}

const MtDTI& uGUIEntryBoardRecruit::getDTI() const {
    return uGUIEntryBoardRecruit::DTI;
}

