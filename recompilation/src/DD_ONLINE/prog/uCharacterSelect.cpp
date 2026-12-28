// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uCharacterSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cCharacterData.h"
#include "cEquipData.h"
#include "../../XFramework/cResource.h"
#include "cStageEpvCtrl.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCharacterEditCameraParam.h"
#include "../../XFramework/rMotionList.h"
#include "sArchiveManager.h"
#include "sFlag.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uCharacterEdit.h"
#include "uGUICharacterSelect.h"
#include "uMockUpModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCharacterSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacterSelect::MyDTI uCharacterSelect::DTI("uCharacterSelect", &::uCharacterEditBase::DTI, 5392ul, 0u, 0u);

inline uCharacterSelectCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCharacterSelectCamera::MyDTI uCharacterSelectCamera::DTI("uCharacterSelectCamera", &::uCharacterEditCameraBase::DTI, 768ul, 0u, 0u);

MtObject* uCharacterSelect::MyDTI::newInstance() const {
    return new (16u) uCharacterSelect;
}

void* uCharacterSelect::operator new(size_t sz, u32 align) {
    return uCharacterSelect::getAllocator()->memAlloc(sz, align, uCharacterSelect::DTI.getID());
}

uCharacterSelect::uCharacterSelect() : mMotionWaits() {
    mSelectIndex = 0xFFFFFFFF;
    mCharaNumOld = 0;
    mpCharaNum = nullptr;
    mppCharData = nullptr;
    mpGUI = nullptr;
    mLoadingTimer = sMain::getInstance()->getFps();
}

uCharacterSelect::~uCharacterSelect() {
    release();
}

bool uCharacterSelect::moveLoadArc() {
    bool t0 = this->uCharacterEditBase::moveLoadArc();
    mLoadingTimer = mLoadingTimer - sMain::getInstance()->mDeltaTime;
    if (0.0f > mLoadingTimer) {
        sFlag::getInstance()->setFlag(6u, 12u, true, true, false);
    }
    return t0;
}

void uCharacterSelect::moveLoadUnit() {
    switch (mProc) {
    case LOAD_UNIT_INIT:
        if (mpGUI != nullptr) {
            mpGUI->kill();
            mpGUI = nullptr;
        }
        mpGUI = new (16u) uGUICharacterSelect;
        sUnit::getInstance()->addBottom(LINE_18, mpGUI, sUnitExt::GPT_UI_SUB);
        wakeup();
        break;
    case LOAD_UNIT_MODEL:
        if (mpModel != nullptr) {
            mpModel->setDisp(false);
            mpModel->updateBody(true);
            cResource* pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_select"), rArchiveListArray::convSearchId("RES_ID_CHARACTER_EDIT_LMT"), 1, false);
            if (pRes != nullptr) {
                mpModel->setMotionList(static_cast<rMotionList*>(pRes), 0);
                pRes->release();
            }
        }
        setAction(isMale() ? 0 : 5, true);
        break;
    case LOAD_UNIT_END:
        if (mpCamera != nullptr) {
            mpCamera->setCameraRiviseSpeed(0.25f);
        }
        sGame::getInstance()->fadeIn(30.0f, sGame::FADE_BLACK);
        break;
    }
    uCharacterEditBase::moveLoadUnit();
}

void uCharacterSelect::wakeup() {
    if (mpGUI != nullptr) {
        mpGUI->setCharacterData(mppCharData);
        mpGUI->setCharacterDataNum(mpCharaNum);
        mpGUI->setIsWakeup(true);
        mpGUI->wakeup();
    }
}

