// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <system_service.h>
#include "aInit.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "aBase.h"
#include "aLogo.h"
#include "../../XFramework/cArea.h"
#include "cAreaExt.h"
#include "cSystemCheck.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sInputManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline aInit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aInit::MyDTI aInit::DTI("aInit", &::cAreaExt::DTI, 112ul, 0u, 0u);

MtObject* aInit::MyDTI::newInstance() const {
    return new (16u) aInit;
}

const MtDTI& aInit::getParentType() {
    return aBase::DTI;
}

MT_CTSTR aInit::getShaderSegment() {
    return "root";
}

bool aInit::load() {
    bool t0 = this->cArea::load();
    if (this->cArea::mRno0 == 1) {
        if (t0) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                this->cArea::mRno = this->cArea::mRno & 0xFFFF0000u;
                return true;
            }
        }
    } else {
        if (this->cArea::mRno0 == 0) {
            TICKET t1 = sArchiveManager::getInstance()->IssueTicket();
            mArcTicket = t1;
            sArchiveManager* t2 = sArchiveManager::getInstance();
            t2->addTagEx(t1, rArchiveListArray::convTagId("systemFlow"));
            sArchiveManager::getInstance()->attestationTicket(mArcTicket);
            this->cArea::mRno0 = 1;
            return false;
        }
    }
    return false;
}

void aInit::init() {
    static_cast<sSavedataExt*>(sSavedata::getInstance())->settingSaveDataConfig();
    mSystemCheck.loadResource();
    mSystemCheck.init();
}

void aInit::move() {
    switch (mRno0) {
    case MOVE_R0_INIT:
        mRno = MOVE_R0_SYSTEM_CHECK;
        ::sceSystemServiceHideSplashScreen();
        break;
    case MOVE_R0_SYSTEM_CHECK: {
        mSystemCheck.move();
        cSystemCheck::RESULT result = mSystemCheck.getResult();
        if (result == cSystemCheck::RESULT_SUCCESS) {
            mRno = MOVE_R0_TO_LOGO;
            static_cast<sSavedataExt*>(sSavedata::getInstance())->setLoadData(SAVEDATA_TYPE_MAIN);
            static_cast<sSoundExt*>(sSound::getInstance())->setOptVolumeFromSaveData();
            sInputManager::getInstance()->setInputMode(static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType);
            bool isVibration = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mPadVibration;
            static_cast<sPadExt*>(sPad::getInstance())->setVibrationEnable(isVibration);
            static_cast<sEffectExt*>(sEffect::getInstance())->setOthersTransparencyPercentage(static_cast<sEffectExt::OPTION_OTHERS_EFC_TYPE>(static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mOthersEffTrans));
            static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.reflectSavedGraphicOptionToGame();
        }
        break;
    }
    case MOVE_R0_TO_LOGO:
        sArea::getInstance()->jump(aLogo::DTI);
        break;
    }
}

void aInit::final() {
    this->cAreaExt::final();
    mSystemCheck.releaseResource();
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArcTicket);
    mArcTicket = t0;
}

const MtDTI& aInit::getDTI() const {
    return aInit::DTI;
}

