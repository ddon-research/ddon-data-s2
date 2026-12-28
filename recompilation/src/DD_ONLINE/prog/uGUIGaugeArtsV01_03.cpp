// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGaugeArtsV01_03.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cpInput.h"
#include "cpJob09.h"
#include "cpMotionSe.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIGaugeArtsV01_03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeArtsV01_03::MyDTI uGUIGaugeArtsV01_03::DTI("uGUIGaugeArtsV01_03", &::uGUIBase::DTI, 2784ul, 0u, 0u);

MtObject* uGUIGaugeArtsV01_03::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeArtsV01_03;
}

void* uGUIGaugeArtsV01_03::operator new(size_t sz, u32 align) {
    return uGUIGaugeArtsV01_03::getAllocator()->memAlloc(sz, align, uGUIGaugeArtsV01_03::DTI.getID());
}

uGUIGaugeArtsV01_03::uGUIGaugeArtsV01_03() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mpINST_Null = nullptr;
    mpINST_Null_all = nullptr;
    mpINST_msg_fix_medal = nullptr;
    mpINST_Null_guide = nullptr;
    mpINST_msg_guide = nullptr;
    mMedalMode = MEDAL_MODE_HIDE;
    stMedalInfo medalinfo = {};
    mMedalInfos.fill(medalinfo);
    mpINST_fix_element = nullptr;
    mpOBJ_fix_element_stick = nullptr;
    mpOBJ_fix_element_m_btn = nullptr;
    memset(&mpOBJ_fix_element_elms, 0, sizeof(mpOBJ_fix_element_elms));
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData guide_button_data;
    mButtonGuideDatas.fill(guide_button_data);
    mGaugeMouseInputMode = false;
    mGaugeCursorOffset = MtVector2::Zero;
    mGaugeLimitLength = 0.0f;
    mLastSw = SW_MEDAL;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIGaugeArtsV01_03"), 0u, false);
    mLastMedalEquipType = 0xFFFFFFFFu;
}

uGUIGaugeArtsV01_03::~uGUIGaugeArtsV01_03() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeArtsV01_03::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    changeFlow(1u, 0u, 2u);
    setPlay(true);
    
    getCastInstance(mpINST_Null, 3u);
    getCastInstance(mpINST_Null_all, 35u);
    getCastInstance(mpINST_msg_fix_medal, 42u);
    getCastInstance(mpINST_Null_guide, 43u);
    getCastInstance(mpINST_msg_guide, 40u);
    mBtnGuide.setup(this, mpINST_msg_guide, 0.0f);
    getCastInstance(mpINST_fix_element, 25u);
    
    const MT_CTSTR change_medal_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 35u);
    const MT_CTSTR element_button_guide_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 36u);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData button_guide_datas[3] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_ELIXIR_CHANGE, true, change_medal_text, "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_ATTACK1, true, element_button_guide_text, "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_ATTACK2, true, element_button_guide_text, "", nGUIExt::ICONTAGKB_2WAY),
    };
    for (u32 i = 0; i < 3; i++) {
        mButtonGuideDatas[i] = button_guide_datas[i];
    }
    mBtnGuide.setGuideTable(&mButtonGuideDatas[0]);
    
    const u32 OBJ_msg_fix_medal_m_nums[3] = { 110u, 114u, 111u };
    const u32 OBJ_msg_fix_medal_m_names[3] = { 109u, 116u, 113u };
    const u32 OBJ_msg_fix_medal_f_icons[3] = { 120u, 122u, 121u };
    const u32 OBJ_msg_fix_medal_icon_itemdisables[3] = { 140u, 138u, 139u };
    for (u32 i = 0; i < MEDAL_KIND_NUM; i++) {
        stMedalInfo& medalinfo = mMedalInfos[i];
        getCastObject(medalinfo.mpOBJ_msg_fix_medal_m_num, mpINST_msg_fix_medal, OBJ_msg_fix_medal_m_nums[i]);
        getCastObject(medalinfo.mpOBJ_msg_fix_medal_m_name, mpINST_msg_fix_medal, OBJ_msg_fix_medal_m_names[i]);
        getCastObject(medalinfo.mpOBJ_msg_fix_medal_f_icon, mpINST_msg_fix_medal, OBJ_msg_fix_medal_f_icons[i]);
        getCastObject(medalinfo.mpOBJ_msg_fix_medal_icon_itemdisable, mpINST_msg_fix_medal, OBJ_msg_fix_medal_icon_itemdisables[i]);
    }
    
    getCastInstance(mpINST_fix_element, 25u);
    getCastObject(mpOBJ_fix_element_stick, mpINST_fix_element, 2u);
    getCastObject(mpOBJ_fix_element_m_btn, mpINST_fix_element, 92u);
    
    const u32 OBJ_fix_element_elms[5] = { 72u, 69u, 68u, 71u, 70u };
    for (u32 i = 0; i < JOB09_ELEMENT_NUM; i++) {
        getCastObject(mpOBJ_fix_element_elms[i], mpINST_fix_element, OBJ_fix_element_elms[i]);
    }
    
    setInstNull(mpINST_Null, true);
    cGUIUtility::setVisible(mpINST_Null_all, false);
    cGUIUtility::setExecute(mpINST_Null_all, false);
    setNextFunc(&uGUIGaugeArtsV01_03::updateInit);
}