void uCharacterSelect::moveMain() {
    mStageEpvCtrl.move();
    mDisableCameraMove = false;
    u32 select = getSelectCharaIndex();
    bool isInvisible = false;
    switch (mProc) {
    case MOVE_MAIN_SELECT:
        if (mpModel != nullptr) {
            if (mppCharData != nullptr && mpCharaNum != nullptr && (mCharaNumOld != *mpCharaNum || mSelectIndex != select)) {
                if (isSafeCharacterData()) {
                    mSelectIndex = getSelectCharaIndex();
                    mCharaNumOld = *mpCharaNum;
                    if (static_cast<s32>(mSelectIndex) < *mpCharaNum) {
                        updateModel();
                        mProc = MOVE_MAIN_LOAD_WEP;
                        for (u32 i = 0; i < 15; i++) {
                            const u8 category = cEquipData::convIndexToEquipCate(i);
                            mpModel->removeEquip(category);
                        }
                        isInvisible = true;
                    }
                }
            }
            mMotionWaits[MOTION_FACE] += sMain::getInstance()->getDeltaTime();
            if (mMotionWaits[MOTION_FACE] >= sMain::getInstance()->getFps() * 10.0f) {
                mMotionWaits[MOTION_FACE] = 0.0f;
                setFaceAnime(100, true);
            }
        }
        break;
    case MOVE_MAIN_LOAD_WEP_REMOVE:
        mProc = MOVE_MAIN_LOAD_WEP;
        break;
    case MOVE_MAIN_LOAD_WEP:
        if (mpModel != nullptr && isSafeCharacterData()) {
            cCharacterData* pCharaData = &(*mppCharData)[mSelectIndex];
            mEquipData.setEquipFromCharacterData(pCharaData->getEquip());
            if (mpModel != nullptr) {
                mpModel->setEquipFromEquipData(mEquipData);
            }
        }
        mProc = MOVE_MAIN_SELECT;
        break;
    }
    if (mpModel != nullptr) {
        mpModel->setDisp(!isInvisible && mpModel->isComplete());
    }
    if (mpModel != nullptr && mpCharaNum != nullptr && static_cast<s32>(mSelectIndex) >= *mpCharaNum) {
        mpModel->setDisp(false);
    }
    if (mpGUI != nullptr && mpModel != nullptr) {
        mpGUI->mIsLoading = mpModel->isComplete();
    }
}

void uCharacterSelect::updateModel() {
    if (mpModel != nullptr && isSafeCharacterData()) {
        cCharacterData* pCharaData = &(*mppCharData)[mSelectIndex];
        mpModel->setupEdit(&pCharaData->getCharacterEdit());
        if (mpModel != nullptr) {
            mpModel->updateBody(true);
            cResource* pRes = sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("character_edit_select"), rArchiveListArray::convSearchId("RES_ID_CHARACTER_EDIT_LMT"), 1, false);
            if (pRes != nullptr) {
                mpModel->setMotionList(static_cast<rMotionList*>(pRes), 0);
                pRes->release();
            }
        }
        setAction(isMale() ? 0 : 5, true);
        mIsComplete = false;
    }
}

void uCharacterSelect::setIsWakeup(bool flg) {
    if (mpGUI == nullptr) {
        return;
    }
    mpGUI->mIsWakeup = flg;
}

void uCharacterSelect::setup() {
    this->uCharacterEditBase::setup();
    sGame::getInstance()->fadeOut(0.0f, 0u);
}

void uCharacterSelect::move() {
    this->uCharacterEditBase::move();
}

void uCharacterSelect::kill() {
    this->uCharacterEditBase::kill();
}

void uCharacterSelect::updatePtr() {
    this->uCharacterEditBase::updatePtr();
    if (mpGUI == nullptr) {
        return;
    }
    if (mpGUI->isEnable()) {
        return;
    }
    mpGUI = nullptr;
}

void uCharacterSelect::release() {
    this->uCharacterEditBase::release();
    if (mpGUI != nullptr) {
        mpGUI->setVisible(false);
        if (mpGUI != nullptr) {
            mpGUI->kill();
            mpGUI = nullptr;
        }
    }
}

MtObject* uCharacterSelectCamera::MyDTI::newInstance() const {
    return new (16u) uCharacterSelectCamera;
}

uCharacterSelectCamera::~uCharacterSelectCamera() {
}

void uCharacterSelectCamera::updateCameraParam() {
    cCharacterEditCameraParam* t0 = getCameraParam("charaSelect");
    mpNowCameraParam = t0;
    if (mpOldCameraParam == mpNowCameraParam) {
        return;
    }
    if ((mpOldCameraParam = mpNowCameraParam) == nullptr) {
        return;
    }
    mLength = t0->mDefaultLength;
}

const MtDTI& uCharacterSelect::getDTI() const {
    return uCharacterSelect::DTI;
}

uCharacterEditCameraBase* uCharacterSelect::createCamera() {
    return new (16u) uCharacterSelectCamera;
}

const MtDTI& uCharacterSelectCamera::getDTI() const {
    return uCharacterSelectCamera::DTI;
}

