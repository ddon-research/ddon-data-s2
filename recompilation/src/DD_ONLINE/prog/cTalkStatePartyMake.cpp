// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cTalkStatePartyMake.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cMenuBase.h"
#include "cTalkState.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "sTalkManager.h"
#include "uGUIBase.h"
#include "uGUIPopTopSel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStatePartyMake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePartyMake::MyDTI cTalkStatePartyMake::DTI("cTalkStatePartyMake", &::cTalkState::DTI, 24ul, 0u, 0u);

MtObject* cTalkStatePartyMake::MyDTI::newInstance() const {
    return new (16u) cTalkStatePartyMake;
}

void* cTalkStatePartyMake::operator new(size_t sz, u32 align) {
    return cTalkStatePartyMake::getAllocator()->memAlloc(sz, align, cTalkStatePartyMake::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePartyMake::getState() const {
    return nTalk::TALK_STATE_PARTY_MAKE;
}

void cTalkStatePartyMake::initialize() {
    this->cTalkState::initialize();
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
}

void cTalkStatePartyMake::finalize() {
    this->cTalkState::finalize();
    sTalkManager::getInstance()->deleteGUISingleton();
    mpGUIPopTopSel = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
}

void cTalkStatePartyMake::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            setRno0(static_cast<u8>(4), static_cast<u8>(0));
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::PARTY_SUPPORT, sGUIExt::SHOPTITLE_TYPE::NODISP);
            uGUIBase* t1 = sTalkManager::getInstance()->createGUISingleton(static_cast<const MtDTI*>(&uGUIPopTopSel::DTI));
            if ((mpGUIPopTopSel = static_cast<uGUIPopTopSel*>(t1)) != nullptr) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 2708) = 7;
            }
            break;
        }
        case 1:
        {
            routineMain();
            break;
        }
        case 2:
        {
            if ((sMenu::mpInstance)->mPartyManager.cMenuPartyManager::movePartyManager() == nMenu::MENU_RET_EXIT) {
                setRno0(static_cast<u8>(4), static_cast<u8>(0));
            }
            break;
        }
        case 3:
        {
            nMenu::MENU_RET t2 = (sMenu::mpInstance)->mQuickMatchSelect.cMenuQuickMatchSelect::moveQuickMatchSelect();
            if (t2 != nMenu::MENU_RET_FAILED) {
                if (static_cast<unsigned int>(t2 - 1) <= 2) {
                    setRno0(static_cast<u8>(4), static_cast<u8>(0));
                }
            } else {
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            }
            break;
        }
        case 4:
        {
            if ((sTalkManager::mpInstance)->sTalkManager::isMoveGUISingleton()) {
                uGUIPopTopSel* t3 = mpGUIPopTopSel;
                t3->hide();
                t3->begin();
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            } else {
                setRno0(static_cast<u8>(1), static_cast<u8>(0));
            }
            break;
        }
        case 5:
        {
            (sTalkManager::mpInstance)->sTalkManager::deleteGUISingleton();
            mpGUIPopTopSel = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
            talkEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cTalkStatePartyMake::routineMain() {
    if (sTalkManager::getInstance()->isMoveGUISingleton()) {
        if (mpGUIPopTopSel->mSelectResult == 1) {
            if (mpGUIPopTopSel->mpListCtrl != nullptr) {
                switch (mpGUIPopTopSel->mpListCtrl->mCurrentPos) {
                    case 0:
                    {
                        sMenu::getInstance()->mPartyManager.initPartyManager(cMenuPartyManager::PARTY_MANAGER_TAB_LIST, false);
                        setRno0(static_cast<u8>(2), static_cast<u8>(0));
                        break;
                    }
                    case 1:
                    {
                        sMenu::getInstance()->mPartyManager.initPartyManager(cMenuPartyManager::PARTY_MANAGER_TAB_PARTY_SEARCH, false);
                        setRno0(static_cast<u8>(2), static_cast<u8>(0));
                        break;
                    }
                    case 2:
                    {
                        sMenu::getInstance()->mPartyManager.initPartyManager(cMenuPartyManager::PARTY_MANAGER_TAB_MAIN_PAWN, false);
                        setRno0(static_cast<u8>(2), static_cast<u8>(0));
                        break;
                    }
                    case 3:
                    {
                        sMenu::getInstance()->mQuickMatchSelect.initQuickMatchSelect(1);
                        setRno0(static_cast<u8>(3), static_cast<u8>(0));
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            } else {
                sMenu::getInstance()->mPartyManager.initPartyManager(cMenuPartyManager::PARTY_MANAGER_TAB_LIST, false);
                setRno0(static_cast<u8>(2), static_cast<u8>(0));
            }
        } else {
            if (mpGUIPopTopSel->mSelectResult == 2) {
                setRno0(static_cast<u8>(5), static_cast<u8>(0));
            }
        }
    } else {
        setRno0(static_cast<u8>(5), static_cast<u8>(0));
    }
}

void cTalkStatePartyMake::updateUnitPtr() {
    if (mpGUIPopTopSel == nullptr) {
        return;
    }
    if (mpGUIPopTopSel->cUnit::isEnable()) {
        return;
    }
    mpGUIPopTopSel = nullptr;
}

cTalkStatePartyMake::cTalkStatePartyMake() {
    mpGUIPopTopSel = nullptr;
}

cTalkStatePartyMake::~cTalkStatePartyMake() {
    mpGUIPopTopSel = nullptr;
}

void cTalkStatePartyMake::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStatePartyMake::getDTI() const {
    return cTalkStatePartyMake::DTI;
}

