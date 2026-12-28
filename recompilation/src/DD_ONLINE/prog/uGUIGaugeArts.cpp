// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGaugeArts.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpJob03.h"
#include "cpJob05.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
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
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIGaugeArts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeArts::MyDTI uGUIGaugeArts::DTI("uGUIGaugeArts", &::uGUIBase::DTI, 2880ul, 0u, 0u);

MtObject* uGUIGaugeArts::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeArts;
}

void* uGUIGaugeArts::operator new(size_t sz, u32 align) {
    return uGUIGaugeArts::getAllocator()->memAlloc(sz, align, uGUIGaugeArts::DTI.getID());
}

uGUIGaugeArts::uGUIGaugeArts() : uGUIBase(0u, false) {
    mHunterMode = HUNTER_MODE_HIDE;
    mLastArrowEquipType = 0xFFFFFFFFu;
    mRemainingDispFrame = 0.0f;
    mpGUIRes = nullptr;
    mpINST_Null = nullptr;
    mpINST_Null_all = nullptr;
    mpINST_fix_element = nullptr;
    mpOBJ_fix_element_stick = nullptr;
    mpOBJ_fix_element_m_btn = nullptr;
    memset(&mpOBJ_fix_element_elms, 0, sizeof(mpOBJ_fix_element_elms));
    mpINST_Null_jobactn = nullptr;
    mpINST_gauge_flash = nullptr;
    mpINST_msg_just = nullptr;
    mpINST_fix_gauge = nullptr;
    mpOBJ_msg_fix_gauge_f_reloadbar00 = nullptr;
    mpOBJ_msg_fix_gauge_f_reloadbar01 = nullptr;
    mpOBJ_msg_fix_gauge_f_reloadbar02 = nullptr;
    mpOBJ_msg_fix_gauge_activeline = nullptr;
    mpOBJ_msg_fix_gauge_active = nullptr;
    mpOBJ_msg_fix_gauge_justline = nullptr;
    mpOBJ_msg_fix_gauge_just = nullptr;
    mpINST_Null_arrow = nullptr;
    mpINST_Null_guide = nullptr;
    mpINST_msg_guide = nullptr;
    Arrowset arrowset = {};
    mArrowsets.fill(arrowset);
    mReloadBarStartX = 0.0f;
    mReloadGaugeWidth = 0.0f;
    mAlpha = 0.0f;
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData guide_button_data;
    mButtonGuideDatas.fill(guide_button_data);
    mGaugeMouseInputMode = false;
    mGaugeCursorOffset = MtVector2::Zero;
    mGaugeLimitLength = 0.0f;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIGaugeArts"), 0u, false);
}

uGUIGaugeArts::~uGUIGaugeArts() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeArts::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_ACTN_GUI"), 129u, 1468991633l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGaugeArts::setup() {
    DDON_STUB("uGUIGaugeArts::setup")
    /* stub */
}

void uGUIGaugeArts::updateInit() {
    if (mpOBJ_fix_element_elms.elems[0] != nullptr) {
        mGaugeLimitLength = __builtin_sqrtf(((mpOBJ_fix_element_elms.elems[0]->::cGUIObj2D::mPosition.x * mpOBJ_fix_element_elms.elems[0]->::cGUIObj2D::mPosition.x) + (mpOBJ_fix_element_elms.elems[0]->::cGUIObj2D::mPosition.y * mpOBJ_fix_element_elms.elems[0]->::cGUIObj2D::mPosition.y)) + (mpOBJ_fix_element_elms.elems[0]->::cGUIObj2D::mPosition.z * mpOBJ_fix_element_elms.elems[0]->::cGUIObj2D::mPosition.z));
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeArts::updateWait);
}

void uGUIGaugeArts::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUIGaugeArts::updateWait() {
    DDON_STUB("uGUIGaugeArts::updateWait")
    /* stub */
}

const MtVector2 uGUIGaugeArts::getGaugeMouseChantInfo() {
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

const MtDTI& uGUIGaugeArts::getDTI() const {
    return uGUIGaugeArts::DTI;
}

