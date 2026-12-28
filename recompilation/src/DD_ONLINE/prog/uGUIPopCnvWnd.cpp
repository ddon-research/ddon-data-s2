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

inline uGUIPopCnvWnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopCnvWnd::MyDTI uGUIPopCnvWnd::DTI("uGUIPopCnvWnd", &::uGUIBase::DTI, 27136ul, 0u, 0u);

MtObject* uGUIPopCnvWnd::MyDTI::newInstance() const {
    return new (16u) uGUIPopCnvWnd;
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

void uGUIPopCnvWnd::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopCnvWnd::updateWait);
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

void uGUIPopCnvWnd::updateWait() {
    bool is_visible = mIsVisible;
    if (is_visible) {
        updateDisp();
    } else {
        for (u32 i = 0; i < INPAGE_MAX; i++) {
            cStrData& str_data = mDupliStrs[i];
            str_data.mStr.setStr(nullptr);
            cGUIUtility::setSequenceId(str_data.mpInst_msgText, 1, false);
        }
    }
    cGUIUtility::setVisible(mInst.null_all, is_visible);
    cGUIUtility::setExecute(mInst.null_all, is_visible);
    mIsVisible = false;
}

__attribute__((weak)) void uGUIPopCnvWnd::updateDisp() {
    DDON_STUB("uGUIPopCnvWnd::updateDisp")
    /* stub */
}

void uGUIPopCnvWnd::updateWindowSize(f32 maxTextWidth, f32 dispNum, cGUIObjPolygon* objCursor) {
    if (dispNum > 0.0f) {
        const MtFloat2 default_text_size = cGUIUtility::getSize(mObj.txt);
        const f32 default_text_width = default_text_size.x;
        f32 plus_width = maxTextWidth - default_text_width;
        const f32 offset_y = static_cast<f32>(getVariableInitParamS32FromId(1));
        const f32 plus_height = (dispNum - 1.0f) * offset_y;
        const MtSize default_center_size = mWindow.getDefaultCenterSize();
        f32 center_w = plus_width + default_center_size.w;
        if (center_w < 0.0f) {
            plus_width = -default_center_size.w;
            center_w = 0.0f;
        }
        const f32 center_h = plus_height + default_center_size.h;
        const cAdjustableWindow::CELL resize_w_cells[2] = { cAdjustableWindow::CELL_CT, cAdjustableWindow::CELL_CB };
        for (u32 i = 0; i < 2; ++i) {
            const cAdjustableWindow::CELL cell = resize_w_cells[i];
            cGUIObjPolygon* const obj_polygon = mWindow.getObj(cell);
            if (obj_polygon != nullptr) {
                obj_polygon->setSize(MtFloat2(center_w, obj_polygon->getSize().y));
            }
        }
        const cAdjustableWindow::CELL move_x_cells[3] = { cAdjustableWindow::CELL_RT, cAdjustableWindow::CELL_RC, cAdjustableWindow::CELL_RB };
        for (u32 i = 0; i < 3; ++i) {
            const cAdjustableWindow::CELL cell = move_x_cells[i];
            cGUIUtility::setPosX(mWindow.getObj(cell), center_w);
        }
        const cAdjustableWindow::CELL resize_h_cells[2] = { cAdjustableWindow::CELL_LC, cAdjustableWindow::CELL_RC };
        for (u32 i = 0; i < 2; ++i) {
            const cAdjustableWindow::CELL cell = resize_h_cells[i];
            cGUIObjPolygon* const obj_polygon = mWindow.getObj(cell);
            if (obj_polygon != nullptr) {
                obj_polygon->setSize(MtFloat2(obj_polygon->getSize().x, center_h));
            }
        }
        const cAdjustableWindow::CELL move_y_cells[3] = { cAdjustableWindow::CELL_LB, cAdjustableWindow::CELL_CB, cAdjustableWindow::CELL_RB };
        for (u32 i = 0; i < 3; ++i) {
            const cAdjustableWindow::CELL cell = move_y_cells[i];
            cGUIUtility::setPosY(mWindow.getObj(cell), center_h);
        }
        cGUIObjPolygon* const obj_polygon = mWindow.getObj(cAdjustableWindow::CELL_CC);
        if (obj_polygon != nullptr) {
            obj_polygon->setSize(MtFloat2(center_w, center_h));
        }
        if (objCursor != nullptr) {
            const MtFloat2 default_cursor_size = cGUIUtility::getSize(mObj.cursor);
            f32 cursor_width = plus_width + default_cursor_size.x;
            cursor_width = cursor_width < 0.0f ? 0.0f : cursor_width;
            objCursor->setSize(MtFloat2(cursor_width, default_cursor_size.y));
        }
    }
}

const MtDTI& uGUIPopCnvWnd::getDTI() const {
    return uGUIPopCnvWnd::DTI;
}

template uGUIBase::cExGUIMessageObj<256>::~cExGUIMessageObj();

