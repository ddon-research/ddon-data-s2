// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "aBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/cArea.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBrowser.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "../../XFramework/sScene.h"
#include "sSceneExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWeatherManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const MT_CTSTR mLoadArcListEx[12] = {
    "sound_common",
    "sound_playpoint",
    "base",
    "gui_cmn",
    "se_id_com_22",
    "Human",
    "weather",
    "effect_common",
    "wep_res_table",
    "character_edit_common",
    "key_custom",
    "browser_font_ps4",
};

const MtDTI& aBase::getDTI() const {
    return aBase::DTI;
}

aBase::~aBase() {
}

bool aBase::load() {
    bool super_load = cArea::load();
    switch (mRno0) {
    case 0: {
        mArcTicket = sArchiveManager::getInstance()->IssueTicket();
        for (u32 i = 0; i < 12; i++) {
            if (mLoadArcListEx[i] != nullptr) {
                sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(mLoadArcListEx[i]));
            }
        }
        MT_CTSTR name_GUICMN_pf = "gui_cmn_ps4";
        sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(name_GUICMN_pf));
        sArchiveManager::getInstance()->attestationTicket(mArcTicket);
        mRno0 = 1;
        break;
    }
    case 1:
        if (super_load) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                mRno0 = 2;
            }
        }
        break;
    case 2:
        mRno = mRno & 0xFFFFFF00u;
        return true;
    }
    return false;
}

void aBase::init() {
    static_cast<sSceneExt*>(sScene::getInstance())->loadTxd();
    static_cast<sSoundExt*>(sSound::getInstance())->loadCommonData();
    sWeatherManager::getInstance()->loadWeatherInfoTbl();
    static_cast<sGUIExt*>(sGUI::getInstance())->loadResidentResource();
    static_cast<sGUIExt*>(sGUI::getInstance())->setupResidentUnit();
    sItemManager::getInstance()->loadItemNameGmd();
    sItemManager::getInstance()->loadResource();
    static_cast<sEffectExt*>(sEffect::getInstance())->createCommonResource();
    sGame::getInstance()->createHumanParam();
    static_cast<sAreaExt*>(sArea::getInstance())->loadResource();
    sPlayerManager::getInstance()->loadResource();
    sInputManager::getInstance()->loadResource();
    sBrowser::getInstance()->loadFontData();
    sGame::getInstance()->createWepArcParam();
    sFlag::getInstance()->init();
}

void aBase::move() {
    sFlag::getInstance()->move();
}

void aBase::final() {
    static_cast<sSoundExt*>(sSound::getInstance())->releaseCommonData();
    sWeatherManager::getInstance()->releaseWeatherInfoTbl();
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteResidentResource();
    static_cast<sGUIExt*>(sGUI::getInstance())->killResidentUnit();
    sItemManager::getInstance()->releaseItemNameGmd();
    sItemManager::getInstance()->releaseItemInfoGmd();
    sItemManager::getInstance()->releaseResource();
    static_cast<sEffectExt*>(sEffect::getInstance())->releaseCommonResource();
    sGame::getInstance()->deleteHumanParam();
    static_cast<sSceneExt*>(sScene::getInstance())->releaseTxd(sSceneExt::TEXDETAIL_FILE);
    sPlayerManager::getInstance()->releaseResource();
    sInputManager::getInstance()->releaseResource();
    sBrowser::getInstance()->releaseFontData();
    sGame::getInstance()->deleteWepArcParam();
    sFlag::getInstance()->reset();
    this->cArea::final();
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArcTicket);
    mArcTicket = t0;
}

const MtDTI& aBase::getParentType() {
    return cArea::DTI;
}

MT_CTSTR aBase::getShaderSegment() {
    return "root";
}

inline aBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aBase::MyDTI aBase::DTI("aBase", &::cArea::DTI, 56ul, 0u, 0u);

MtObject* aBase::MyDTI::newInstance() const {
    return new (16u) aBase;
}

