// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uGUIEntryBoardSearch.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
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

inline uGUIEntryBoardSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardSearch::MyDTI uGUIEntryBoardSearch::DTI("uGUIEntryBoardSearch", &::uGUIsMenuBase::DTI, 8064ul, 0u, 0u);

MtObject* uGUIEntryBoardSearch::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardSearch;
}

uGUIEntryBoardSearch::~uGUIEntryBoardSearch() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIEntryBoardSearch::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ENTRYBOARD_SEARCH_GUI"), 129u, 1465176824l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(rArchiveListArray::convTagId("uGUIEntryBoard"), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

void uGUIEntryBoardSearch::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    getCastInstance(mDataInst.msg_top, 5);
    getCastInstance(mDataInst.close_btn, 9);
    getCastInstance(mDataInst.msg_btn00, 12);
    getCastInstance(mDataInst.msg_btn01, 13);
    getCastInstance(mDataInst.msg_header00, 21);
    getCastInstance(mDataInst.checkbox00, 22);
    getCastInstance(mDataInst.msg_header01, 23);
    getCastInstance(mDataInst.msg_checkbox00, 25);
    getCastInstance(mDataInst.checkbox01, 27);
    getCastInstance(mDataInst.msg_checkbox01, 28);
    getCastInstance(mDataInst.icon_address, 29);
    getCastInstance(mDataInst.msg_textbox00, 30);
    getCastInstance(mDataInst.msg_textbox01, 31);
    getCastInstance(mDataInst.checkbox02, 37);
    getCastInstance(mDataInst.checkbox010, 40);
    getCastInstance(mDataInst.msg_numbox00, 45);
    getCastInstance(mDataInst.msg_numbox01, 46);
    getCastInstance(mDataInst.fix_job00, 49);
    getCastInstance(mDataInst.fix_job01, 50);
    getCastInstance(mDataInst.fix_job02, 51);
    getCastInstance(mDataInst.fix_job03, 52);
    getCastInstance(mDataInst.fix_job04, 53);
    getCastInstance(mDataInst.fix_job05, 54);
    getCastInstance(mDataInst.fix_job06, 55);
    getCastInstance(mDataInst.fix_job07, 56);
    getCastInstance(mDataInst.fix_job08, 57);
    getCastInstance(mDataInst.fix_job09, 84);
    getCastInstance(mDataInst.checkbox000, 59);
    getCastInstance(mDataInst.msg_checkbox000, 60);
    getCastInstance(mDataInst.icon_default, 61);
    getCastInstance(mDataInst.msg_txt00, 62);
    getCastInstance(mDataInst.msg_txt01, 63);
    getCastInstance(mDataInst.checkbox10, 69);
    getCastInstance(mDataInst.msg_checkbox10, 70);
    getCastInstance(mDataInst.checkbox11, 72);
    getCastInstance(mDataInst.msg_checkbox11, 73);
    getCastInstance(mDataInst.checkbox03, 83);
    getCastInstance(mDataInst.msg_numbox02, 78);
    getCastInstance(mDataInst.msg_numbox03, 79);
    getCastObjectMessage(mDataObj.msg_top_m_top00, 5, 2, getGMDMsg(10, 0));
    getCastObjectMessage(mDataObj.msg_header_m_header00[0], 21, 11, getGMDMsg(11, 0));
    getCastObjectMessage(mDataObj.msg_header_m_header00[1], 23, 11, getGMDMsg(12, 0));
    getCastObjectMessage(mDataObj.msg_header_m_header00[2], 34, 11, getGMDMsg(21, 0));
    getCastObjectMessage(mDataObj.msg_header_m_header00[3], 35, 11, getGMDMsg(9, 0));
    getCastObjectMessage(mDataObj.msg_header_m_header00[4], 75, 11, getGMDMsg(102, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[0], 25, 2, getGMDMsg(13, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[1], 28, 2, getGMDMsg(15, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[2], 70, 2, getGMDMsg(77, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[3], 73, 2, getGMDMsg(78, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[4], 66, 2, getGMDMsg(47, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[5], 41, 2, getGMDMsg(16, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[6], 60, 2, getGMDMsg(14, 0));
    getCastObjectMessage(mDataObj.msg_checkbox_m_checkbox[7], 82, 2, getGMDMsg(103, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt[0], 62, 2, getGMDMsg(17, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt[1], 63, 2, getGMDMsg(48, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt[2], 64, 2, getGMDMsg(49, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt[3], 80, 2, getGMDMsg(48, 0));
    getCastObjectMessage(mDataObj.msg_txt_m_txt[4], 81, 2, getGMDMsg(49, 0));
    mRefNumBoxs[0].setup(this, mDataInst.msg_numbox00, 1, sGame::getInstance()->getLimitJobLevel(), sMenu::getInstance()->mSearchFilter.getSetting()->mRankMin);
    mRefNumBoxs[1].setup(this, mDataInst.msg_numbox01, 1, sGame::getInstance()->getLimitJobLevel(), sMenu::getInstance()->mSearchFilter.getSetting()->mRankMax);
    mRefNumBoxs2[0].setup(this, mDataInst.msg_numbox02, 1, 999, sMenu::getInstance()->mSearchFilter.getSetting()->mItemRankMin);
    mRefNumBoxs2[1].setup(this, mDataInst.msg_numbox03, 1, 999, sMenu::getInstance()->mSearchFilter.getSetting()->mItemRankMax);
    mRefTextBoxs[0].setup(this, mDataInst.msg_textbox00, MtFloat2(getVariableInitParamS32FromId(2), getVariableInitParamS32FromId(3)), "", 12, true);
    mRefTextBoxs[1].setup(this, mDataInst.msg_textbox01, MtFloat2(getVariableInitParamS32FromId(4), getVariableInitParamS32FromId(5)), "", 8, true);
    mRefButtons[0].setup(this, mDataInst.msg_btn00, getGMDMsg(19, 0), -1.0f);
    mRefButtons[1].setup(this, mDataInst.msg_btn01, getGMDMsg(20, 0), -1.0f);
    mRefCheckBoxs[0].setup(this, mDataInst.checkbox00);
    mRefCheckBoxs[1].setup(this, mDataInst.checkbox01);
    mRefCheckBoxs[2].setup(this, mDataInst.checkbox10);
    mRefCheckBoxs[3].setup(this, mDataInst.checkbox11);
    mRefCheckBoxs[4].setup(this, mDataInst.checkbox02);
    mRefCheckBoxs[5].setup(this, mDataInst.checkbox010);
    mRefCheckBoxs[6].setup(this, mDataInst.checkbox000);
    mRefCheckBoxs[7].setup(this, mDataInst.checkbox03);
    for (s32 i = 0; i < 10; i++) {
        if (i < cGUIUtility::GetValidJobNum()) {
            mRefIconJobs[i].setup(this, getJobInst(i), cReferenceUIIconButton::SHAPE_QUAD);
            mRefIconJobs[i].setJobId(cGUIUtility::GetValidJobId(i));
        } else {
            mRefIconJobs[i].setup(this, getJobInst(i), cReferenceUIIconButton::SHAPE_QUAD);
            mRefIconJobs[i].setJobId(nHuman::JOB_ID_ERROR);
            mRefIconJobs[i].setVisible(false);
        }
    }
    mRefIconJob.setup(this, mDataInst.icon_address, cReferenceUIIconButton::SHAPE_QUAD);
    mRefIconJob.setType(cReferenceUIIconButton::TYPE_LIST);
    mRefIconJobInit.setup(this, mDataInst.icon_default, cReferenceUIIconButton::SHAPE_CIRCLE);
    mRefIconJobInit.setType(cReferenceUIIconButton::TYPE_UPDATE);
    f32 fSizeWTab = 2.0f;
    cGUIObjTexture* pObjTex = static_cast<cGUIObjTexture*>(getObjectFromId(4, 4));
    if (pObjTex != nullptr) {
        f32 fSize = pObjTex->getSize().x;
        fSizeWTab = mTab.getConvertWindowCenterX(fSize);
    }
    mTab.setup(this, getInstance(74, false), 2, fSizeWTab, cReferenceUITab::ALIGN_CENTER);
    mTab.setTabMessage(0, getGMDMsg(100, 0));
    mTab.setTabMessage(1, getGMDMsg(101, 0));
    mTab.setFocus(1, true, true);
    mTabType = TAB_R;
    const f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
    setPos(sMenu::getInstance()->mMenuEntryBoardItemList.getSearchPos() * scale);
    {
        cControl* pCtrl = createControl<cControl>(1, nullptr, 1);
        mpButtonCtrl = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlCancel, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlStart, static_cast<nGUIExt::MSG_REASON>(8), nullptr);
            pCtrl->setPresetSE(8, 4);
            pCtrl->setUsePresetSE(true);
            pCtrl->setPresetSE(5, 0);
            pCtrl->setFocus(true);
        }
    }
    {
        cVerticalList* pCtrl = createControl<cVerticalList>(11, nullptr, 11);
        mpVCtrl = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlVMove, static_cast<nGUIExt::MSG_REASON>(0), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlVMove, static_cast<nGUIExt::MSG_REASON>(1), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlCursorLeft, static_cast<nGUIExt::MSG_REASON>(2), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlCursorRight, static_cast<nGUIExt::MSG_REASON>(3), nullptr);
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlOver, static_cast<nGUIExt::MSG_REASON>(36), nullptr);
            pCtrl->setUsePresetSE(true);
            pCtrl->setTrgLoop(true);
            pCtrl->setFocus(true);
        }
    }
    {
        cHorizontalList* pCtrl = createControl<cHorizontalList>(1, nullptr, 1);
        mpHCtrl = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setMessageEvent(&uGUIBase::evCtrlDummy, static_cast<nGUIExt::MSG_REASON>(2), nullptr);
            pCtrl->setMessageEvent(&uGUIBase::evCtrlDummy, static_cast<nGUIExt::MSG_REASON>(3), nullptr);
            pCtrl->setUsePresetSE(true);
            pCtrl->setTrgLoop(true);
            pCtrl->setFocus(true);
        }
    }
    {
        cVerticalList* pCtrl = createControl<cVerticalList>(28, nullptr, 28);
        mpClickCtrk = pCtrl;
        if (pCtrl != nullptr) {
            pCtrl->setCtrlF(8);
            pCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
            mRefCheckBoxs[4].addMouseTouchListDefault(pCtrl, 7, -1);
            mRefNumBoxs[0].addMouseTouchList(pCtrl, 8);
            mRefNumBoxs[1].addMouseTouchList(pCtrl, 9);
            mRefCheckBoxs[7].addMouseTouchListDefault(pCtrl, 10, -1);
            mRefNumBoxs2[0].addMouseTouchList(pCtrl, 11);
            mRefNumBoxs2[1].addMouseTouchList(pCtrl, 12);
            mRefCheckBoxs[5].addMouseTouchListDefault(pCtrl, 13, -1);
            for (s32 i = 0; i < 10; i++) {
                mRefIconJobs[i].addMouseTouchListDefault(pCtrl, i + 14, -1);
            }
            mRefIconJobInit.addMouseTouchListDefault(pCtrl, 24, -1);
            mRefCheckBoxs[6].addMouseTouchListDefault(pCtrl, 25, -1);
            mRefButtons[0].addMouseTouchList(pCtrl, 26, -1, true);
            mRefButtons[1].addMouseTouchList(pCtrl, 27, -1, true);
            pCtrl->setUsePresetSE(true);
            pCtrl->setPresetSE(37, 4);
            pCtrl->setTrgLoop(true);
            pCtrl->setFocus(true);
        }
    }
    mpTabCtrl = createControl<cHorizontalList>(2, nullptr, 0);
    if (mpTabCtrl != nullptr) {
        mTab.setupMouseTouchList(mpTabCtrl, -1);
        mpTabCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlTab, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpTabCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlTab, static_cast<nGUIExt::MSG_REASON>(12), nullptr);
        mpTabCtrl->setMessageEvent(&uGUIEntryBoardSearch::evCtrlTab, static_cast<nGUIExt::MSG_REASON>(13), nullptr);
        mpTabCtrl->setCtrlF(1);
        mpTabCtrl->setTrgLoop(true);
        mpTabCtrl->setTabType(true);
        mpTabCtrl->setCurrentPos(1, false);
        mpTabCtrl->setFocus(true);
    }
    sMenu::getInstance()->mSearchFilter.setSearchTab(2);
    mGuide.setup(this, getInstance(67, false), 0.0f);
    const cReferenceUIBtnGuide::stGuideBtnData tblEBSGuide[1] = { cReferenceUIBtnGuide::stGuideBtnData(cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM) };
    for (u32 i = 0; i < 1; i++) {
        mTblGuide[i].copy(tblEBSGuide[i]);
    }
    mGuide.setGuideTable(mTblGuide);
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    setProc(PR_TEST, true);
    setFlowAndInit(5, false);
}

u32 uGUIEntryBoardSearch::evCtrlDecide(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mpHCtrl != nullptr) {
            if (mpButtonCtrl != nullptr) {
                if (mTabType != 0) {
                    if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 7) {
                        if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) == 0) {
                            if (((192u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) == 0) {
                                setInputEvent(4u);
                            } else {
                                setInputEvent(66u);
                            }
                        }
                    } else {
                        setInputEvent(4u);
                    }
                } else {
                    if (mpVCtrl->getCurrentPos() == 2) {
                        if (static_cast<unsigned int>(mpHCtrl->getCurrentPos() - 1) <= 1) {
                            if (msg != nullptr) {
                                msg->changeSE = 4;
                            }
                            setInputEvent(66u);
                        } else {
                            if (mpHCtrl->getCurrentPos() == 0) {
                                setInputEvent(4u);
                            }
                        }
                    } else {
                        setInputEvent(4u);
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlStart(cControl::Message* msg) {
    if (mTabType == 1) {
        if (mpVCtrl != nullptr) {
            if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
                if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                    setInputEvent(70u);
                }
            }
        }
    }
    return 1;
}

u32 uGUIEntryBoardSearch::evCtrlVMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlCursorLeft(cControl::Message* msg) {
    u32 b4_3;
    if (mTabType != 1) {
        b4_3 = 1;
    } else {
        for (unsigned int i0_1 = 0; i0_1 <= 1u; i0_1 += 1u) {
            if (mRefNumBoxs.elems[i0_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        for (unsigned int i2_1 = 0; i2_1 <= 1u; i2_1 += 1u) {
            if (mRefNumBoxs2.elems[i2_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        if (mpVCtrl != nullptr) {
            if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
                if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                    setInputEvent(68u);
                }
            }
        }
        b4_3 = 0;
    }
    return b4_3;
}

u32 uGUIEntryBoardSearch::evCtrlCursorRight(cControl::Message* msg) {
    u32 b4_3;
    if (mTabType != 1) {
        b4_3 = 1;
    } else {
        for (unsigned int i0_1 = 0; i0_1 <= 1u; i0_1 += 1u) {
            if (mRefNumBoxs.elems[i0_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        for (unsigned int i2_1 = 0; i2_1 <= 1u; i2_1 += 1u) {
            if (mRefNumBoxs2.elems[i2_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        if (mpVCtrl != nullptr) {
            if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
                if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                    setInputEvent(69u);
                }
            }
        }
        b4_3 = 0;
    }
    return b4_3;
}

u32 uGUIEntryBoardSearch::evCtrlOver(cControl::Message* msg) {
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlClick(cControl::Message* msg) {
    if (isExistEditNumBox()) {
        return 1;
    }
    if (isExistEditTextBox()) {
        return 1;
    }
    switch (msg->mouse_hit_id) {
    case 0: case 1:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(0, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(msg->mouse_hit_id, false); }
        break;
    case 2: case 3:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(1, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(msg->mouse_hit_id, false); }
        break;
    case 4: case 5: case 6:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(2, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(msg->mouse_hit_id - 4, false); }
        break;
    case 7:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(0, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        break;
    case 8:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(1, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        if (msg->click_vol == 0) { return evCtrlCursorLeft(msg); }
        if (msg->click_vol == 1) { return evCtrlCursorRight(msg); }
        if (msg->click_vol == 2) { return evCtrlStart(msg); }
        break;
    case 9:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(2, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        if (msg->click_vol == 0) { return evCtrlCursorLeft(msg); }
        if (msg->click_vol == 1) { return evCtrlCursorRight(msg); }
        if (msg->click_vol == 2) { return evCtrlStart(msg); }
        break;
    case 10:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(3, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        break;
    case 11:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(4, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        if (msg->click_vol == 0) { return evCtrlCursorLeft(msg); }
        if (msg->click_vol == 1) { return evCtrlCursorRight(msg); }
        if (msg->click_vol == 2) { return evCtrlStart(msg); }
        break;
    case 12:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(5, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        if (msg->click_vol == 0) { return evCtrlCursorLeft(msg); }
        if (msg->click_vol == 1) { return evCtrlCursorRight(msg); }
        if (msg->click_vol == 2) { return evCtrlStart(msg); }
        break;
    case 13:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(6, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        break;
    case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(7, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(msg->mouse_hit_id - 14, false); }
        break;
    case 24:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(8, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        break;
    case 25:
        if (mpVCtrl) { mpVCtrl->setCurrentPos(9, false); }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(0, false); }
        break;
    case 26: case 27:
        if (mTabType == 0) {
            if (mpVCtrl) { mpVCtrl->setCurrentPos(3, false); }
        } else {
            if (mpVCtrl) { mpVCtrl->setCurrentPos(10, false); }
        }
        itemSizeReset();
        if (mpHCtrl) { mpHCtrl->setCurrentPos(msg->mouse_hit_id - 26, false); }
        break;
    }
    if (msg->mouse_hit_id < 13 || msg->mouse_hit_id >= 23) {
        if (msg) { msg->changeSE = 0; }
    }
    evCtrlDecide(msg);
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlTab(cControl::Message* msg) {
    if (msg != nullptr) {
        mTabType = static_cast<u32>(msg->current);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
        setInputEvent(71u);
    }
    return 0;
}

void uGUIEntryBoardSearch::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEntryBoardSearch::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoardSearch::updateWait);
}

void uGUIEntryBoardSearch::updateWait() {
    mState = STATE_DEFAULT;
    if (static_cast<size_type>(static_cast<u32>(mTextBoxId)) < TEXTBOX_NUM) {
        uGUIBase::cReferenceUITextBox& textbox = mRefTextBoxs[mTextBoxId];
        if (textbox.isEndKeyboard()) {
            onCloseTextBox(mTextBoxId);
            mTextBoxId = TEXTBOX_NUM;
        }
    }
    const s32 idxV = mpVCtrl ? mpVCtrl->getCurrentPos() : 0;
    const s32 idxH = mpHCtrl ? mpHCtrl->getCurrentPos() : 0;
    u32 dispBit = 0;
    for (u32 i = 0; i < mRefrenceUIArray.mLength; i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    if (mTabType == TAB_L) {
        switch (idxV) {
            case 0:
                mRefCheckBoxs[idxH == 0 ? CHECK_FRIEND_SEARCH : CHECK_CLAN_SEARCH].setFocus(true);
                break;
            case 1:
                mRefCheckBoxs[idxH == 0 ? CHECK_PARTY_SEARCH : CHECK_GROUP_SEARCH].setFocus(true);
                break;
            case 2:
                if (idxH == 0) {
                    mRefIconJob.setFocus(true);
                } else if (idxH == 1) {
                    mRefTextBoxs[0].setFocus(true);
                } else if (idxH == 2) {
                    mRefTextBoxs[1].setFocus(true);
                }
                break;
            case 3:
                mRefButtons[idxH].setFocus(true);
                break;
            default:
                break;
        }
    } else {
        switch (idxV) {
            case 0:
                mRefCheckBoxs[CHECK_LEVEL_SEARCH].setFocus(true);
                break;
            case 1:
                mRefNumBoxs[0].setFocus(true);
                dispBit |= EBS_INP_NUM;
                break;
            case 2:
                mRefNumBoxs[1].setFocus(true);
                dispBit |= EBS_INP_NUM;
                break;
            case 3:
                mRefCheckBoxs[CHECK_IR].setFocus(true);
                break;
            case 4:
                mRefNumBoxs2[0].setFocus(true);
                dispBit |= EBS_INP_NUM;
                break;
            case 5:
                mRefNumBoxs2[1].setFocus(true);
                dispBit |= EBS_INP_NUM;
                break;
            case 6:
                mRefCheckBoxs[CHECK_ALL].setFocus(true);
                break;
            case 7:
                mRefIconJobs[idxH].setFocus(true);
                break;
            case 8:
                mRefIconJobInit.setFocus(true);
                break;
            case 9:
                mRefCheckBoxs[CHECK_PASS_SEARCH].setFocus(true);
                break;
            case 10:
                mRefButtons[idxH].setFocus(true);
                break;
            default:
                break;
        }
    }
    if (isWindowActive()) {
        for (u32 i = 0; i < mRefrenceUIArray.mLength; i++) {
            mRefrenceUIArray[i]->update();
        }
    }
    mGuide.setDispBit(dispBit);
    if (mTabType == TAB_L) {
        bool disp = true;
        cCharacterData::stSearchFilterSetting* const setting = sMenu::getInstance()->mSearchFilter.getSetting();
        if (setting != nullptr) {
            if (setting->mCharacterName.mFirstName[0] == '\0' || setting->mCharacterName.mLastName[0] == '\0') {
                disp = (setting->mCommunity & cCharacterData::stSearchFilterSetting::COMMUNITY_ALL) != 0;
            }
        }
        mRefButtons[0].setEnable(disp);
    } else {
        mRefButtons[0].setEnable(true);
    }
}

void uGUIEntryBoardSearch::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (mpVCtrl == nullptr || mpHCtrl == nullptr || mpButtonCtrl == nullptr || mpClickCtrk == nullptr) {
        return;
    }
    const bool is_exist_edit_text_box = isExistEditTextBox();
    const bool is_exist_edit_num_box = isExistEditNumBox();
    if (sMenu::getInstance()->mSearchFilter.getSetting() != nullptr) {
        mRefCheckBoxs[CHECK_FRIEND_SEARCH].setCheck((sMenu::getInstance()->mSearchFilter.getSetting()->mCommunity & cCharacterData::stSearchFilterSetting::COMMUNITY_FRIEND) != 0);
        mRefCheckBoxs[CHECK_CLAN_SEARCH].setCheck((sMenu::getInstance()->mSearchFilter.getSetting()->mCommunity & cCharacterData::stSearchFilterSetting::COMMUNITY_CLAN) != 0);
        mRefCheckBoxs[CHECK_PARTY_SEARCH].setCheck((sMenu::getInstance()->mSearchFilter.getSetting()->mCommunity & cCharacterData::stSearchFilterSetting::COMMUNITY_PARTY) != 0);
        mRefCheckBoxs[CHECK_GROUP_SEARCH].setCheck((sMenu::getInstance()->mSearchFilter.getSetting()->mCommunity & cCharacterData::stSearchFilterSetting::COMMUNITY_GROUP) != 0);
        mRefCheckBoxs[CHECK_LEVEL_SEARCH].setCheck(sMenu::getInstance()->mSearchFilter.getSetting()->mRankSetting);
        mRefCheckBoxs[CHECK_PASS_SEARCH].setCheck(sMenu::getInstance()->mSearchFilter.getSetting()->mPasswordNG);
        mRefCheckBoxs[CHECK_IR].setCheck(sMenu::getInstance()->mSearchFilter.getSetting()->mItemRankSetting);
        if (!is_exist_edit_num_box) {
            mRefNumBoxs[0].setNum(sMenu::getInstance()->mSearchFilter.getSetting()->mRankMin);
            mRefNumBoxs[1].setNum(sMenu::getInstance()->mSearchFilter.getSetting()->mRankMax);
            mRefNumBoxs2[IR_LV_MIN].setNum(sMenu::getInstance()->mSearchFilter.getSetting()->mItemRankMin);
            mRefNumBoxs2[IR_LV_MAX].setNum(sMenu::getInstance()->mSearchFilter.getSetting()->mItemRankMax);
        }
        if (mTextBoxId == TEXTBOX_NUM) {
            mRefTextBoxs[TEXTBOX_NAME_FIRST].setMessage(sMenu::getInstance()->mSearchFilter.getSetting()->mCharacterName.getFirstName());
            mRefTextBoxs[TEXTBOX_NAME_LAST].setMessage(sMenu::getInstance()->mSearchFilter.getSetting()->mCharacterName.getLastName());
        }
        bool isJobAll = true;
        for (u32 i = 0; i < 10; i++) {
            s32 jobId = cGUIUtility::GetValidJobId(i);
            if (jobId == nHuman::JOB_ID_NONE) {
                continue;
            }
            bool b = sMenu::getInstance()->mSearchFilter.getSetting()->getJobSetting(jobId);
            mRefIconJobs[i].setSelected(b);
            if (!b) {
                isJobAll = b;
            }
        }
        mRefCheckBoxs[CHECK_ALL].setCheck(isJobAll);
    }
    for (u32 i = 0; i < 2; i++) {
        mRefTextBoxs[i].execute();
    }
    if (is_exist_edit_text_box) {
        return;
    }
    for (u32 i = 0; i < 2; i++) {
        mRefNumBoxs[i].moveInput();
    }
    for (u32 i = 0; i < 2; i++) {
        mRefNumBoxs2[i].moveInput();
    }
    if (is_exist_edit_num_box) {
        return;
    }
    mpButtonCtrl->execute();
    mpVCtrl->execute();
    mpClickCtrk->execute();
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->execute();
    }
    itemSizeReset();
    mpHCtrl->execute();
}

void uGUIEntryBoardSearch::itemSizeReset() {
    const s32 idxV = mpVCtrl != nullptr ? mpVCtrl->getCurrentPos() : 0;
    if (mTabType != 0) {
        switch (idxV) {
        case 10:
            resetItemNum(mpHCtrl, 2, -1);
            break;
        case 7:
            resetItemNum(mpHCtrl, cGUIUtility::GetValidJobNum(), -1);
            break;
        default:
            resetItemNum(mpHCtrl, 1, -1);
            break;
        }
    } else {
        switch (idxV) {
        case 0:
            resetItemNum(mpHCtrl, 2, -1);
            break;
        case 1:
            resetItemNum(mpHCtrl, 2, -1);
            break;
        case 2:
            resetItemNum(mpHCtrl, 3, -1);
            break;
        case 3:
            resetItemNum(mpHCtrl, 2, -1);
            break;
        default:
            resetItemNum(mpHCtrl, 1, -1);
            break;
        }
    }
}

void uGUIEntryBoardSearch::moveEvent() {
    mRefNumBoxs.elems[0].moveEvent();
    if (mRefNumBoxs.elems[0].getModeOld() != mRefNumBoxs.elems[0].mMode) {
        if (mRefNumBoxs.elems[0].getModeOld() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t0 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t1 = mRefNumBoxs.elems[0].getNum();
            t0->mRankMin = static_cast<u32>(t1);
            if (mRefNumBoxs.elems[1].mCurrentNum < t1) {
                mRefNumBoxs.elems[1].setNum(t1);
                t0->mRankMax = static_cast<u32>(t1);
            }
        }
    }
    mRefNumBoxs.elems[1].moveEvent();
    if (mRefNumBoxs.elems[1].mModeOld != mRefNumBoxs.elems[1].mMode) {
        if (mRefNumBoxs.elems[1].mModeOld == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t2 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t3 = mRefNumBoxs.elems[1].getNum();
            t2->mRankMax = static_cast<u32>(t3);
            if (t3 < mRefNumBoxs.elems[0].mCurrentNum) {
                mRefNumBoxs.elems[0].setNum(t3);
                t2->mRankMin = static_cast<u32>(t3);
            }
        }
    }
    mRefNumBoxs2.elems[0].moveEvent();
    if (mRefNumBoxs2.elems[0].getModeOld() != mRefNumBoxs2.elems[0].mMode) {
        if (mRefNumBoxs2.elems[0].getModeOld() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t4 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t5 = mRefNumBoxs2.elems[0].getNum();
            t4->mItemRankMin = static_cast<u32>(t5);
            if (mRefNumBoxs2.elems[1].mCurrentNum < t5) {
                mRefNumBoxs2.elems[1].setNum(t5);
                t4->mItemRankMax = static_cast<u32>(t5);
            }
        }
    }
    mRefNumBoxs2.elems[1].moveEvent();
    if (mRefNumBoxs2.elems[1].mModeOld != mRefNumBoxs2.elems[1].mMode) {
        if (mRefNumBoxs2.elems[1].mModeOld == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t6 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t7 = mRefNumBoxs2.elems[1].getNum();
            t6->mItemRankMax = static_cast<u32>(t7);
            if (t7 < mRefNumBoxs2.elems[0].mCurrentNum) {
                mRefNumBoxs2.elems[0].setNum(t7);
                t6->mItemRankMin = static_cast<u32>(t7);
            }
        }
    }
    switch (getInputEvent() - 66u) {
        case 0:
        {
            evDecide();
            return;
        }
        case 2:
        {
            evCursorLeft();
            return;
        }
        case 3:
        {
            evCursorRight();
            return;
        }
        case 4:
        {
            if (mTabType != 1) {
                return;
            }
            break;
        }
        case 5:
        {
            evTab();
            return;
        }
        default:
        {
            return;
        }
    }
    cVerticalList* v5_0 = mpVCtrl;
    if (v5_0 == nullptr) {
        return;
    }
    cReferenceUINumBox* v6_2;
    switch (static_cast<unsigned int>(v5_0->getCurrentPos() - 1)) {
        case 0:
        {
            v6_2 = reinterpret_cast<cReferenceUINumBox*>(&mRefNumBoxs);
            break;
        }
        case 1:
        {
            v6_2 = &mRefNumBoxs.elems[1];
            break;
        }
        case 3:
        {
            v6_2 = reinterpret_cast<cReferenceUINumBox*>(&mRefNumBoxs2);
            break;
        }
        case 4:
        {
            v6_2 = &mRefNumBoxs2.elems[1];
            break;
        }
        default:
        {
            return;
        }
    }
    v6_2->setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
}

void uGUIEntryBoardSearch::evDecide() {
    if (mpVCtrl == nullptr || mpHCtrl == nullptr || mpButtonCtrl == nullptr || mpTabCtrl == nullptr) {
        return;
    }
    const s32 idxV = mpVCtrl->getCurrentPos();
    const s32 idxH = mpHCtrl->getCurrentPos();
    if (mTabType == TAB_L) {
        if (idxV == 2) {
            s32 textbox_id;
            if (idxH == 1) {
                textbox_id = TEXTBOX_NAME_FIRST;
            } else if (idxH == 2) {
                textbox_id = TEXTBOX_NAME_LAST;
            } else {
                return;
            }
            const TEXTBOX_ID active_textbox_id = mTextBoxId;
            if (static_cast<u64>(active_textbox_id) < TEXTBOX_NUM) {
                uGUIBase::cReferenceUITextBox& textbox = mRefTextBoxs[active_textbox_id];
                if (textbox.isWakeupKeyboard()) {
                    textbox.closeKeyboard(true);
                    onCloseTextBox(active_textbox_id);
                    mTextBoxId = TEXTBOX_NUM;
                }
                if (textbox_id == active_textbox_id) {
                    return;
                }
            }
            uGUIBase::cReferenceUITextBox& textbox = mRefTextBoxs[textbox_id];
            if (textbox.wakeupKeyboard(1, textbox.getMessage())) {
                mTextBoxId = static_cast<TEXTBOX_ID>(textbox_id);
            }
        }
    } else {
        if (idxV == 7) {
            if (idxH < nHuman::JOB_ID_NUM) {
                sMenu::getInstance()->mSearchFilter.getSetting()->reverseJobSetting(cGUIUtility::GetValidJobId(idxH));
            }
        } else if (idxV == 6) {
            if (mRefCheckBoxs[CHECK_ALL].isCheck()) {
                for (u32 i = 0; i < nHuman::JOB_ID_NUM; ++i) {
                    u32 jobId = cGUIUtility::GetValidJobId(i);
                    if (jobId != nHuman::JOB_ID_NONE) {
                        sMenu::getInstance()->mSearchFilter.getSetting()->clearJobSetting(jobId);
                    }
                }
            } else {
                for (u32 i = 0; i < nHuman::JOB_ID_NUM; ++i) {
                    u32 jobId = cGUIUtility::GetValidJobId(i);
                    if (jobId != nHuman::JOB_ID_NONE) {
                        sMenu::getInstance()->mSearchFilter.getSetting()->setJobSetting(jobId);
                    }
                }
            }
        }
    }
}

void uGUIEntryBoardSearch::evCursorLeft() {
    const s32 idxV = mpVCtrl ? mpVCtrl->getCurrentPos() : 0;
    if (mTabType == TAB_R) {
        switch (idxV) {
        case 1:
            mRefNumBoxs[0].pushLArrow(-1);
            onChangeLevelMin();
            break;
        case 2:
            mRefNumBoxs[1].pushLArrow(-1);
            onChangeLevelMax();
            break;
        case 4:
            mRefNumBoxs2[0].pushLArrow(-1);
            onChangeIrMin();
            break;
        case 5:
            mRefNumBoxs2[1].pushLArrow(-1);
            onChangeIrMax();
            break;
        }
    }
}

void uGUIEntryBoardSearch::evCursorRight() {
    if (mTabType != 1) {
        return;
    }
    if (mpVCtrl == nullptr) {
        return;
    }
    const s32 idxV = mpVCtrl->getCurrentPos();
    switch (static_cast<unsigned int>(idxV - 1)) {
        case 0:
        {
            mRefNumBoxs.elems[0].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t0 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t1 = mRefNumBoxs.elems[0].getNum();
            t0->mRankMin = static_cast<u32>(t1);
            if (mRefNumBoxs.elems[1].mCurrentNum < t1) {
                mRefNumBoxs.elems[1].setNum(t1);
                t0->mRankMax = static_cast<u32>(t1);
            }
            break;
        }
        case 1:
        {
            mRefNumBoxs.elems[1].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t2 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t3 = mRefNumBoxs.elems[1].getNum();
            t2->mRankMax = static_cast<u32>(t3);
            if (t3 < mRefNumBoxs.elems[0].mCurrentNum) {
                mRefNumBoxs.elems[0].setNum(t3);
                t2->mRankMin = static_cast<u32>(t3);
            }
            break;
        }
        case 3:
        {
            mRefNumBoxs2.elems[0].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t4 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t5 = mRefNumBoxs2.elems[0].getNum();
            t4->mItemRankMin = static_cast<u32>(t5);
            if (mRefNumBoxs2.elems[1].mCurrentNum < t5) {
                mRefNumBoxs2.elems[1].setNum(t5);
                t4->mItemRankMax = static_cast<u32>(t5);
            }
            break;
        }
        case 4:
        {
            mRefNumBoxs2.elems[1].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t6 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t7 = mRefNumBoxs2.elems[1].getNum();
            t6->mItemRankMax = static_cast<u32>(t7);
            if (t7 < mRefNumBoxs2.elems[0].mCurrentNum) {
                mRefNumBoxs2.elems[0].setNum(t7);
                t6->mItemRankMin = static_cast<u32>(t7);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIEntryBoardSearch::evTab() {
    mTab.setFocus(mTabType, true, true);
    if (mpClickCtrk != nullptr) {
        mpClickCtrk->clearMouseTouchList();
        if (mTabType == TAB_L) {
            mRefCheckBoxs[CHECK_FRIEND_SEARCH].addMouseTouchListDefault(mpClickCtrk, 0, -1);
            mRefCheckBoxs[CHECK_CLAN_SEARCH].addMouseTouchListDefault(mpClickCtrk, 1, -1);
            mRefCheckBoxs[CHECK_PARTY_SEARCH].addMouseTouchListDefault(mpClickCtrk, 2, -1);
            mRefCheckBoxs[CHECK_GROUP_SEARCH].addMouseTouchListDefault(mpClickCtrk, 3, -1);
            mRefIconJob.addMouseTouchListDefault(mpClickCtrk, 4, -1);
            mRefTextBoxs[TEXTBOX_NAME_FIRST].addMouseTouchListDefault(mpClickCtrk, 5, -1);
            mRefTextBoxs[TEXTBOX_NAME_LAST].addMouseTouchListDefault(mpClickCtrk, 6, -1);
        } else {
            mRefCheckBoxs[CHECK_LEVEL_SEARCH].addMouseTouchListDefault(mpClickCtrk, 7, -1);
            mRefNumBoxs[0].addMouseTouchList(mpClickCtrk, 8);
            mRefNumBoxs[1].addMouseTouchList(mpClickCtrk, 9);
            mRefCheckBoxs[CHECK_IR].addMouseTouchListDefault(mpClickCtrk, 10, -1);
            mRefNumBoxs2[IR_LV_MIN].addMouseTouchList(mpClickCtrk, 11);
            mRefNumBoxs2[IR_LV_MAX].addMouseTouchList(mpClickCtrk, 12);
            mRefCheckBoxs[CHECK_ALL].addMouseTouchListDefault(mpClickCtrk, 13, -1);
            for (s32 i = 0; i < 10; i++) {
                mRefIconJobs[i].addMouseTouchListDefault(mpClickCtrk, 14 + i, -1);
            }
            mRefIconJobInit.addMouseTouchListDefault(mpClickCtrk, 24, -1);
            mRefCheckBoxs[CHECK_PASS_SEARCH].addMouseTouchListDefault(mpClickCtrk, 25, -1);
        }
        mRefButtons[0].addMouseTouchList(mpClickCtrk, 26, -1, true);
        mRefButtons[1].addMouseTouchList(mpClickCtrk, 27, -1, true);
    }
    if (mTabType == TAB_L) {
        mpVCtrl->resetItemNum(4, nullptr, 0);
        setFlowAndInit(3, false);
        sMenu::getInstance()->mSearchFilter.setSearchTab(cMenuSearchFilter::SEARCH_TAB_FRIEND);
    } else {
        mpVCtrl->resetItemNum(11, nullptr, 0);
        setFlowAndInit(5, false);
        sMenu::getInstance()->mSearchFilter.setSearchTab(cMenuSearchFilter::SEARCH_TAB_STATUS);
    }
}

s32 uGUIEntryBoardSearch::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIEntryBoardSearch::getSMenuCursorY() {
    if (mpVCtrl == nullptr || mpHCtrl == nullptr) {
        return DISABLE_IDX;
    }
    const s32 idxV = mpVCtrl->getCurrentPos();
    const s32 idxH = mpHCtrl->getCurrentPos();
    s32 ret = DISABLE_IDX;
    if (mTabType == TAB_L) {
        switch (idxV) {
        case 0:
            ret = idxH == 0 ? cMenuSearchFilter::SEARCH_FILTER_FRIEND : cMenuSearchFilter::SEARCH_FILTER_CLAN_MEMBER;
            break;
        case 1:
            ret = idxH == 0 ? cMenuSearchFilter::SEARCH_FILTER_PARTY : cMenuSearchFilter::SEARCH_FILTER_GROUP;
            break;
        case 2:
            if (idxH == 0) {
                ret = cMenuSearchFilter::SEARCH_FILTER_CHARACTER_NAME_LIST;
            }
            break;
        case 3:
            switch (idxH) {
            case 0:
                ret = cMenuSearchFilter::SEARCH_FILTER_OK;
                break;
            case 1:
                ret = cMenuSearchFilter::SEARCH_FILTER_CANCEL;
                break;
            }
            break;
        }
    } else {
        switch (idxV) {
        case 0:
            ret = cMenuSearchFilter::SEARCH_FILTER_RANK_SETTING;
            break;
        case 1:
            ret = cMenuSearchFilter::SEARCH_FILTER_RANK_MIN;
            break;
        case 2:
            ret = cMenuSearchFilter::SEARCH_FILTER_RANK_MAX;
            break;
        case 3:
            ret = cMenuSearchFilter::SEARCH_FILTER_ITEM_RANK;
            break;
        case 4:
            ret = cMenuSearchFilter::SEARCH_FILTER_ITEM_RANK_MIN;
            break;
        case 5:
            ret = cMenuSearchFilter::SEARCH_FILTER_ITEM_RANK_MAX;
            break;
        case 8:
            ret = cMenuSearchFilter::SEARCH_FILTER_INIT;
            break;
        case 9:
            if (idxH == 0) {
                ret = cMenuSearchFilter::SEARCH_FILTER_PASSWORD_NG;
            }
            break;
        case 10:
            switch (idxH) {
            case 0:
                ret = cMenuSearchFilter::SEARCH_FILTER_OK;
                break;
            case 1:
                ret = cMenuSearchFilter::SEARCH_FILTER_CANCEL;
                break;
            }
            break;
        }
    }
    return sMenu::getInstance()->mSearchFilter.getConvertCursorIdx(ret);
}

const MtDTI& uGUIEntryBoardSearch::getDTI() const {
    return uGUIEntryBoardSearch::DTI;
}

