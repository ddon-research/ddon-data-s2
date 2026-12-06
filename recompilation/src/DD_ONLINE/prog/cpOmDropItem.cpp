// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpOmDropItem.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cUnit.h"
#include "cpOmComponent.h"
#include "cpOmGather.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "nLayout.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "sFlag.h"
#include "../../XFramework/sMain.h"
#include "sOmManager.h"
#include "sSetManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIPick01.h"
#include "uHuman.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpOmDropItem::getDTI() const {
    return cpOmDropItem::DTI;
}

void* cpOmDropItem::operator new(size_t sz, u32 align) {
    return cpOmDropItem::getAllocator()->memAlloc(sz, align, cpOmDropItem::DTI.getID());
}

cpOmDropItem::cpOmDropItem() : mRno(0u) {
    mDropGroupId = -1;
    mDropLayerNo = -1;
    mDropPosId = -1;
    mGroundChkTimer = sMain::getInstance()->getFps() + sMain::getInstance()->getFps();
    mpGUIPick = nullptr;
}

cpOmDropItem::~cpOmDropItem() {
    // Approximate from the ELF
}

void cpOmDropItem::setOwner(MtObject* pOwner) {
    this->cpOmBase::setOwner(pOwner);
    mpModel = static_cast<uOmModel*>(pOwner);
}

__attribute__((weak)) void cpOmDropItem::setup() {
    DDON_STUB("cpOmDropItem::setup")
    /* stub */
}

__attribute__((weak)) void cpOmDropItem::move() {
    DDON_STUB("cpOmDropItem::move")
    /* stub */
}

void cpOmDropItem::updatePtr() {
    this->cpOmBase::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpTouchUnit != nullptr) {
        if (!mpTouchUnit->isEnable()) {
            mpTouchUnit = nullptr;
        }
    }
    if (mpGUIPick == nullptr) {
        return;
    }
    if (mpGUIPick->isEnable()) {
        return;
    }
    mpGUIPick = nullptr;
}

__attribute__((weak)) void cpOmDropItem::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmDropItem::setTouch")
    /* stub */
}

void cpOmDropItem::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl->mLot.mListStat == 255) {
            mpModel->mOmComp.eraseObjCollision(mpModel);
            sOmManager::getInstance()->releaseOmCtrl(mpModel->mOmComp.mpOmControl);
        }
    }
    if (mRno == 3) {
        if (mpGUIPick != nullptr) {
            mRno = 5;
        }
    }
    deleteGUISingleton();
    mpTouchUnit = nullptr;
}

void cpOmDropItem::cancelTouch() {
    deleteGUISingleton();
    mpTouchUnit = nullptr;
}

inline cpOmDropItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmDropItem::MyDTI cpOmDropItem::DTI("cpOmDropItem", &::cpOmBase::DTI, 560ul, 0u, 0u);

MtObject* cpOmDropItem::MyDTI::newInstance() const {
    return new (16u) cpOmDropItem;
}

