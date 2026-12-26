// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIDbgRect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIDbgRect::getDTI() const {
    return uGUIDbgRect::DTI;
}

uGUIDbgRect::~uGUIDbgRect() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIDbgRect::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DEBUG_BOARD_GUI"), 129u, 1378435672l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIDbgRect::setup() {
    this->uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(17u), true);
        if ((mpINST_Null = getInstance(9u, false)) != nullptr) {
            cGUIInstance* pINST_board = getInstance(8u, false);
            if (pINST_board != nullptr) {
                pINST_board->setVisible(false);
                for (u32 i = 0;;) {
                    cGUIInstance* t0 = ManageDuplicate(pINST_board, mpINST_Null);
                    if ((mRectInfo[i].mpInst = t0) != nullptr) {
                        mRectInfo[i].mpObj = getObjectFromId(t0, 23u);
                        mRectInfo[i].mpObjFrame[0] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 16u));
                        mRectInfo[i].mpObjFrame[1] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 21u));
                        mRectInfo[i].mpObjFrame[2] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 24u));
                        mRectInfo[i].mpObjFrame[3] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 17u));
                        mRectInfo[i].mpObjFrame[4] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 23u));
                        mRectInfo[i].mpObjFrame[5] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 19u));
                        mRectInfo[i].mpObjFrame[6] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 18u));
                        mRectInfo[i].mpObjFrame[7] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 22u));
                        mRectInfo[i].mpObjFrame[8] = static_cast<cGUIObjPolygon*>(getObjectFromId(mRectInfo[i].mpInst, 20u));
                    }
                    if (i != 1023) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
                setPlay(true);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDbgRect::updateInit);
            } else {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDbgRect::updateExit);
            }
        } else {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDbgRect::updateExit);
        }
    }
}

void uGUIDbgRect::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIDbgRect::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIDbgRect::updateWait);
}

void uGUIDbgRect::updateWait() {
}

void uGUIDbgRect::updateExit() {
    end();
}

inline uGUIDbgRect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIDbgRect::MyDTI uGUIDbgRect::DTI("uGUIDbgRect", &::uGUIBase::DTI, 0x228E0ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIDbgRect::MyDTI::newInstance() const {
    DDON_STUB("uGUIDbgRect::MyDTI::newInstance")
    return nullptr;
}