void uGUIGaugeArtsV01_03::updateInit() {
    if (mpOBJ_fix_element_elms.elems[0] != nullptr) {
        mGaugeLimitLength = 50.0f;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeArtsV01_03::updateWait);
}

bool uGUIGaugeArtsV01_03::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_ACTN_01_03_GUI"), 129u, 1471591329l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGaugeArtsV01_03::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUIGaugeArtsV01_03::updateWait() {
    DDON_STUB("uGUIGaugeArtsV01_03::updateWait")
    /* stub */
}

void uGUIGaugeArtsV01_03::dispMedalInfo(const cpJob09* pJob) {
    if (pJob == nullptr) {
        return;
    }
    const bool is_item_seal = sPlayerManager::getInstance()->isItemSealMyPlayer();
    for (u32 i = 0; i < 3; i++) {
        stMedalInfo& medalinfo = mMedalInfos[i];
        MtStringEx<16> str_num;
        bool is_visible_item_seal = false;
        u32 index = (mLastMedalEquipType + i) % 3;
        str_num = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 26);
        const char* medal_name = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 34);
        u32 frame;
        const u32 medal_equip_index = index;
        if (medal_equip_index == 0) {
            frame = 2;
        } else {
            str_num = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 41);
            medal_name = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 6);
            cpJob09::stMedalItemInfo medal_item_info;
            if (pJob->getMedalEquipItemInfo(medal_item_info, medal_equip_index)) {
                str_num.format("%u", medal_item_info.disp_num);
                medal_name = medal_item_info.param->getItemName();
                frame = medal_item_info.joutai_icon_frame;
            } else {
                frame = static_cast<u32>(-1);
            }
            is_visible_item_seal = is_item_seal;
        }
        setObjectMessage(medalinfo.mpOBJ_msg_fix_medal_m_num, str_num.ptr(), 0, false);
        setObjectMessage(medalinfo.mpOBJ_msg_fix_medal_m_name, medal_name, 0, false);
        if (frame == static_cast<u32>(-1)) {
            if (medalinfo.mpOBJ_msg_fix_medal_f_icon != nullptr) {
                medalinfo.mpOBJ_msg_fix_medal_f_icon->setVisible(false);
            }
        } else {
            if (medalinfo.mpOBJ_msg_fix_medal_f_icon != nullptr) {
                medalinfo.mpOBJ_msg_fix_medal_f_icon->setVisible(true);
            }
            cGUIUtility::setCurrentFrame(medalinfo.mpOBJ_msg_fix_medal_f_icon, static_cast<f32>(frame), true);
        }
        cGUIUtility::setVisible(medalinfo.mpOBJ_msg_fix_medal_icon_itemdisable, is_visible_item_seal);
    }
}

const MtVector2 uGUIGaugeArtsV01_03::getGaugeMouseChantInfo() {
    if (getGaugeMouseInputMode()) {
        MtVector2 vec = sInputManager::getInstance()->getMouseMove();
        addGaugeCursorOffset(vec);
        MtVector2 offset = getGaugeCursorOffset();
        if (mGaugeLimitLength != 0.0f) {
            f32 mvX = offset.x / mGaugeLimitLength;
            f32 mvY = -offset.y / mGaugeLimitLength;
            const MtVector2 v(mvX, mvY);
            if (v.length() > 0.4f) {
                return v;
            }
        }
    }
    return MtVector2::Zero;
}

const MtDTI& uGUIGaugeArtsV01_03::getDTI() const {
    return uGUIGaugeArtsV01_03::DTI;
}

