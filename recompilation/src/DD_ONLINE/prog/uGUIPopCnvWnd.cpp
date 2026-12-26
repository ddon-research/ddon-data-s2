// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopCnvWnd.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nInputText.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sRender.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 pop_transliteration_msg_window_ObjectIdTable2[11] = {
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    10,
    12,
};

const MtDTI& uGUIPopCnvWnd::getDTI() const {
    return uGUIPopCnvWnd::DTI;
}

void* uGUIPopCnvWnd::operator new(size_t sz, u32 align) {
    return uGUIPopCnvWnd::getAllocator()->memAlloc(sz, align, uGUIPopCnvWnd::DTI.getID());
}

uGUIPopCnvWnd::uGUIPopCnvWnd() : uGUIBase(0u, false) {
    memset(&mObj, 0, sizeof(mObj));
    memset(&mInst, 0, sizeof(mInst));
    mpGUIRes = nullptr;
    mIsDispCompositionRectSide = false;
    mIsVisible = false;
    memset(&mCompositionRect, 0, sizeof(mCompositionRect));
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPopCnvWnd"), 0u, false);
}

uGUIPopCnvWnd::~uGUIPopCnvWnd() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIPopCnvWnd::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_TRANSLITERATION_GUI"), 129u, 1425534300l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPopCnvWnd::setup() {
    DDON_STUB("uGUIPopCnvWnd::setup")
    /* stub */
}

void uGUIPopCnvWnd::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopCnvWnd::adjustScale() {
    const f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
    if (mInst.null_all == nullptr) {
        return;
    }
    mInst.null_all->setScaleX(scale);
    mInst.null_all->setScaleY(scale);
}

void uGUIPopCnvWnd::applyCandidateList(const nInputText::CandidateList& candidateList, const MtRectF& compositionRect, bool isDispCompositionRectSide) {
    if (candidateList.getCandidateListCount() == 0) {
        return;
    }
    mCandidateList = candidateList;
    mCompositionRect = compositionRect;
    mIsDispCompositionRectSide = isDispCompositionRectSide;
    mIsVisible = true;
    replacePriority(14u);
}

void uGUIPopCnvWnd::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopCnvWnd::updateWait);
}

__attribute__((weak)) void uGUIPopCnvWnd::updateWait() {
    DDON_STUB("uGUIPopCnvWnd::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIPopCnvWnd::updateDisp() {
    DDON_STUB("uGUIPopCnvWnd::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIPopCnvWnd::updateWindowSize(f32 maxTextWidth, f32 dispNum, cGUIObjPolygon* objCursor) {
    DDON_STUB("uGUIPopCnvWnd::updateWindowSize")
    /* stub */
}

inline uGUIPopCnvWnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopCnvWnd::MyDTI uGUIPopCnvWnd::DTI("uGUIPopCnvWnd", &::uGUIBase::DTI, 27136ul, 0u, 0u);

MtObject* uGUIPopCnvWnd::MyDTI::newInstance() const {
    return new (16u) uGUIPopCnvWnd;
}

template uGUIBase::cExGUIMessageObj<256>::~cExGUIMessageObj();

