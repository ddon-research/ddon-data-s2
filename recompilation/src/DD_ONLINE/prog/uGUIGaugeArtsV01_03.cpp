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

const MtDTI& uGUIGaugeArtsV01_03::getDTI() const {
    return uGUIGaugeArtsV01_03::DTI;
}

void* uGUIGaugeArtsV01_03::operator new(size_t sz, u32 align) {
    return uGUIGaugeArtsV01_03::getAllocator()->memAlloc(sz, align, uGUIGaugeArtsV01_03::DTI.getID());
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

__attribute__((weak)) void uGUIGaugeArtsV01_03::setup() {
    DDON_STUB("uGUIGaugeArtsV01_03::setup")
    /* stub */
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

void uGUIGaugeArtsV01_03::updateInit() {
    if (mpOBJ_fix_element_elms.elems[0] != nullptr) {
        mGaugeLimitLength = 50.0f;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeArtsV01_03::updateWait);
}

__attribute__((weak)) void uGUIGaugeArtsV01_03::updateWait() {
    DDON_STUB("uGUIGaugeArtsV01_03::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeArtsV01_03::dispMedalInfo(const cpJob09* pJob) {
    DDON_STUB("uGUIGaugeArtsV01_03::dispMedalInfo")
    /* stub */
}

inline uGUIGaugeArtsV01_03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeArtsV01_03::MyDTI uGUIGaugeArtsV01_03::DTI("uGUIGaugeArtsV01_03", &::uGUIBase::DTI, 2784ul, 0u, 0u);

MtObject* uGUIGaugeArtsV01_03::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeArtsV01_03;
}

