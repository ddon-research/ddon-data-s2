// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "sFlag.h"
#include "../../XFramework/sMain.h"
#include "sOmManager.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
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
}

void cpOmDropItem::setOwner(MtObject* pOwner) {
    this->cpOmBase::setOwner(pOwner);
    mpModel = static_cast<uOmModel*>(pOwner);
}

void cpOmDropItem::setup() {
    if (mpModel == nullptr) {
        return;
    } else {
        if (mpModel->mOmComp.mpOmControl == nullptr) {
            return;
        } else {
            if (mpModel->mOmComp.mpOmControl->mLot.mListStat == 255) {
                mpModel->mOmComp.eraseObjCollision(mpModel);
            }
            cOmControl* v0_0 = mpModel->mOmComp.mpOmControl;
            mDropGroupId = static_cast<s32>(nLayout::getUniqueIDLayoutGroup(v0_0->mLot.mDropId));
            mDropLayerNo = 0;
            mDropPosId = static_cast<s32>(nLayout::getUniqueIDLayoutID(mpModel->mOmComp.mpOmControl->mLot.mDropId));
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isRandStage()) {
                mDropLayerNo = static_cast<s32>(static_cast<unsigned int>(mDropGroupId) / 10);
            }
            sOmManager::getInstance()->setUnitGroup(true, static_cast<uBaseModel*>(mpModel), 55u);
            sOmManager::getInstance()->setUnitGroup(true, static_cast<uBaseModel*>(mpModel), 59u);
            return;
        }
    }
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

void cpOmDropItem::setTouch(uDDOModel* pUnit) {
    if (sFlag::getInstance()->chkFlag_Status(10) || mpTouchUnit || mpTouchUnit == pUnit) {
        return;
    }
    if (mDropGroupId < 0 || mDropLayerNo < 0 || mDropPosId < 0) {
        return;
    }
    if (mpModel && mpModel->mOmComp.mpOmControl->mLot.mListStat == 255) {
        return;
    }
    mpTouchUnit = pUnit;
    mGatherItem.reqGather(mDropGroupId, mDropLayerNo, mDropPosId, 1);
    mRno = 1;
    sFlag::getInstance()->setFlagOn_Status(10);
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

